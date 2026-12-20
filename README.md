# llvm-mars（源码线）

## 概述

llvm-mars 源码线 = **上游 [llvm/llvm-project](https://github.com/llvm/llvm-project) @ `b010a18d2b648cab83c83967ff26b8fde11acdc6`（2026-08-03，Apache-2.0 WITH LLVM-exception）+ HPCC 扩展层**。扩展层 = 从 Mars HTHPCC 工具链包回收的 HPCC MLIR 方言定义（`HPCCOps.td` 等）+ HTCore 内建定义（`IntrinsicsHTCore.td`，53 个 `llvm.htcore.*` 内建）+ GPUToHPCC 转换接口头 + 方言库实现粘合（`HPCCOps.cpp`），加上 4 处上游集成点编辑（intrinsic 聚合 / tablegen 规则 / 方言库子目录）。移植后树内构建即得 **MLIR HPCC 方言库（`MLIRHPCCDialect`）+ HTCore 内建表**——triton-mars 等下游的 LLVM/MLIR 编译依赖的源码形态。

- mars 版本标识：`llvm24.0.0-b010a18d-hpcc3.10.2.6`（与编译依赖线同基线）
- 分发形态：**layer + patch + recipe**（上游基线为固定 commit、上游永久可得；完整移植树 = Release 附件）
- 版本线布局：本分支（`source`）= 源码线；`triton-3.9` = 编译依赖线（预编译包 + checked-in `.inc`）；`main`/`3.10.2.6` = 二进制包版本线（厂商工具链包全量）

## 特性

**支持**：

| 组件 | 内容 |
|---|---|
| HPCC MLIR 方言 | `HPCCOps.td`（dialect `hpcc`/`mlir::HPCC`，含 GPU 编译属性接口、共享内存 128-bit 对齐契约、kernel 注解属性名 `marsgpu_kernel`/`hpcc.maxntid`）+ `HPCCDialect.h` |
| HTCore 内建 | `IntrinsicsHTCore.td`（53 个 `int_htcore_*`：bitrev/crc32/getid/setclk/msync/...）+ 聚合/前缀 tablegen 集成 |
| GPUToHPCC 转换 | `GPUToHPCCPass.h`（接口头）+ **`GPUToHPCC.cpp` 契约重建实现**（`gpu.{block_id,thread_id,block_dim,grid_dim}` → `hpcc.*` 经上游 `index_lowering` 模板、`gpu.barrier` → `hpcc.barrier`、math → `hc_math_func_*` 库调用 12 op 表、GPUCommon func/printf/dynamic-shared-mem lowering、arith/cf/func/memref → LLVM；库名 `MLIRGPUToHPCCTransforms` 对齐厂商） |
| 方言库 | `mlir/lib/Dialect/HPCC/`（`HPCCOps.cpp` 实现粘合 + `add_mlir_library(MLIRHPCCDialect)`） |
| 生成物 | 11 路 `.inc`（op/dialect/enum/attrdef/typedef/conversions）**构建时再生**——已验证与厂商产物**逐字节一致**（11/11），树内不 checked-in（上游惯例） |
| 真机构建与对拍 | 真机（128 核）全量树内构建 `MLIRGPUToHPCCTransforms` **EXIT=0（3487/3487）**；oracle 对拍：index lowering 核心路径（block_id/thread_id/block_dim/grid_dim/barrier）**与厂商 mlir-opt 输出逐字节一致**（证据 `oracle-evidence/`） |

**不支持**（诚实边界——厂商实现层源不存在，包内 0 个 .cpp，以下为不可承载项）：

| 项 | 状态 | 说明 |
|---|---|---|
| GPUToHPCC wmma/subgroup 路径 | 不提供 | 厂商 `.a` 亦未实现（头文件声明为死声明）；本线同缺 |
| 内建 lowering（`llvm.htcore.*`/`llvm.htc.*` → 设备指令） | 不提供 | 位于厂商 htcc 编译器内（S5 厂商索取项）；本线提供内建**定义**（.td/枚举/表），不含设备指令选择 |
| 厂商原始手写实现（GPUToHPCC pass 本体、方言手写 C++、内建 lowering） | 不可恢复 | 本线为**契约重建**（符号取证 + oracle 校准 + 上游同构范式），非源恢复；厂商给源后可作 patch 基底叠加 |
| `llvm.htc.*` 内建 .td 定义 | 未回收 | 厂商包仅含 `htcore_*` 族（53 个）；`htc_*` 族（barrier/block_id/thread_id 降级用）定义未随包回收，消费路径待厂商源 |
| verifier 精确语义 | 重建对齐 3.6 | `HPCCTargetAttr::verify`/`ShflOp::verify` 自 3.6 版 `.a` 反汇编重建；未对新版行为逐位对拍 |
| math 降级行为跨代差异 | 以厂商 22-git 为准 | 本实现 `math.*→hc_math_func_*`（22-git 厂商契约）；SDK 19-git mlir-opt 保持 `math.sqrt` 不降级——世代差异，非缺陷（`oracle-evidence/README.md`） |

**诚实边界**：厂商实现层源不存在（包内 0 个 .cpp）——GPUToHPCC pass 为**契约重建**（厂商符号面取证 + `mlir-opt` oracle 行为校准 + 上游同构范式，非源恢复；wmma/subgroup 路径厂商 .a 亦未实现）；**内建 lowering**（`llvm.htcore.*` → 设备指令）位于厂商 htcc 编译器内，属 S5 厂商索取项。`HPCCOps.cpp` 中 `HPCCTargetAttr::verify`/`ShflOp::verify` 为自 3.6 版 `libMLIRHPCCDialect.a` 错误串与反汇编**重建**（出处见文件头注释）。

## 编译

```bash
./apply_port.sh <pristine-llvm-project-tree>     # layer 拷贝 + 7 处集成编辑
cmake -S <tree>/llvm -B <build> -DLLVM_ENABLE_PROJECTS=mlir -G Ninja
ninja -C <build> MLIRHPCCDialect intrinsics_gen  # 方言库 + 内建表生成
ninja -C <build> MLIRGPUToHPCCTransforms         # GPUToHPCC 转换库（可选）
```

前置：CMake ≥ 3.20、Ninja、C++17 工具链；完整工具链构建口径见 triton-mars 仓库（LLVM_SYSPATH 消费）。

## 验证

真机配套环境（b010a18d 预编译包 + SDK 3.10.2.6 工具链，2026-12-20）：

- **方言层完整性**：`mlir-tblgen` 再生 11 路 `.inc` vs 厂商 checked-in 产物——**11/11 逐字节一致**
- **方言库编译**：`HPCCOps.cpp` 独立编译（C++17）+ 归档——**EXIT=0**，4469 个 `mlir::HPCC` 符号
- **CMake 集成**：全树 configure（含 7 处编辑）——**EXIT=0**
- **树内真实构建**：`cmake configure` + `ninja MLIRHPCCDialect intrinsics_gen`（gcc 15.2/C++17）——**EXIT=0**，`libMLIRHPCCDialect.a` 887KB / 1122 个 `mlir::HPCC` 符号；生成 `IntrinsicsHTCore.h` 与厂商头 **53/53 内建集合一致**
- **GPUToHPCC 实现**：独立编译 **EXIT=0**（`GPUToHPCC.o` 2.05MB）；oracle 行为契约全部校准入实现（转换面与厂商符号面一致）
- **真机树内库构建（2026-12-22）**：源码树同步真机（128 核）→ `ninja MLIRGPUToHPCCTransforms` **EXIT=0，3487/3487，0 错误**——`libMLIRGPUToHPCCTransforms.a` 329KB + `libMLIRHPCCDialect.a`（构建树 178 库）
- **oracle 对拍（真机 mini-driver）**：本实现 pass vs 厂商 `mlir-opt --convert-gpu-to-hpcc` 黄金输出——index lowering 核心路径（t1/t3）**逐字节一致**；math/gpu.return 差异为 22-git vs 19-git 世代差异（非实现错误，证据 `oracle-evidence/`）
- 下游消费实证：triton-mars 3.9 线以同基线 + 同方言层全源码构建、真卡 kernel 门禁 PASS

## 运行

下游消费方式：

```bash
# triton-mars 等下游以本移植树为 LLVM/MLIR 底座：
export LLVM_SYSPATH=<移植树构建产物或预编译包>
# 或链接 MLIRHPCCDialect + 使用 intrinsics_gen 产物（llvm.htcore.* 内建）
```

## Release 情况

tag `v24.0.0-b010a18d-source`：layer + patch + recipe 在库；**完整移植树 tarball**（基线 + 扩展层应用后全量）为 Release 附件；sha256 清单见 `MANIFEST.md`。见 [Releases](../../releases) 页。
许可与引用：见 [LICENSE](LICENSE)（上游 LLVM = Apache-2.0 WITH LLVM-exception；方言层同源；HPCCOps.cpp 粘合 derived from triton-mars，同许可）。

## Disclaimer / 免责声明

本仓库代码基于上游开源项目适配修改，仅供研究测试使用。运行产生的任何系统异常、GPU 硬件损坏、数据丢失等风险，均由使用者自行承担，仓库维护者不承担相关责任。使用即表示同意本声明。联系邮箱：labelnet@foxmail.com。

# AGENTS.md — llvm-mars（源码线）

> 面向 AI agent 与开发者：本分支是什么、素材出处与重建路径、集成点、验证与边界。
> 本仓库内容零厂商源栈标识，统一 **hpcc / mars / ht** 口径。

## 1. 仓库概述

- **项目**：llvm-mars 源码线 = 上游 llvm-project @ `b010a18d2b648cab83c83967ff26b8fde11acdc6`（2026-08-03）+ HPCC 扩展层（方言定义 + HTCore 内建 + **GPUToHPCC 转换实现** + 方言库粘合 + 7 处集成编辑）。
- **mars 版本标识**：`llvm24.0.0-b010a18d-hpcc3.10.2.6`。
- **目标栈**：Mars HTHPCC（下游 triton-mars 等以本树为 LLVM/MLIR 底座；htcore1000/1500 编译目标在下游侧）。
- **分支布局**：`source`（本线）；`triton-3.9`（编译依赖线：预编译包 + checked-in `.inc`）；`main`/`3.10.2.6`（二进制包版本线）。
- **分发形态**：layer + patch + recipe 在库（基线为上游固定 commit、永久可得）；完整移植树 = Release 附件。

## 2. 迁移规则与工具（素材出处与重建路径）

- **基线**：上游 llvm-project 固定 commit（源码 tarball sha256 `eaad2e6d…adc3a7c`，见 MANIFEST）——**纯上游、零修改即基线**；移植 = 扩展层叠加（可 review 的 83 行 patch + 8 个新文件）。
- **扩展层出处**：
  - `HPCCOps.td` / `HPCCDialect.h` / `GPUToHPCCPass.h` / `IntrinsicsHTCore.td`：自厂商工具链包（二进制包版本线 `main` 的 mars_llvm 包）回收的声明式源（.td/.h）——与 triton-mars `main` 树 `third_party/mars/include/mlir/Dialect/LLVMIR/` 逐字节一致（sha256 核验）。
  - `HPCCOps.cpp`（方言库粘合）：**derived from triton-mars** `third_party/mars/lib/HPCCDialect/HPCCOps.cpp`（3.9 移植产物，含自 3.6 版 `libMLIRHPCCDialect.a` 错误串与反汇编重建的 `HPCCTargetAttr::verify` / `ShflOp::verify`——重建出处在文件头注释）。
  - `mlir/lib/Dialect/HPCC/CMakeLists.txt`：本仓新增（in-tree `add_mlir_library` 形态，镜像 triton-mars `add_triton_library` 的链接面 MLIRIR/MLIRSupport）。
  - `mlir/lib/Conversion/GPUToHPCC/GPUToHPCC.cpp`：**契约重建实现**（非厂商源恢复——厂商源不存在）。重建依据三支柱：① 厂商 `libMLIRGPUToHPCCTransforms.a` 符号面取证（13 个 HPCC op 构造 = `gpu::index_lowering` ×4 + barrier；GPUCommon FuncOp/Printf/DynamicSharedMemory lowering；arith/cf/func/memref LLVM populate；gpu GlobalId/Shuffle/AllReduce 规范化重写；4 个导出函数）② 厂商 `mlir-opt --convert-gpu-to-hpcc` **oracle 行为校准**（gpu.barrier→hpcc.barrier、func.func→llvm.func、math.sqrt(f32)→llvm.call @hc_math_func_sqrtf、gpu.module/gpu.YieldOp 合法、gpu.return 无模式报错——逐一对照）③ 上游 `LowerGpuOpsToNVVMOps.cpp` 同构范式（同模板基础设施）。math→`hc_math_func_*` 映射表 12 op（sqrt/sin/cos/exp/log/log2/log10/floor/ceil/round/tanh/erf × f32/f64）全部经 oracle 逐一校准。
- **生成物策略**：11 路 `.inc` 不 checked-in（上游惯例）——树内 CMake 块构建时再生；再生正确性已验证（与厂商产物 11/11 逐字节一致，b010a18d `mlir-tblgen`）。triton-mars 消费形态（checked-in `.inc`）见 `triton-3.9` 分支。
- **跨代注意**：厂商工具链 = LLVM 22.0.0git；本线基线 = 24-git（b010a18d）。方言 `.td` 跨代稳定实证 = tblgen 再生逐字节一致；**22-git llvm-tblgen 读不懂 24-git 的 ValueTypes/SDNodeProperties 新构造**（`IIT_RetNumbers` 报错实证）——工具链与树必须同代。

## 3. 目录结构

| 路径 | 说明 |
|---|---|
| `README.md` | 七节说明（本分支） |
| `MANIFEST.md` | 基线/layer/patch sha256 清单 + 验证结果 + 复现配方 |
| `hpcc-layer/` | 扩展层新文件（上游相对布局：`mlir/include/...`、`mlir/lib/Dialect/HPCC/`、`llvm/include/llvm/IR/`） |
| `hpcc-layer/mlir/lib/Conversion/GPUToHPCC/` | GPUToHPCC 转换实现（`GPUToHPCC.cpp` + `CMakeLists.txt`，库名 `MLIRGPUToHPCCTransforms` 对齐厂商） |
| `port.patch` | 7 处上游集成点编辑（`git apply` / `patch -p1`） |
| `apply_port.sh` | 复现配方（layer 拷贝 + patch 应用 + 构建指引） |
| `LICENSE` | Apache-2.0 WITH LLVM-exception |

## 4. 构建指南

```bash
./apply_port.sh <pristine-tree>                                  # ① 叠加扩展层
cmake -S <pristine-tree>/llvm -B <build> -DLLVM_ENABLE_PROJECTS=mlir -G Ninja
ninja -C <build> MLIRHPCCDialect intrinsics_gen                  # ② 方言库 + 内建表
ninja -C <build> MLIRGPUToHPCCTransforms                         # ③ GPUToHPCC 转换库（可选）
```

- 集成点（port.patch 内容，7 处）：`Intrinsics.td` +HTCore include；`llvm/include/llvm/IR/CMakeLists.txt` +`-intrinsic-prefix=htcore` tablegen 规则；`llvm/lib/IR/Intrinsics.cpp` +`#include "llvm/IR/IntrinsicsHTCore.h"`（**主枚举按设计排除目标前缀内建**——核心文件须逐架构引入枚举头，缺此行 `IntrinsicImpl.inc` 编译失败，实证）；`mlir/include/mlir/Dialect/LLVMIR/CMakeLists.txt` +HPCCOps.td 11 路 tablegen 块 + `MLIRHPCCOpsIncGen`；`mlir/lib/Dialect/CMakeLists.txt` +`add_subdirectory(HPCC)`；`mlir/include/mlir/Conversion/Passes.td` +`ConvertGpuOpsToHPCCOps` pass；`mlir/lib/Conversion/CMakeLists.txt` +`add_subdirectory(GPUToHPCC)`。
- 换基线 commit 时：重跑 apply + 全验证门禁（§6）；`.inc` 再生对比是方言层完整性的最快检查。

## 5. 已知问题与规避

1. **GPUToHPCC pass 契约为重建而非恢复**：厂商源不存在（包内 0 个 .cpp），本线实现 = 符号面取证 + oracle 行为校准 + 上游同构范式的**契约重建**——转换面（13 op + libdevice 12 op + GPUCommon/LLVM populate）与厂商符号面一致、oracle 行为已校准；**未对厂商全部边界行为逐位对拍**（如 wmma/subgroup 路径——厂商 .a 亦未实现，头文件声明为死声明）。triton 路线不依赖该 pass（方言定义层自足）。
2. **verifier 为重建产物**：`HPCCTargetAttr::verify`（opt-level 0-3 / triple / chip 非空 / link 全字符串）与 `ShflOp::verify`（恒 success）自 3.6 `.a` 反汇编重建——与厂商 3.6 行为对齐，**未对 22-git 新版行为做逐位对拍**；如下游依赖精确 verifier 语义，需厂商源对拍。
3. **跨代工具链混用**：22-git tblgen × 24-git 树 = 失败（实证）；构建必须用与树同代工具链（本线 = 树内构建，天然同代）。
4. **体积**：完整树 2.6GB（解包）——git 只承载 layer+patch（~30KB），完整树走 Release 附件。
5. **树内构建的 tablegen 依赖面**：`MLIRHPCCDialect` 的 DEPENDS 必须含 `MLIRPtrMemorySpaceInterfacesIncGen`（`MemorySpaceAttrInterfaces.h.inc`，经 LLVMDialect.h→LLVMAttrs.h 传递包含）+ `intrinsics_gen`——独立编译（对预编译包的生成头）不暴露此依赖，树内构建才暴露（已修入 layer CMakeLists）。
6. **生成 pass 基类的命名空间查找**：`Passes.h.inc` 生成的 `::impl::ConvertGpuOpsToHPCCOpsBase` 在全局 `namespace impl`（非 mlir::impl）——派生类须 `::impl::` 全限定（`mlir::` 内非限定 `impl::` 会先解析到 mlir::impl）；`dependentDialects` 用全限定名（`::mlir::cf::...`）避免生成代码在 `::impl` 作用域的查找失败；全局 `using namespace mlir` 会与生成代码的 `impl::` 引用产生二义（实证）。
7. **Passes.h.inc 的 GEN_PASS_DEF 双包含**：回收头 `GPUToHPCCPass.h` 带 `GEN_PASS_DECL` + include；实现 .cpp 再 `GEN_PASS_DEF` + include——生成文件无 include guard，靠宏分段（上游惯例）。

## 6. 验证状态（2026-12-20）

- **tblgen 再生 11/11 逐字节一致**（b010a18d 包 `mlir-tblgen` + `HPCCOps.td` → 11 路 `.inc` vs 厂商 checked-in 产物）——方言层完整且跨代稳定。
- **方言库编译+归档**：`HPCCOps.cpp` g++ 15.2/C++17 独立编译 EXIT=0；`libMLIRHPCCDialect.a` 4.7MB / 4469 个 `mlir::HPCC` 符号。
- **CMake 集成**：全树 configure（-DLLVM_ENABLE_PROJECTS=mlir，含 4 处编辑）EXIT=0。
- **树内真实构建**：`cmake configure` + `ninja MLIRHPCCDialect intrinsics_gen`（gcc 15.2/C++17/Ninja）**EXIT=0**——`libMLIRHPCCDialect.a` 887,072 B / 1122 个 `mlir::HPCC` 符号；`IntrinsicsHTCore.h` + `IntrinsicEnums.inc` + `IntrinsicImpl.inc` 生成。
- **内建集**：树内生成的 `IntrinsicsHTCore.h` vs 厂商头 **53/53 `htcore_*` 集合一致**（枚举基值随基线世代偏移=预期）。
- **GPUToHPCC 实现编译**：独立编译（b010a18d 包 MLIR 头 + 再生 `.inc` + 再生 `Passes.h.inc`）**EXIT=0**，`GPUToHPCC.o` 2,051,072 B。
- **GPUToHPCC 真机树内库构建（2026-12-22）**：源码树同步真机（128 核）→ `cmake -DLLVM_ENABLE_PROJECTS=mlir`（gcc 11.4；BLAKE3 汇编需 as-wrapper 修 `--defsym` 格式 + 经 gcc 驱动）→ `ninja MLIRGPUToHPCCTransforms` **EXIT=0，3487/3487，0 错误**——`libMLIRGPUToHPCCTransforms.a` 329,702 B + `libMLIRHPCCDialect.a`（构建树 178 库）。本地沙箱构建窗口受限，编译/运行一律上真机（工作区规则）。
- **oracle 对拍（真机 mini-driver，2026-12-22）**：真机链接 `mini_mlir_opt`（39.8MB，全组链接 0 未定义）跑 4 用例 vs SDK `mlir-opt --convert-gpu-to-hpcc`（htgpu_llvm，LLVM 19.1.3）黄金输出——**t1（block_id/thread_id/block_dim/grid_dim/barrier）+ t3（顶层 barrier）逐字节一致**；t2（math）行为差异：本实现按 22-git 厂商契约降级 `math.*→hc_math_func_*`，SDK 19-git 保持 `math.sqrt`（世代差异，两者皆合法下游，非实现错误）；t4（gpu.return）本实现 rc=1（与 22-git 厂商一致，SDK 19 可转换=世代差异）。
- **oracle 行为契约**：厂商 `mlir-opt --convert-gpu-to-hpcc`（SDK 3.10.2.6，22-git）行为全部提取并校准入实现（§2 三支柱②）；对拍测试套件在工作区 `oracle-suite/`（未入库）。
- 下游实证：triton-mars 3.9 线（同基线+同方言层）全源码构建 + 真卡 kernel 门禁 PASS。

## 7. 已知限制/边界

- 本线是**源码移植承载**（声明式层 + 可构建方言库 + 契约重建的 GPUToHPCC 转换），不是厂商 LLVM fork 全源仓——**内建 lowering**（`llvm.htcore.*`/`llvm.htc.*` → 设备指令，位于厂商 htcc 编译器内）与方言/转换的**厂商原始手写实现**仍为 S5 厂商索取项；GPUToHPCC pass 已有契约重建实现（§5 第 1 条）。
- 完整 fork 源仓（若厂商给源）落地时：本线扩展层可作 patch 基底直接叠加。
- `HPCCConversions.inc`（转换代码片段，引用 `llvm::Intrinsic::htc_barrier` 等）为 `-gen-llvmir-conversions` 生成物（再生验证在案）；其消费方为 HPCC→LLVM 降级路径——本线保留生成规则；`llvm.htc.*` 内建（barrier/block_id/thread_id 族）的 .td 定义未随厂商包回收（仅 `htcore_*` 族在案），消费路径待厂商源或按使用处签名重建。

## 8. 相关

- 上游：llvm/llvm-project @ `b010a18d2b648cab83c83967ff26b8fde11acdc6`（Apache-2.0 WITH LLVM-exception）。
- 姊妹仓：triton-mars（3.9 线消费方；`third_party/mars` 内含同套方言文件 + checked-in `.inc` 消费形态）。
- 姊妹线：`triton-3.9`（编译依赖线）、`main`/`3.10.2.6`（二进制包版本线）。
- 技能：本地 `mars-hpcc-triton`（LLVM_SYSPATH/桥接）、`mars-hpcc-github`（发布规范）。

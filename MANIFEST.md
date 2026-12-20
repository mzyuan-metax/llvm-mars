# MANIFEST — llvm-mars 源码线（triton-mars 编译依赖的源码形态）

## 基线（上游，固定 commit）

| 项 | 值 |
|---|---|
| 上游仓库 | llvm/llvm-project |
| pin commit | `b010a18d2b648cab83c83967ff26b8fde11acdc6`（2026-08-03，"[mlir][ODS] Allow parameters on side-effect resources (#213792)"） |
| 源码 tarball sha256 | `eaad2e6d8fd2fca75b0c1dc27ce7662d059a3307e1e73251b200c1f69adc3a7c`（codeload 下载，279,241,812 B / 解包 2.6GB） |
| 许可 | Apache-2.0 WITH LLVM-exception（上游基线 + 方言层同源） |

## 移植层文件（`hpcc-layer/`，sha256 前 16 位）

| 文件 | sha256 | 出处 |
|---|---|---|
| `llvm/include/llvm/IR/IntrinsicsHTCore.td` | `d77ad1654a117353` | 厂商工具链包回收 |
| `mlir/include/mlir/Dialect/LLVMIR/HPCCOps.td` | `a378545f129b932b` | 厂商工具链包回收（与 triton-mars 树内逐字节一致） |
| `mlir/include/mlir/Dialect/LLVMIR/HPCCDialect.h` | `6d0f91c14dce91f1` | 厂商工具链包回收（同上） |
| `mlir/include/mlir/Conversion/GPUToHPCC/GPUToHPCCPass.h` | `95a0494c349a827f` | 厂商工具链包回收（接口头；实现闭源） |
| `mlir/lib/Dialect/HPCC/HPCCOps.cpp` | `e56eda8412bd21a2` | triton-mars 3.9 移植（`third_party/mars/lib/HPCCDialect/HPCCOps.cpp`，含 3.6 `.a` 反汇编重建的 verifier） |
| `mlir/lib/Dialect/HPCC/CMakeLists.txt` | `d6049ad5bb7a150d` | 本仓新增（in-tree `add_mlir_library` 集成；DEPENDS 含 `MLIRPtrMemorySpaceInterfacesIncGen` + `intrinsics_gen`——树内构建的 tablegen 依赖面） |
| `mlir/lib/Conversion/GPUToHPCC/GPUToHPCC.cpp` | `8b7cf51e23dc261f` | **契约重建实现**（厂商符号面取证 + mlir-opt oracle 行为校准 + 上游 GPUToNVVM 同构范式；详见 AGENTS §2） |
| `mlir/lib/Conversion/GPUToHPCC/CMakeLists.txt` | `90ee9a6eda80cb9e` | 本仓新增（`add_mlir_conversion_library(MLIRGPUToHPCCTransforms)`，对齐厂商库名） |

## 集成编辑（`port.patch`，sha256 `2dde6ac287fa0b96`，83 行 / 7 文件）

| 文件 | 编辑 |
|---|---|
| `llvm/include/llvm/IR/Intrinsics.td` | +1 行：`include "llvm/IR/IntrinsicsHTCore.td"` |
| `llvm/include/llvm/IR/CMakeLists.txt` | +1 行：`tablegen(LLVM IntrinsicsHTCore.h -gen-intrinsic-enums -intrinsic-prefix=htcore)` |
| `llvm/lib/IR/Intrinsics.cpp` | +1 行：`#include "llvm/IR/IntrinsicsHTCore.h"`（主枚举按设计排除目标前缀内建，核心文件须逐架构引入枚举头——缺此行则 `IntrinsicImpl.inc` 的 htcore 内建表编译失败，实证） |
| `mlir/include/mlir/Dialect/LLVMIR/CMakeLists.txt` | +13 行：HPCCOps.td tablegen 块（11 路生成 + `MLIRHPCCOpsIncGen` 目标） |
| `mlir/lib/Dialect/CMakeLists.txt` | +1 行：`add_subdirectory(HPCC)` |
| `mlir/include/mlir/Conversion/Passes.td` | +8 行：`ConvertGpuOpsToHPCCOps` pass 定义（无选项、无锚点=任意 op 根；dependentDialects 全限定名） |
| `mlir/lib/Conversion/CMakeLists.txt` | +1 行：`add_subdirectory(GPUToHPCC)` |

## 验证结果（2026-12-20，SDK 3.10.2.6 配套 b010a18d 预编译包）

| 验证 | 方法 | 结果 |
|---|---|---|
| 方言层完整性 | b010a18d 包 `mlir-tblgen` + `HPCCOps.td` 再生 11 路 `.inc`，与厂商 checked-in `.inc` 逐字节对比 | **11/11 IDENTICAL** |
| 方言库编译 | `g++ -std=c++17 -c HPCCOps.cpp`（b010a18d 包 MLIR 头 + 方言层 `.inc`）+ `ar` 归档 | **EXIT=0**，`libMLIRHPCCDialect.a` 4.7MB / 4469 个 `mlir::HPCC` 符号 |
| CMake 集成 | `cmake -S llvm -B build -DLLVM_ENABLE_PROJECTS=mlir -G Ninja`（含全部 4 处编辑） | **CONFIGURE EXIT=0** |
| 树内真实构建 | `cmake configure` + `ninja MLIRHPCCDialect intrinsics_gen`（gcc 15.2 / C++17 / Ninja） | **EXIT=0**：`libMLIRHPCCDialect.a` 887,072 B / 1122 个 `mlir::HPCC` 符号；`IntrinsicsHTCore.h`/`IntrinsicEnums.inc`/`IntrinsicImpl.inc` 生成 |
| 内建表完整性 | 树内构建生成的 `IntrinsicsHTCore.h` vs 厂商头 | **53/53 `htcore_*` 集合一致**（枚举基值随基线世代偏移=预期，集合级一致） |
| GPUToHPCC 实现编译 | 独立编译（b010a18d 包 MLIR 头 + 再生 `.inc` + 生成 `Passes.h.inc`）+ 对象产出 | **EXIT=0**，`GPUToHPCC.o` 2,051,072 B |
| GPUToHPCC CMake 集成 | 含 GPUToHPCC 子目录的 reconfigure（ninja 进入构建 = configure 通过） | **PASS** |
| GPUToHPCC 树内对象目标 | `ninja obj.MLIRGPUToHPCCTransforms.dir/GPUToHPCC.cpp.o`（真实构建系统 flags） | 本地构建窗口受限；**真机（128 核）全量构建通过**（见下） |
| **GPUToHPCC 真机树内库构建** | 真机同步源码树（2.6G）→ `cmake -DLLVM_ENABLE_PROJECTS=mlir`（gcc 11.4，as-wrapper 修 BLAKE3 defsym）→ `ninja MLIRGPUToHPCCTransforms` | **EXIT=0，3487/3487，0 错误**：`libMLIRGPUToHPCCTransforms.a` 329,702 B + `libMLIRHPCCDialect.a`（真机构建树 178 库） |
| **oracle 对拍（真机 mini-driver）** | 真机链接 `mini_mlir_opt`（39.8MB，全组链接 0 未定义符号）跑 4 用例 vs SDK `mlir-opt --convert-gpu-to-hpcc`（htgpu_llvm，LLVM 19.1.3）黄金输出 | **t1（block_id/thread_id/block_dim/grid_dim/barrier）+ t3（顶层 barrier）逐字节一致**；t2（math）行为差异——本实现按 22-git 厂商契约降级 `math.*→hc_math_func_*`，SDK 19-git 保持 `math.sqrt` 不降级（世代差异，两者皆合法下游，非实现错误）；t4（gpu.return）本实现 rc=1（与 22-git 厂商一致，SDK 19 可转换=世代差异） |
| oracle 行为契约 | 厂商 `mlir-opt --convert-gpu-to-hpcc`（SDK 3.10.2.6，22-git）行为提取 | `gpu.barrier→hpcc.barrier`；`func.func→llvm.func`；`math.*→hc_math_func_*` 调用（12 op f32/f64 表）；`gpu.module`/`gpu.YieldOp` 合法；`gpu.return` 无模式报错；未用 index op DCE——全部校准入实现 |

## 复现配方

```bash
git clone https://github.com/llvm/llvm-project && cd llvm-project
git checkout b010a18d2b648cab83c83967ff26b8fde11acdc6
# （或解包上述 sha256 的源码 tarball）
../llvm-mars-source/apply_port.sh .
cmake -S llvm -B build -DLLVM_ENABLE_PROJECTS=mlir -G Ninja
ninja -C build MLIRHPCCDialect intrinsics_gen
```

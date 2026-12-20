# oracle-evidence — GPUToHPCC oracle 对拍证据（2026-12-22）

真机（128 核）链接的 `mini_mlir_opt`（跑本仓 `hpcc-layer/mlir/lib/Conversion/GPUToHPCC/GPUToHPCC.cpp`
重建的 pass）vs SDK `mlir-opt --convert-gpu-to-hpcc`（htgpu_llvm，LLVM 19.1.3）黄金输出。

| 文件 | 说明 | 结果 |
|---|---|---|
| `t1_ids_barrier.golden` / `.mine` | block_id/thread_id/block_dim/grid_dim/barrier | **逐字节一致** |
| `t3_toplevel.golden` / `.mine` | 顶层 gpu.barrier | **逐字节一致** |
| `t2_math.golden` / `.mine` | math.sqrt f32/f64 | 行为差异（见下） |

## t2 差异说明（世代差异，非实现错误）

- **本实现**（对齐 22-git 厂商契约）：`math.sqrt` → `llvm.call @hc_math_func_sqrtf/sqrt`（降级为 SDK 数学库调用）。
- **SDK 19-git oracle**：`math.sqrt` 保持不降级（19-git 的 GPUToHPCC 无 libdevice 降级模式）。
- 两者都是合法下游；差异源于目标 LLVM 世代（厂商 22-git vs SDK 19-git）的 pass 设计不同。
  本仓实现以**厂商 22-git 行为为准**（triton-mars 3.9 实际消费方），故 t2 以本实现为准。

## t4（gpu.return）

本实现 rc=1（gpu.return 无 pattern → 转换失败），与 22-git 厂商一致；SDK 19-git 可转换
（19-git 有 GPUReturnOpLowering）——世代差异，未纳入对拍文件。

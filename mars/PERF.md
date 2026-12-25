# PERF — llvm-mars 性能台账（2026-12-25 优化轮 #7）

> 方法：mlir-opt 工具链时延探针（CPU-only 面：启动开销 + parse/print roundtrip）。
> 真机：mars_llvm 包线 mlir-opt（/home/test/mars_llvm/bin/mlir-opt，SDK 3.10.2.6 代）。
> 方言/pass 时延矩阵（逐 pass 扫描）待厂商补全 gpu2hpcc pass 后一并做（pass 本体
> 不完整已实锤入档，见 mars/reports/ops-coverage.md）。

## 工具链时延基线（2026-12-25 实测）

| 项 | 结果 |
|---|---|
| mlir-opt 启动开销（n=10 均值） | **9.70 ms** |
| 104-op func 模块 parse+print roundtrip（n=10 中位） | **10.07 ms**（rc=0） |

## 解读与优化结论

1. **启动开销主导小模块**：roundtrip 与启动几乎同量级（10.07 vs 9.70 ms）——
   104-op 模块的 parse/codegen 开销被启动淹没；批量处理应走单进程多输入或
   MLIR 库内嵌（mlir-opt-pybind 路径）避免进程重启。
2. hpcc 方言注册 + `--convert-gpu-to-hpcc` pass 在位性已由功能 runner 门禁覆盖
   （双二进制 ALL PASS）；本台账补时延面。
3. 后续波次（厂商补全 pass 后）：gpu→hpcc 转换时延矩阵 + dialect 再生（.td 10/10）
   基准入本台账。

## 复现命令

```bash
# 启动开销 + roundtrip（104-op arith func 模块，见探针脚本口径）
time for i in $(seq 10); do mlir-opt --version >/dev/null; done
time mlir-opt /tmp/llvm-roundtrip.mlir
```

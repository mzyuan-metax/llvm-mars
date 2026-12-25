# 方言/Pass 覆盖清单（ops-coverage）— llvm-mars

> 五类覆盖之**算子/内核**类的编译器映射面（MLIR 方言 + 转换 pass）。状态四态：
> 支持 ✅ / 不支持 ❌（原因具体）/ 初判不支持 ⏳（不计分母）/ 转支持 ⬆️。

## 分母口径（头部声明）

分母 = 一键 runner 门禁实证面（mlir-opt 双二进制：mars_llvm 包线 + triton 3.9
内置线）：hpcc 方言注册 + `--convert-gpu-to-hpcc` pass 在位 + arith 直通 roundtrip。
gpu→hpcc 全量转换实证需完整 gpu.launch_func 上下文样本（pass 为部分转换契约，
gpu.return 等不在其 legalization 集）→ 列 ⏳ 不计分母。

## 覆盖率结论（2026-12-25 真机双二进制复跑）

| 状态 | 数量 | 占比 |
|---|---|---|
| 支持 ✅ | 3 | — |
| 不支持 ❌ | 0 | — |
| 不支持 ❌（pass 不完整） | 1 | — |
| **覆盖率 = 3/(3+1)** | — | **75%**（gpu.return 缺口 ❌ 计分母） |

## 支持（✅，3 项，双二进制实证）

| 项 | 验证结果 |
|---|---|
| mlir-opt 在位 + 版本 | `--version` rc=0（mars_llvm 包线 + triton 3.9 内置线） |
| hpcc 方言注册 + convert-gpu-to-hpcc pass | `--help` Available Dialects 含 hpcc + pass 在位（双线） |
| arith 直通 roundtrip | parse+print rc=0（二进制 sanity，双线） |

## 初判不支持（⏳，待深挖，不计分母）

| 项 | 初判依据 | 调研方向 |
|---|---|---|
| gpu→hpcc 全量转换 | **实锤缺口**：三类样本形态（裸 gpu.func / 完整 gpu.launch_func 上下文 / 无终止符）均在 `gpu.return` legalization 失败（`failed to legalize operation 'gpu.return' that was explicitly marked illegal`）——pass 本体不完整（仅转换部分 gpu op；pass 实现层无源码，厂商索取项同 §5-1） | 厂商补全 pass 后复跑 runner gpu2hpcc 步 |

## 不支持（❌，0 项）/ 转支持（⬆️）

无。GPUToHPCC pass 本体无源码（binary_only 形态，AGENTS §5-1/§7）——pass 行为
变更 = 厂商索取项，非本仓可修。

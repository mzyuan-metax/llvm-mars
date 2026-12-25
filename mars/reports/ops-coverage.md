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
| 初判不支持 ⏳ | 1 | — |
| **覆盖率 = 3/(3+0)** | — | **100%**（实证面；⏳ 不计分母） |

## 支持（✅，3 项，双二进制实证）

| 项 | 验证结果 |
|---|---|
| mlir-opt 在位 + 版本 | `--version` rc=0（mars_llvm 包线 + triton 3.9 内置线） |
| hpcc 方言注册 + convert-gpu-to-hpcc pass | `--help` Available Dialects 含 hpcc + pass 在位（双线） |
| arith 直通 roundtrip | parse+print rc=0（二进制 sanity，双线） |

## 初判不支持（⏳，待深挖，不计分母）

| 项 | 初判依据 | 调研方向 |
|---|---|---|
| gpu→hpcc 全量转换实证 | pass 部分转换契约；最小样本 legalization 失败（gpu.return 不在集合）；完整 launch 上下文样本未定 | 取 triton-mars 编译链真实 ttgir 样本作转换输入实证 |

## 不支持（❌，0 项）/ 转支持（⬆️）

无。GPUToHPCC pass 本体无源码（binary_only 形态，AGENTS §5-1/§7）——pass 行为
变更 = 厂商索取项，非本仓可修。

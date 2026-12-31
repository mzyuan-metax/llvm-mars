# AGENTS.md — llvm-mars（二进制包版本线）

> 面向 AI agent 与开发者：本分支是什么、素材出处、消费方式、已知限制。
> 本仓库内容零厂商源栈标识，统一 **hpcc / mars / ht** 口径。

## 1. 仓库概述

- **项目**：llvm-mars = LLVM + HPCC 方言工具链（Mars HTHPCC）。本分支（`main`/`3.10.2.6`）= **二进制包版本线**：Mars HTHPCC 软件栈 LLVM/MLIR 工具链包 `mars_llvm3.10.2.6`（binary_only 形态）。
- **mars 版本标识**：`llvm3.10.2.6-hpcc3.10.2.6`。
- **目标栈**：Mars HTHPCC（htcore1000 / htcore1500 编译目标；Mars GPU）。
- **分支布局**：`main` + `3.10.2.6`（同提交，本线）；`triton-3.9` = triton-mars 编译依赖线（独立内容，见该分支）。
- **消费方**：triton-mars 3.6 线构建（`LLVM_SYSPATH`）；间接服务于一切经 triton 3.6 的 kernel 编译。

## 2. 迁移规则与工具（素材出处）

- **包出处**：Mars HTHPCC SDK 安装物料（离线真卡机 `~/pkgs/3.10.2.6/wheel/mars_llvm3.10.2.6-x86_64.tar.xz`；sha256/大小/条目数见 `MANIFEST.md`）。
- **形态决策（台账口径 2026-12-19/20）**：闭源工具链包 = binary_only 路径——wheelhouse 留存 + manifest 标注 + 本仓发布附件；**不进源码仓重建**（重建需厂商 LLVM fork 源，见 §7）。
- **方言源回收**：包内 `.td`/`.h`/`.inc`（HPCC 方言层）可回收——triton-mars 3.9 线即以此走「上游 LLVM + 自含方言」路线（`triton-3.9` 分支）；回收集与 triton-mars `third_party/mars/include/mlir/Dialect/LLVMIR/` 逐字节一致（sha256 核验）。
- 发布规范参照本地 `mars-hpcc-github` 技能；工具链构建消费参照 `mars-hpcc-triton` 技能。

## 3. 目录结构

| 路径 | 说明 |
|---|---|
| `README.md` | 十节说明 + 中英双版（`README_CN.md`；本分支） |
| `MANIFEST.md` | 包清单：sha256/大小/条目数/结构摘要 |
| `mars/PROMPT.md` | 完整提示词与约束（README「提示词」节入口） |
| `mars_llvm_filelist.txt` | 包内全量文件清单（5391 条目） |
| `LICENSE` | Apache-2.0 WITH LLVM-exception（源内容）+ 二进制分发物条款说明 |

## 4. 构建指南（消费方式）

```bash
tar -xf mars_llvm3.10.2.6-x86_64.tar.xz -C <dir>
export LLVM_SYSPATH=<dir>/mars_llvm     # triton-mars 3.6 线构建
export PATH=<dir>/mars_llvm/bin:$PATH   # 如需包内工具
```

- triton-mars 3.6 全源码构建以本包为 LLVM 底座（ttir→ttgir→MLIR→llir→htcc 链的 MLIR/LLVM 层）；构建产物真卡验证见 §6。
- 本包为预编译静态库集合（523 `.a`）——链接期消费，无构建步骤。

## 5. 已知问题与规避

1. **GPUToHPCC 转换 pass 无源码**：包内仅预编译 `.a` + 接口头（`GPUToHPCCPass.h` 等）；`.inc` 生成物只覆盖 LLVMIR 方言层（op/类型/属性/转换声明），**pass 本体是手写 C++、不可回收**。需要改 pass 行为 = 厂商索取项。
2. **版本绑定**：包与 SDK 3.10.2.6 配套（htcc/运行时 ABI）；换 SDK 世代须换包重验（triton 技能「SDK 兼容」节同口径）。
3. **体积**：865MB（5391 条目）——git 单文件上限内以 Release 附件承载，树内只放清单/文档。

## 6. 验证状态

- triton-mars 3.6 线：以本包为 `LLVM_SYSPATH` 全源码构建成功；真卡 kernel 验证 PASS（vector-add 1M 元素 `max|diff|=0.0`；sum-reduction rel 1.33e-06）。
- 包完整性：sha256 `ecef4ab3…54c2c1`（全值见 `MANIFEST.md`）；拉取传输后本地复算一致。
- GPU 纪律：涉及真卡验证时 `ht-smi` 前查（共享机并发负载会触发驱动队列超时）。

## 6A. 功能测试闭环与 runner 记录（2026-12-25，§5A；AGENTS 承载不写入 README）

| 日期 | 场景 | 结论 | 说明与处理 |
|---|---|---|---|
| 2026-12-25 | 一键 runner 入库 + 双二进制真机终验 | **ALL PASS** | `bash mars/tests/run_all.sh`（CPU-only 契约门禁）：mlir-opt 在位 + hpcc 方言注册 + `--convert-gpu-to-hpcc` pass 在位 + arith 直通 roundtrip；**双二进制**实证（mars_llvm 包线 `/home/test/mars_llvm/bin/mlir-opt` + triton 3.9 内置线 `triton/backends/mars/bin/mlir-opt`）均 ALL PASS |
| 2026-12-25 | gpu2hpcc 全量转换定界 | ❌ 实锤缺口 | 三类样本形态（裸 gpu.func / 完整 launch_func 上下文 / 无终止符）均在 gpu.return legalization 失败——pass 本体不完整（厂商索取项）；覆盖率改口径 3/4=75%；bring-up 坑入档：gpu.container_module 属性须挂外层 builtin.module |
| 2026-12-25 | 四态清单新增 | 在位 | `mars/reports/ops-coverage.md`（实证面 3/3=100%）；README 中英双版 |

## 7. 已知限制/边界

- **源码仓缺位**：完整 LLVM fork 源（LLVM 22.0.0git + HPCC 方言 + HTCore 内建 + GPUToHPCC 变换 pass）为厂商私有、无公开 fork（GitHub 排查实证）——源码级 llvm-mars 仓 = **S5 类厂商索取项**，本仓以 binary_only 形态承载可得部分。
- 方言层（`.td`/`.inc`/头）可回收、已回收（`triton-3.9` 分支 + triton-mars 树内）；**转换 pass 实现层不可回收**。
- 包内库为预编译产物，无构建可复现性（与全部 Mars 栈预编译组件同口径，triton-mars AGENTS.md §2 互证）。

## 8. 相关

- 上游：LLVM Project（Apache-2.0 WITH LLVM-exception）。
- 消费方仓库：triton-mars（3.6 线 LLVM_SYSPATH；3.9 线走 `triton-3.9` 分支依赖）。
- 技能：本地 `mars-hpcc-triton`（构建链/SDK 兼容）、`mars-hpcc-github`（发布规范）。

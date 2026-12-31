# llvm-mars

[English](README.md)

## 1. 概述

llvm-mars = Mars HTHPCC 平台的 **LLVM + HPCC 方言工具链**层。本分支（`main`）为
**二进制包版本线**：随 Mars HTHPCC 软件栈分发的预编译 LLVM/MLIR 工具链包
（`mars_llvm`）。

1. **定位**：LLVM/MLIR 工具链 + HPCC 方言扩展层（方言定义 + HTCore 内建 +
   GPUToHPCC 转换层）——triton-mars 等下游构建的 LLVM/MLIR 底座。
2. **本线形态**：**binary_only**——厂商工具链包的分发副本：预编译 LLVM/MLIR
   静态库 + 头文件 + HPCC 方言源（LLVMIR 方言层 `.td`/`.h`/`.inc`，包内随附）
   + HTCore 内建 + GPUToHPCC 转换层（预编译实现 + 接口头）。
3. **消费方**：triton-mars 3.6 线的 `LLVM_SYSPATH` 编译依赖——triton 3.6
   全源码构建即以本包建成并在真卡验证。
4. **形态决策**：GPUToHPCC 转换 pass 实现为手写 C++、不可从包内回收（仅预编译
   `.a` + 接口头）——源码级复现属厂商索取项（见 [AGENTS.md](AGENTS.md) §7）。

> 上游源：[LLVM Project](https://llvm.org/)（Apache-2.0 WITH LLVM-exception）。

### 版本

| 分支 | 上游基线 | 版本线 | 说明 |
|---|---|---|---|
| `main` | LLVM 22.0.0git（厂商 fork，包内） | 二进制工具链包线（本分支） | `mars_llvm` 包；tag `v3.10.2.6` 之上另有契约 runner + 文档 + 时延基线 |
| `3.10.2.6` | LLVM 22.0.0git（厂商 fork，包内） | 同线版本分支 | 镜像契约 runner |
| `triton-3.9` | LLVM 24.0.0git @ `b010a18d` | triton 编译依赖线 | 上游 LLVM 自 pin + 方言 overlay（checked-in `.inc`）；tag `v24.0.0-b010a18d` |
| `source` | LLVM 24.0.0git @ `b010a18d` | 源码线 | layer + patch + recipe；完整移植树为 Release 附件；tag `v24.0.0-b010a18d-source` |

> 发布标识（含 SDK 版本）由 [AGENTS.md](AGENTS.md) 与 tag/分支名（版本合法载体）
> 承载；本 README 正文除 §8 最低约束形式外不记 SDK 版本号。

## 2. 特性

**包内容**（完整文件清单见 `mars_llvm_filelist.txt`，5391 条目）：

1. `lib/`——523 个预编译 `.a` 静态库：LLVM/MLIR + HPCC 方言库 + GPUToHPCC
   转换库；
2. `include/`——LLVM/MLIR 头文件 + HPCC 方言头（`HPCCDialect.h` 等）；
3. 方言源（包内）——`HPCCOps.td` + tablegen 生成物（`.h.inc`/`.cpp.inc`）：
   HPCC IR 方言的 op/类型/属性定义；
4. `bin/`、`share/`——工具与辅助文件；
5. 编译目标：Mars GPU 两世代（架构编号见 [AGENTS.md](AGENTS.md)）。

**不支持 / 已知限制**（细节见 [AGENTS.md](AGENTS.md) §5/§7 与
[ops-coverage.md](mars/reports/ops-coverage.md)）：

1. 不含 GPUToHPCC 转换 pass 的 C++ 实现源——包内仅预编译 `.a` + 接口头，
   `.inc` 生成物只覆盖方言层；源码级复现属厂商索取项（S5）；
2. GPUToHPCC pass 为部分转换契约——`gpu.return` 等不在其 legalization 集
   （gpu→hpcc 全量转换待厂商补全 pass）；
3. 无构建可复现性——预编译产物，与 Mars 栈全部预编译组件同口径；
4. 版本绑定——包与配套 SDK 世代绑定（htcc/运行时 ABI）；换 SDK 世代须换包
   重验（[AGENTS.md](AGENTS.md) §5-2）。

## 3. 功能

**核心能力**：

1. 作为 triton-mars 3.6 全源码构建的 `LLVM_SYSPATH` 底座（ttir→ttgir→MLIR→llir→htcc
   链的 MLIR/LLVM 层）；
2. HPCC 方言层——方言注册 + op/类型/属性（可回收声明式源 `.td`/`.h`/`.inc`）；
3. `mlir-opt --convert-gpu-to-hpcc` 转换契约——gpu.func kernel 体到 llvm.func
   的部分转换（memref ABI struct 解包 lowering）；
4. CPU-only 契约 runner（`mars/tests/run_all.sh`）——双二进制（mars_llvm 包线 +
   triton 3.9 内置线）一键门禁。

**测试覆盖**（只列本项目涉及的类别；逐项数据与方法见
[AGENTS.md](AGENTS.md) §6/§6A）：

| 覆盖类别 | 覆盖率 | 清单 |
|---|---|---|
| 算子（编译器映射面） | 3/4（75%） | [ops-coverage.md](mars/reports/ops-coverage.md) |

> 1 项不支持 = GPUToHPCC pass 本体不完整（`gpu.return` legalization 缺口，厂商
> 索取项）；初判不支持项在清单内单列、不计分母。

## 4. 提示词

复制以下提示词给 AI agent（完整版与约束见
[mars/PROMPT.md](mars/PROMPT.md)）：

```text
在 Mars HTHPCC 真机环境安装并验证 llvm-mars 二进制工具链包，按序执行、每步报告
结果、失败即止：
1. 环境检测：确认 HTHPCC 驱动与 SDK 在位（真卡步骤前 ht-smi 查 GPU 占用）；
2. 获取包：从本仓 Releases 页下载 mars_llvm 工具链包附件并解压到工作目录；
3. 接线：export LLVM_SYSPATH=<解压目录>/mars_llvm，并把 <解压目录>/mars_llvm/bin
   前置到 PATH；
4. 功能门禁：MLIR_OPT=<解压目录>/mars_llvm/bin/mlir-opt
   bash mars/tests/run_all.sh（CPU-only，exit 0 = ALL PASS）；
5. 下游消费：以本包为 LLVM_SYSPATH 构建 triton-mars 3.6，真卡验证 kernel。
```

## 5. 编译

无需编译（二进制包）——消费方式 = 解包后将 `LLVM_SYSPATH` 指向包根：

```bash
tar -xf mars_llvm3.10.2.6-x86_64.tar.xz -C <dir>
export LLVM_SYSPATH=<dir>/mars_llvm
```

## 6. 验证

```bash
# CPU-only 契约门禁（双二进制：mars_llvm 包线 / triton 3.9 内置线）
MLIR_OPT=<mars_llvm根>/bin/mlir-opt bash mars/tests/run_all.sh
```

> 下游真卡验证（triton-mars 3.6 全源码构建 + kernel）与逐项数据见
> [AGENTS.md](AGENTS.md) §6。

## 7. 运行（Demo）

```bash
tar -xf mars_llvm3.10.2.6-x86_64.tar.xz -C <dir>
export LLVM_SYSPATH=<dir>/mars_llvm     # triton-mars 3.6 构建底座
export PATH=<dir>/mars_llvm/bin:$PATH   # 包内工具（mlir-opt 等）
```

> 本仓无独立 Demo；消费 Demo = 以本包为 `LLVM_SYSPATH` 构建 triton-mars 3.6
> （详见 [AGENTS.md](AGENTS.md) §4）。

## 8. Requirements

1. **硬件**：Mars GPU（下游 kernel 真卡验证所需；包本体 CPU-only 消费）；
2. **软件门槛**：HTHPCC SDK ≥ 3.10.2.6（最低兼容约束；包与配套 SDK 世代绑定——
   确切绑定见 [AGENTS.md](AGENTS.md) §1/§5）；
3. **关键依赖**：无——契约 runner 仅 bash + 包内 `mlir-opt`；无 Python 依赖文件。

## 9. Release 情况

各版本以 tag 发布，工具链包全量附件 + sha256 清单（`MANIFEST.md`）；见
[Releases](../../releases) 页。
许可与引用：见 [LICENSE](LICENSE)（LLVM/MLIR 与 HPCC 方言源 = Apache-2.0
WITH LLVM-exception；二进制包产物 = Mars HTHPCC 软件栈分发物，受其 SDK 分发
条款约束）。

## Disclaimer / 免责声明

本仓库代码基于上游开源项目适配修改，仅供研究测试使用。运行产生的任何系统异常、GPU 硬件损坏、数据丢失等风险，均由使用者自行承担，仓库维护者不承担相关责任。使用即表示同意本声明。联系邮箱：labelnet@foxmail.com。

The code in this repository is adapted from upstream open-source projects for research and testing only. Users shall bear all risks including system exceptions, GPU hardware damage, data loss, etc. The maintainers are not liable for any damages. By using this code, you agree to this disclaimer. Contact: labelnet@foxmail.com.
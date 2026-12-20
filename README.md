# llvm-mars

## 概述

llvm-mars = **LLVM + HPCC 方言工具链**（Mars HTHPCC 平台）。本分支（`main` / `3.10.2.6`）为**二进制包版本线**：Mars HTHPCC 软件栈的 LLVM/MLIR 工具链包（`mars_llvm`，版本 3.10.2.6）——LLVM/MLIR 静态库（预编译）+ 头文件 + HPCC 方言源（LLVMIR 方言层 `.td`/`.h`/`.inc`，包内随附）+ HTCore 内建 + GPUToHPCC 转换层（预编译实现 + 接口头）。该包是 triton-mars 3.6 线的 `LLVM_SYSPATH` 编译依赖（triton 3.6 全源码构建即以此建成并真卡验证）。

- 上游：[LLVM Project](https://llvm.org/)（Apache-2.0 WITH LLVM-exception）
- mars 版本标识：`llvm3.10.2.6-hpcc3.10.2.6`
- 形态：**binary_only**（工具链包产物；完整源码仓需厂商提供——GPUToHPCC 转换 pass 的 C++ 实现不可从包内回收，见 AGENTS.md §7）
- 版本线布局：`main`/`3.10.2.6` = 二进制包版本线（本分支）；`triton-3.9` 分支 = triton-mars 编译依赖线（上游 LLVM 自 pin + 方言 overlay，见该分支 README）

## 特性

**包内容**（完整文件清单见 `mars_llvm_filelist.txt`，5391 条目）：

| 内容 | 说明 |
|---|---|
| `lib/`（523 个 `.a`） | LLVM/MLIR 静态库 + HPCC 方言库 + GPUToHPCC 转换库（预编译） |
| `include/` | LLVM/MLIR 头文件 + HPCC 方言头（`HPCCDialect.h` 等） |
| 方言源（包内） | `HPCCOps.td` 及 tablegen 生成物（`.h.inc`/`.cpp.inc`）——HPCC IR 方言的 op/类型/属性定义 |
| `bin/`、`share/` | 工具与辅助文件 |

- 编译目标：Mars GPU 两世代（架构编号见 AGENTS.md）
- **不含**：GPUToHPCC 转换 pass 的 C++ 实现源（包内仅预编译 `.a` 与接口头；`.inc` 生成物只覆盖方言层）——源码级复现属厂商索取项（S5）

## 编译

无需编译（二进制包）。消费方式 = 解包后将 `LLVM_SYSPATH` 指向包根（triton-mars 构建口径，详见 AGENTS.md §4）。

## 验证

- triton-mars 3.6 线以本包为 `LLVM_SYSPATH` 全源码构建成功，真卡 kernel 验证 PASS（vector-add `max|diff|=0.0`；sum-reduction rel 1.33e-06）
- 包完整性：sha256 / 大小 / 条目数见 `MANIFEST.md`

## 运行

```bash
tar -xf mars_llvm3.10.2.6-x86_64.tar.xz -C <dir>
export LLVM_SYSPATH=<dir>/mars_llvm    # triton-mars 构建环境变量
```

## Release 情况

各版本以 tag 发布，工具链包全量附件 + sha256 清单（`MANIFEST.md`）；见 [Releases](../../releases) 页。
许可与引用：见 [LICENSE](LICENSE)（LLVM/MLIR 与 HPCC 方言源 = Apache-2.0 WITH LLVM-exception；二进制包产物 = Mars HTHPCC 软件栈分发物，受 Mars HTHPCC SDK 分发条款约束）。

## Disclaimer / 免责声明

本仓库代码基于上游开源项目适配修改，仅供研究测试使用。运行产生的任何系统异常、GPU 硬件损坏、数据丢失等风险，均由使用者自行承担，仓库维护者不承担相关责任。使用即表示同意本声明。联系邮箱：labelnet@foxmail.com。

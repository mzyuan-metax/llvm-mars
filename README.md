# llvm-mars（triton-3.9 = triton-mars 编译依赖线）

## 概述

本分支（`triton-3.9`，tag `v24.0.0-b010a18d`）为 **triton-mars 编译依赖线**：triton-mars 3.9 线构建所消费的 LLVM 编译依赖状态 = **上游 LLVM 自 pin 版本 b010a18d（24-git 开发线）预编译开发包** + **HPCC 方言 overlay**（LLVMIR 方言层 `.td`/`.inc`/`.h`，与 triton-mars `third_party/mars` 树内同源）+ **24-git↔22-git 桥接配方**。背景：厂商 LLVM fork（22.0.0git）源码不可得（无公开 fork，S5 类索取项），3.9 线改走「上游 LLVM + 自含方言」路线——方言层从厂商工具链包回收（可回收部分），LLVM 底座直接用上游对应 commit。

- 上游：[LLVM Project](https://llvm.org/)（Apache-2.0 WITH LLVM-exception）；pin commit `b010a18d`
- mars 版本标识：`llvm24.0.0-hpcc3.10.2.6`
- 另一版本线：`main`/`3.10.2.6` = 二进制包版本线（厂商工具链包全量，见该分支）

## 特性

| 组件 | 说明 |
|---|---|
| LLVM 开发包 | `llvm-b010a18d-ubuntu-x64-1.tar.gz`（Release 附件；include/lib/bin，6017 条目，**纯上游内容、零 HPCC 成分**——实测核验） |
| HTCore 内建定义 | `hpcc-dialect/llvm/IR/IntrinsicsHTCore.td` + `.h`（`llvm.htc.*` 内建的 tablegen 源与生成头） |
| HPCC 方言 overlay | `hpcc-dialect/`（16 文件）：`HPCCOps.td` + tablegen 生成物（`.h.inc`/`.cpp.inc` ×10）+ `HPCCDialect.h` + `HPCCConversions.inc` + `GPUToHPCCPass.h` |
| 桥接配方 | 24-git↔22-git 经子进程文本交接（triton-mars 3.9 构建内实现，见 AGENTS.md §4） |

- 方言同源核验：`HPCCOps.td` / `HPCCDialect.h` 与 triton-mars `main`（3.9 线）`third_party/mars/include/mlir/Dialect/LLVMIR/` **逐字节一致**（sha256 核验，值见 `MANIFEST.md`）
- `GPUToHPCCPass.h` / `HPCCConversions.inc` / `IntrinsicsHTCore.*` 自厂商工具链包回收；**包内实现层 C++ 为零**（全量清单实证 `.cpp` 0 命中）——pass/内建 lowering 实现本体为闭源 `.a`，仅存于二进制包版本线

## 编译

triton-mars 3.9 线构建配方（消费方式）：

```bash
tar -xf llvm-b010a18d-ubuntu-x64-1.tar.gz -C <dir>
export LLVM_SYSPATH=<dir>/llvm-b010a18d-ubuntu-x64-1
# HPCC 方言 .td 自含于 triton 树（third_party/mars，tablegen 再生 10/10）
# 24-git↔22-git 桥接：构建内子进程文本交接（triton-mars AGENTS.md）
```

本分支自身无编译步骤（LLVM 包为预编译开发包 + 方言源文件）。

## 验证

- triton-mars 3.9 线以此依赖状态全源码构建成功（core+nvidia+amd 后端），真卡 5 kernel 全 PASS（matmul fp16 rel 5.3e-07，与 3.6 基线一致）
- 方言文件同一性：与 triton-mars `main` 树内逐字节一致（sha256，`MANIFEST.md`）
- LLVM 包纯上游性：包内 HPCC/htcore 成分 0 命中（清单扫描实证）

## 运行

消费方式 = triton-mars 3.9 线构建（`LLVM_SYSPATH` + 树内方言 `.td`）；构建产物经 htcc 链生成 Mars GPU kernel。

## Release 情况

tag `v24.0.0-b010a18d`：LLVM 开发包附件 + 方言源在库（`hpcc-dialect/`）+ sha256 清单（`MANIFEST.md`）；见 [Releases](../../releases) 页。
许可与引用：见 [LICENSE](LICENSE)（上游 LLVM = Apache-2.0 WITH LLVM-exception；方言源同许可；LLVM 开发包为上游预编译再分发）。

## Disclaimer / 免责声明

本仓库代码基于上游开源项目适配修改，仅供研究测试使用。运行产生的任何系统异常、GPU 硬件损坏、数据丢失等风险，均由使用者自行承担，仓库维护者不承担相关责任。使用即表示同意本声明。联系邮箱：labelnet@foxmail.com。

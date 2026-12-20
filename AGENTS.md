# AGENTS.md — llvm-mars（triton-mars 编译依赖线）

> 面向 AI agent 与开发者：本分支是什么、素材出处与回收路径、构建消费方式、已知限制。
> 本仓库内容零厂商源栈标识，统一 **hpcc / mars / ht** 口径。

## 1. 仓库概述

- **项目**：llvm-mars = LLVM + HPCC 方言工具链（Mars HTHPCC）。本分支（`triton-3.9`，tag `v24.0.0-b010a18d`）= **triton-mars 编译依赖线**：上游 LLVM 自 pin `b010a18d`（24-git）预编译开发包 + HPCC 方言 overlay + 24↔22 桥接配方。
- **mars 版本标识**：`llvm24.0.0-hpcc3.10.2.6`。
- **目标栈**：Mars HTHPCC（经 triton-mars 3.9 线消费；htcore1000/1500 编译目标在 triton 侧）。
- **分支布局**：`triton-3.9`（本线）；`main`/`3.10.2.6` = 二进制包版本线（厂商工具链包全量）。
- **路线背景**：厂商 LLVM fork（22.0.0git + HPCC 方言 + HTCore 内建 + GPUToHPCC 变换）源码不可得（GitHub 排查实证无公开 fork）→ triton 3.9 线改走「上游 LLVM 对应 commit + 自含方言」路线；本分支承载该路线的依赖实物。

## 2. 迁移规则与工具（素材出处与回收路径）

- **LLVM 开发包**：上游 LLVM commit `b010a18d`（24-git 开发线）的 ubuntu-x64 预编译开发包（include/lib/bin，6017 条目）——**纯上游内容**（包内 HPCC/htcore 成分 0 命中，清单扫描实证）；sha256/大小见 `MANIFEST.md`。获取路径：Release 附件，或上游 llvm/llvm-project 对应 commit 自建。
- **HPCC 方言 overlay 回收**：自厂商工具链包（二进制包版本线 `main` 的 mars_llvm 包）回收 `.td`/`.h`/`.inc`——`hpcc-dialect-files`（LLVMIR 方言层 12 文件）+ `GPUToHPCCPass.h`/`HPCCConversions.inc`（转换层接口）+ `IntrinsicsHTCore.td`/`.h`（HTCore 内建定义，llvm/IR 层）。**同一性核验**：`HPCCOps.td`/`HPCCDialect.h` 与 triton-mars `main` 树 `third_party/mars/include/mlir/Dialect/LLVMIR/` 逐字节一致（sha256）。
- **包内源码边界（2026-12-20 全量清单实证）**：HPCC/htcore 相关 19 文件全为声明式源（.td/.h/.inc），**`.cpp` 零命中**——实现层 C++（GPUToHPCC pass 本体、内建 lowering 等）仅存预编译 `.a`，不可从包回收。
- **再生路径**：方言 `.td` 为 tablegen 源——`.inc` 生成物可再生（triton-mars 3.9 构建内 10/10 再生实证）；改方言 = 改 `.td` 后再生。
- 发布规范参照本地 `mars-hpcc-github` 技能；构建链细节参照 `mars-hpcc-triton` 技能。

## 3. 目录结构

| 路径 | 说明 |
|---|---|
| `README.md` | 七节说明（本分支） |
| `MANIFEST.md` | LLVM 包 + 方言文件 sha256 清单与同一性核验值 |
| `hpcc-dialect/mlir/Dialect/LLVMIR/` | HPCC LLVMIR 方言：`HPCCOps.td` + 生成物 `.inc` ×10 + `HPCCDialect.h` + `HPCCConversions.inc` |
| `hpcc-dialect/mlir/Conversion/GPUToHPCC/` | `GPUToHPCCPass.h`（转换 pass 接口头；实现本体闭源，仅存于二进制包版本线） |
| `hpcc-dialect/llvm/IR/` | `IntrinsicsHTCore.td` + `.h`（HTCore 内建定义：`llvm.htc.*` 内建的 tablegen 源与生成头） |
| `LICENSE` | Apache-2.0 WITH LLVM-exception |

## 4. 构建指南（消费方式）

```bash
tar -xf llvm-b010a18d-ubuntu-x64-1.tar.gz -C <dir>
export LLVM_SYSPATH=<dir>/llvm-b010a18d-ubuntu-x64-1
# triton-mars 3.9 线构建（triton-mars 仓库口径）：
#   - HPCC 方言 .td 自含于 triton 树 third_party/mars（tablegen 再生 10/10）
#   - 24-git↔22-git 桥接：构建内子进程文本交接
```

- 本分支无编译步骤；LLVM 包为预编译开发包（上游再分发），方言为源文件。
- 换 LLVM pin 时：更新本分支 MANIFEST + 重跑 triton-mars 3.9 真卡 kernel 门禁（§6）。

## 5. 已知问题与规避

1. **GPUToHPCC 转换 pass 实现闭源**：本线只有接口头（`GPUToHPCCPass.h`）；pass 行为修改 = 厂商索取项（与二进制包版本线同口径）。triton 3.9 路线不依赖该 pass 的源码级修改（方言层自含即可构建）。
2. **24-git↔22-git 代差**：上游 pin（24-git）与厂商工具链（22-git）存在 LLVM 世代差——triton-mars 3.9 构建内以子进程文本交接桥接（triton-mars AGENTS.md §5 记录）；直接混用两代 LLVM 产物不可行。
3. **LLVM 包体积**：375MB（6017 条目）——Release 附件承载，树内不放二进制。

## 6. 验证状态

- triton-mars 3.9 线：以此依赖状态全源码构建成功（core+nvidia+amd 后端全编过），真卡 5 kernel 全 PASS（matmul fp16 rel 5.3e-07，与 3.6 基线一致）。
- 方言同一性：`HPCCOps.td`（sha256 `a378545f…`）/`HPCCDialect.h`（`6d0f91c1…`）与 triton-mars `main` 树内逐字节一致（2026-12-20 核验）。
- LLVM 包纯上游性：6017 条目清单 HPCC/htcore 命中 0（2026-12-20 核验）。

## 7. 已知限制/边界

- 本线是**编译依赖承载**，不是 LLVM fork 源码仓——完整 fork 源（含 GPUToHPCC pass 实现、HTCore 内建 C++ 源）仍为 S5 类厂商索取项。
- 方言 overlay 与 triton-mars 树内副本是**双副本关系**（本仓 = 权威源；triton 树内 = 构建消费副本）——改方言时两处同步（或 triton 侧改引本仓）。
- LLVM 包为 ubuntu-x64 预编译（glibc 系）；其他平台需自上游 commit 重建。

## 8. 相关

- 上游：LLVM Project（Apache-2.0 WITH LLVM-exception），pin commit `b010a18d`。
- 消费方仓库：triton-mars（3.9 线；`third_party/mars` 树内方言副本）。
- 姊妹线：`main`/`3.10.2.6`（二进制包版本线，厂商工具链包全量）。
- 技能：本地 `mars-hpcc-triton`（3.9 线构建/桥接细节）、`mars-hpcc-github`（发布规范）。

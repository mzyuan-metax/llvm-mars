# MANIFEST — triton-mars 编译依赖线

## LLVM 开发包（Release 附件）

| 项 | 值 |
|---|---|
| 文件 | `llvm-b010a18d-ubuntu-x64-1.tar.gz` |
| 上游 pin | llvm/llvm-project commit `b010a18d`（24-git 开发线） |
| sha256 | `a8f2966fc8caff3c8c7b8637da341231c432ba0005ce9d960b097c5e00e78428` |
| 大小 | 375,661,711 B |
| 条目数 | 6017（include/ + lib/ + bin/） |
| 纯上游核验 | 包内 HPCC/htcore 成分 **0 命中**（清单扫描，2026-12-20） |

## HPCC 方言 overlay（树内 `hpcc-dialect/`，sha256 前 16 位）

| 文件 | sha256 |
|---|---|
| `llvm/IR/IntrinsicsHTCore.td` | `d77ad1654a117353` |
| `llvm/IR/IntrinsicsHTCore.h` | `4806d19fcf326151` |
| `mlir/Dialect/LLVMIR/HPCCOps.td` | `a378545f129b932b` |
| `mlir/Dialect/LLVMIR/HPCCDialect.h` | `6d0f91c14dce91f1` |
| `mlir/Dialect/LLVMIR/HPCCConversions.inc` | `1bc727279f49d818` |
| `mlir/Dialect/LLVMIR/HPCCOps.h.inc` | `47c83a4e556f9706` |
| `mlir/Dialect/LLVMIR/HPCCOps.cpp.inc` | `7d7a9e32c4212267` |
| `mlir/Dialect/LLVMIR/HPCCOpsAttributes.h.inc` | `c30b096a0d3191c6` |
| `mlir/Dialect/LLVMIR/HPCCOpsAttributes.cpp.inc` | `acb95ae7647b84cf` |
| `mlir/Dialect/LLVMIR/HPCCOpsDialect.h.inc` | `b6c22f914fa51aef` |
| `mlir/Dialect/LLVMIR/HPCCOpsDialect.cpp.inc` | `b20374c443e66af3` |
| `mlir/Dialect/LLVMIR/HPCCOpsEnums.h.inc` | `84987a34b91f2fa1` |
| `mlir/Dialect/LLVMIR/HPCCOpsEnums.cpp.inc` | `57a3245555cd6879` |
| `mlir/Dialect/LLVMIR/HPCCOpsTypes.h.inc` | `f8823e53fc4e9a9a` |
| `mlir/Dialect/LLVMIR/HPCCOpsTypes.cpp.inc` | `223001fa6ca195d5` |
| `mlir/Conversion/GPUToHPCC/GPUToHPCCPass.h` | `95a0494c349a827f` |

## 同一性核验（与 triton-mars `main` 树对照，2026-12-20）

| 文件 | triton-mars `third_party/mars/include/mlir/...` | 本仓 | 结论 |
|---|---|---|---|
| `HPCCOps.td` | `a378545f129b932b` | `a378545f129b932b` | 逐字节一致 |
| `HPCCDialect.h` | `6d0f91c14dce91f1` | `6d0f91c14dce91f1` | 逐字节一致 |

`GPUToHPCCPass.h` / `HPCCConversions.inc` 不在 triton-mars 树内（自厂商工具链包回收，转换层接口）。

## 校验方法

```bash
sha256sum llvm-b010a18d-ubuntu-x64-1.tar.gz
# 期望: a8f2966fc8caff3c8c7b8637da341231c432ba0005ce9d960b097c5e00e78428
cd hpcc-dialect && find . -type f | sort | xargs sha256sum   # 对照上表
```

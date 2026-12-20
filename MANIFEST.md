# MANIFEST — mars_llvm 二进制包版本线

## 包标识

| 项 | 值 |
|---|---|
| 文件 | `mars_llvm3.10.2.6-x86_64.tar.xz` |
| sha256 | `ecef4ab3dde77ca6ee116a44653aaad1fcecb0b8c205d73b0361e96ed954c2c1` |
| 大小 | 865,397,332 B |
| 条目数 | 5391（全量清单 `mars_llvm_filelist.txt`） |
| mars 版本标识 | `llvm3.10.2.6-hpcc3.10.2.6` |
| 配套 SDK | Mars HTHPCC SDK 3.10.2.6 |

## 包结构（顶层）

```
mars_llvm/
├── bin/        工具
├── include/    LLVM/MLIR 头文件 + HPCC 方言头
├── lib/        静态库（523 个 .a：LLVM/MLIR + HPCC 方言 + GPUToHPCC 转换）
└── share/      辅助
```

## 内容构成（按清单统计）

| 类别 | 条目数 | 说明 |
|---|---|---|
| `.a` 静态库 | 523 | 预编译（LLVM 22.0.0git 基线 + HPCC 扩展；含 GPUToHPCC 转换库） |
| `.td` / `.h` / `.inc` | 4062 | 头文件 + HPCC 方言源（`HPCCOps.td` 及 tablegen 生成物）+ LLVM/MLIR 头 |
| 其他（bin/share 等） | ~1306 | 工具与辅助文件 |

## 校验方法

```bash
sha256sum mars_llvm3.10.2.6-x86_64.tar.xz
# 期望: ecef4ab3dde77ca6ee116a44653aaad1fcecb0b8c205d73b0361e96ed954c2c1
tar -tf mars_llvm3.10.2.6-x86_64.tar.xz | wc -l
# 期望: 5391（含目录条目，与 mars_llvm_filelist.txt 对齐）
```

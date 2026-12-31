# PROMPT — llvm-mars 完整提示词

> README「提示词」节的完整版载体（结构化文档，非「技能」）。精简可复制版在根
> `README.md` / `README_CN.md` §4；约束与口径以本文件 + [AGENTS.md](../AGENTS.md) 为准。

## 完整提示词

```text
在 Mars HTHPCC 真机环境安装并验证 llvm-mars 二进制工具链包，按序执行、每步报告
结果、失败即止：
1. 环境检测：确认 HTHPCC 驱动与 SDK 在位（ht-smi 查 GPU 占用与驱动状态）；
2. 获取包：从本仓 Releases 页下载 mars_llvm 工具链包附件（tar.xz，sha256 与
   MANIFEST.md 核对）并解压到工作目录；
3. 接线：export LLVM_SYSPATH=<解压目录>/mars_llvm；如需包内工具（mlir-opt 等），
   把 <解压目录>/mars_llvm/bin 前置到 PATH；
4. 功能门禁：MLIR_OPT=<解压目录>/mars_llvm/bin/mlir-opt
   bash mars/tests/run_all.sh（CPU-only 契约门禁：mlir-opt 在位 + hpcc 方言注册
   + --convert-gpu-to-hpcc pass 在位 + arith 直通 roundtrip；exit 0 = ALL PASS）；
5. 下游消费：以本包为 LLVM_SYSPATH 全源码构建 triton-mars 3.6，真卡验证 kernel
   （vector-add / sum-reduction 口径见 AGENTS.md §6）。
```

## 约束

1. **GPU 纪律**：真卡操作前 `ht-smi` 查占用（共享机并发负载会触发驱动队列超时）；
   遵守部署→占用→测试→释放闭环；
2. **CPU-only 优先**：契约 runner 不需 GPU；真卡步骤仅限下游消费验证；
3. **版本绑定**：包与配套 SDK 世代绑定（htcc/运行时 ABI）——换 SDK 世代须换包
   重验（AGENTS.md §5-2），不得跨世代混用；
4. **不改包内容**：包为预编译分发物；树内只放清单/文档，产物由 Release 附件承载；
5. **红线**：对外文本零厂商标识、零 GPU 型号（泛称 Mars GPU）、README 零 SDK
   版本号（最低约束形式除外）——见 `mars-hpcc-github` 技能 §0/§5.2。

## 相关

- 分支形态与版本线：[AGENTS.md](../AGENTS.md) §1；
- 消费方式（triton-mars 3.6）：AGENTS.md §4；验证状态：AGENTS.md §6/§6A；
- 覆盖清单：[reports/ops-coverage.md](reports/ops-coverage.md)；
  时延台账：[PERF.md](PERF.md)。
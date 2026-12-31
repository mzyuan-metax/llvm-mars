# llvm-mars

[中文版](README_CN.md)

## 1. Overview

llvm-mars is the LLVM + HPCC dialect toolchain layer of the Mars HTHPCC platform.
This branch (`main`) is the **binary package line**: the prebuilt LLVM/MLIR
toolchain package (`mars_llvm`) distributed with the Mars HTHPCC software stack.

1. **Positioning**: LLVM/MLIR toolchain + HPCC dialect extension layer (dialect
   definitions + HTCore intrinsics + GPUToHPCC conversion layer) — the LLVM/MLIR
   base for downstream builds such as triton-mars.
2. **Form of this line**: **binary_only** — a distribution copy of the vendor
   toolchain package: prebuilt LLVM/MLIR static libraries + headers + HPCC dialect
   sources (LLVMIR-dialect-layer `.td`/`.h`/`.inc`, bundled in the package) +
   HTCore intrinsics + GPUToHPCC conversion layer (prebuilt implementation +
   interface headers).
3. **Consumer**: the `LLVM_SYSPATH` build dependency of the triton-mars 3.6 line —
   a full-source triton 3.6 build was completed with this package and verified on
   a real Mars GPU.
4. **Form decision**: the GPUToHPCC conversion pass implementation is handwritten
   C++ and cannot be recovered from the package (prebuilt `.a` + interface headers
   only) — source-level reproduction is a vendor request item (see
   [AGENTS.md](AGENTS.md) §7).

> Upstream: [LLVM Project](https://llvm.org/) (Apache-2.0 WITH LLVM-exception).

### Version

| Branch | Upstream baseline | Line | Notes |
|---|---|---|---|
| `main` | LLVM 22.0.0git (vendor fork, in-package) | Binary toolchain package line (this branch) | `mars_llvm` package; contract runner + docs + latency baseline on top of tag `v3.10.2.6` |
| `3.10.2.6` | LLVM 22.0.0git (vendor fork, in-package) | Version branch of the same line | Mirrors the contract runner |
| `triton-3.9` | LLVM 24.0.0git @ `b010a18d` | Triton build dependency line | Pinned upstream LLVM + dialect overlay with checked-in `.inc`; tag `v24.0.0-b010a18d` |
| `source` | LLVM 24.0.0git @ `b010a18d` | Source line | Layer + patch + recipe; full port tree as a Release attachment; tag `v24.0.0-b010a18d-source` |

> Release identifiers (including the SDK version) live in [AGENTS.md](AGENTS.md)
> and tags/branch names (the legitimate version carriers); the body text of this
> README records no SDK version number except the minimum-constraint form in §8.

## 2. Features

**Package contents** (full file list: `mars_llvm_filelist.txt`, 5391 entries):

1. `lib/` — 523 prebuilt `.a` static libraries: LLVM/MLIR + HPCC dialect libs +
   GPUToHPCC transform libs;
2. `include/` — LLVM/MLIR headers + HPCC dialect headers (e.g. `HPCCDialect.h`);
3. Dialect sources (in-package) — `HPCCOps.td` + tablegen products
   (`.h.inc`/`.cpp.inc`): op/type/attribute definitions of the HPCC IR dialect;
4. `bin/`, `share/` — tools and auxiliary files;
5. Compile targets: two Mars GPU generations (architecture identifiers: see
   [AGENTS.md](AGENTS.md)).

**Unsupported / known limitations** (details: [AGENTS.md](AGENTS.md) §5/§7 and
[ops-coverage.md](mars/reports/ops-coverage.md)):

1. No C++ implementation source for the GPUToHPCC conversion pass — the package
   ships prebuilt `.a` + interface headers only, and the `.inc` products cover the
   dialect layer only; source-level reproduction is a vendor request item (S5);
2. The GPUToHPCC pass is a partial-conversion contract — `gpu.return` and friends
   are not in its legalization set (full gpu→hpcc conversion awaits the vendor
   pass completion);
3. No build reproducibility — prebuilt artifacts, same policy as every prebuilt
   component of the Mars stack;
4. Version binding — the package is bound to its SDK generation (htcc/runtime
   ABI); an SDK-generation change requires swapping the package and re-verifying
   ([AGENTS.md](AGENTS.md) §5-2).

## 3. Functionality

**Core capabilities**:

1. Serve as the `LLVM_SYSPATH` base for full-source triton-mars 3.6 builds (the
   MLIR/LLVM layer of the ttir→ttgir→MLIR→llir→htcc chain);
2. HPCC dialect layer — dialect registration + ops/types/attributes from
   recoverable declarative sources (`.td`/`.h`/`.inc`);
3. `mlir-opt --convert-gpu-to-hpcc` conversion contract — partial conversion of
   gpu.func kernel bodies to llvm.func (memref ABI struct unpacking);
4. CPU-only contract runner (`mars/tests/run_all.sh`) — one-click gate over both
   binaries (mars_llvm package line + triton 3.9 built-in line).

**Test coverage** (only categories this project involves are listed; per-item
data and methods: [AGENTS.md](AGENTS.md) §6/§6A):

| Coverage category | Coverage | List |
|---|---|---|
| Operators (compiler mapping surface) | 3/4 (75%) | [ops-coverage.md](mars/reports/ops-coverage.md) |

> The 1 non-supported item = the incomplete GPUToHPCC pass body (`gpu.return`
> legalization gap, a vendor request item); tentatively-unsupported items are
> tracked in the list and excluded from the denominator.

## 4. Prompt

Copy the following prompt to an AI agent (full version and constraints:
[mars/PROMPT.md](mars/PROMPT.md)):

```text
Install and verify the llvm-mars binary toolchain package on a Mars HTHPCC
real-card machine, executing in order, reporting each step's result, stopping
on failure:
1. Environment check: confirm the HTHPCC driver and SDK are in place (check
   GPU occupancy with ht-smi before any real-card step);
2. Obtain the package: download the mars_llvm toolchain package attachment from
   this repository's Releases page and extract it to a working directory;
3. Wire up: export LLVM_SYSPATH=<extract-dir>/mars_llvm and prepend
   <extract-dir>/mars_llvm/bin to PATH;
4. Functional gate: MLIR_OPT=<extract-dir>/mars_llvm/bin/mlir-opt
   bash mars/tests/run_all.sh (CPU-only; exit 0 = ALL PASS);
5. Downstream consumption: build triton-mars 3.6 with this package as
   LLVM_SYSPATH and verify kernels on the real card.
```

## 5. Build

No build step (binary package) — consumption = extract + point `LLVM_SYSPATH` at
the package root:

```bash
tar -xf mars_llvm3.10.2.6-x86_64.tar.xz -C <dir>
export LLVM_SYSPATH=<dir>/mars_llvm
```

## 6. Verify

```bash
# CPU-only contract gate (dual binaries: mars_llvm package line / triton 3.9 built-in line)
MLIR_OPT=<mars_llvm-root>/bin/mlir-opt bash mars/tests/run_all.sh
```

> Downstream real-card verification (triton-mars 3.6 full-source build + kernels)
> and per-item data: [AGENTS.md](AGENTS.md) §6.

## 7. Run (Demo)

```bash
tar -xf mars_llvm3.10.2.6-x86_64.tar.xz -C <dir>
export LLVM_SYSPATH=<dir>/mars_llvm     # triton-mars 3.6 build base
export PATH=<dir>/mars_llvm/bin:$PATH   # in-package tools (mlir-opt etc.)
```

> This repository ships no standalone demo; the consumption demo = building
> triton-mars 3.6 with this package as `LLVM_SYSPATH` (details:
> [AGENTS.md](AGENTS.md) §4).

## 8. Requirements

1. **Hardware**: Mars GPU (required for downstream kernel real-card verification;
   the package itself is consumed CPU-only);
2. **Software threshold**: HTHPCC SDK ≥ 3.10.2.6 (minimum compatibility
   constraint; the package is bound to its SDK generation — exact binding:
   [AGENTS.md](AGENTS.md) §1/§5);
3. **Key dependencies**: none — the contract runner uses bash + the in-package
   `mlir-opt` only; no Python dependency files.

## 9. Release Status

Each version is released by tag with the full toolchain package attachment +
sha256 manifest (`MANIFEST.md`); see the [Releases](../../releases) page.
License and citation: see [LICENSE](LICENSE) (LLVM/MLIR and the HPCC dialect
sources = Apache-2.0 WITH LLVM-exception; the binary package artifact = a Mars
HTHPCC software-stack distribution, subject to its SDK distribution terms).

## Disclaimer / 免责声明

本仓库代码基于上游开源项目适配修改，仅供研究测试使用。运行产生的任何系统异常、GPU 硬件损坏、数据丢失等风险，均由使用者自行承担，仓库维护者不承担相关责任。使用即表示同意本声明。联系邮箱：labelnet@foxmail.com。

The code in this repository is adapted from upstream open-source projects for research and testing only. Users shall bear all risks including system exceptions, GPU hardware damage, data loss, etc. The maintainers are not liable for any damages. By using this code, you agree to this disclaimer. Contact: labelnet@foxmail.com.
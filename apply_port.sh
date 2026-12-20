#!/bin/bash
# apply_port.sh — apply the HPCC port layer onto a pristine llvm-project tree.
#
# Base: llvm-project @ b010a18d2b648cab83c83967ff26b8fde11acdc6 (2026-08-03)
#   fetch: git clone https://github.com/llvm/llvm-project && git checkout <sha>
#   (or the source tarball of that commit)
#
# Usage: ./apply_port.sh <path-to-pristine-llvm-project-tree>
set -euo pipefail

TREE="${1:?usage: apply_port.sh <path-to-pristine-llvm-project-tree>}"
HERE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

[ -f "$TREE/llvm/include/llvm/IR/Intrinsics.td" ] || {
  echo "error: $TREE does not look like an llvm-project tree" >&2; exit 1; }

# 1) new files (upstream-relative layout under hpcc-layer/)
cp -r "$HERE/hpcc-layer/." "$TREE/"

# 2) integration edits (4 upstream files)
patch -p1 -d "$TREE" < "$HERE/port.patch"

echo "port applied to $TREE"
echo "build: cmake -S <tree>/llvm -B <build> -DLLVM_ENABLE_PROJECTS=mlir -G Ninja"
echo "       ninja -C <build> MLIRHPCCDialect intrinsics_gen"

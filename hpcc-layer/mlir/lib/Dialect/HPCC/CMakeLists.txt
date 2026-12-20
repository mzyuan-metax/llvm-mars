# HPCC dialect library: compiles the tablegen output of HPCCOps.td (generated
# by MLIRHPCCOpsIncGen in mlir/include/mlir/Dialect/LLVMIR/CMakeLists.txt)
# against the in-tree LLVM/MLIR.
add_mlir_library(MLIRHPCCDialect
  HPCCOps.cpp

  DEPENDS
  MLIRHPCCOpsIncGen
  MLIRPtrMemorySpaceInterfacesIncGen
  intrinsics_gen

  LINK_LIBS PUBLIC
  MLIRIR
  MLIRSupport
)

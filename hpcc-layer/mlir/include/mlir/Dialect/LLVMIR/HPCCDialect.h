//===- HPCCDialect.h - MLIR HPCC IR dialect ---------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
//
// This file defines the HPCC IR dialect in MLIR, containing HPCC operations and
// HPCC specific extensions to the LLVM type system.
//
//===----------------------------------------------------------------------===//

#ifndef MLIR_DIALECT_LLVMIR_HPCCDIALECT_H_
#define MLIR_DIALECT_LLVMIR_HPCCDIALECT_H_

#include "mlir/Bytecode/BytecodeOpInterface.h"
#include "mlir/Dialect/LLVMIR/LLVMDialect.h"
#include "mlir/IR/Dialect.h"
#include "mlir/IR/OpDefinition.h"
#include "mlir/Interfaces/SideEffectInterfaces.h"

#include "mlir/Dialect/LLVMIR/HPCCOpsEnums.h.inc"

namespace mlir {
namespace HPCC {

// Shared memory has 128-bit alignment
constexpr int kSharedMemoryAlignmentBit = 128;

/// HPCC memory space identifiers.
enum HPCCMemorySpace {
  /// Global memory space identifier.
  kGlobalMemorySpace = 1,
  /// Shared memory space identifier.
  kSharedMemorySpace = 3
};

} // namespace HPCC
} // namespace mlir

///// Ops /////
#define GET_ATTRDEF_CLASSES
#include "mlir/Dialect/LLVMIR/HPCCOpsAttributes.h.inc"

#define GET_OP_CLASSES
#include "mlir/Dialect/LLVMIR/HPCCOps.h.inc"

#include "mlir/Dialect/LLVMIR/HPCCOpsDialect.h.inc"

#endif /* MLIR_DIALECT_LLVMIR_HPCCDIALECT_H_ */

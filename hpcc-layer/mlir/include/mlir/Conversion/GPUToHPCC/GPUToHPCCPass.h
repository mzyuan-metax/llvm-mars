//===- GPUToHPCCPass.h - Convert GPU kernel to HPCC dialect -----*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
#ifndef MLIR_CONVERSION_GPUTOHPCC_GPUTOHPCCPASS_H_
#define MLIR_CONVERSION_GPUTOHPCC_GPUTOHPCCPASS_H_

#include "mlir/Conversion/LLVMCommon/LoweringOptions.h"
#include "mlir/Dialect/LLVMIR/LLVMTypes.h"
#include <memory>

namespace mlir {
class LLVMTypeConverter;
class ConversionTarget;
class RewritePatternSet;
class Pass;

namespace gpu {
class GPUModuleOp;
class MMAMatrixType;
} // namespace gpu

#define GEN_PASS_DECL_CONVERTGPUOPSTOHPCCOPS
#include "mlir/Conversion/Passes.h.inc"

LLVM::LLVMStructType convertMMAToLLVMType(gpu::MMAMatrixType type);

/// Configure target to convert from the GPU dialect to HPCC.
void configureGpuToHPCCConversionLegality(ConversionTarget &target);

/// Collect a set of patterns to convert from the GPU dialect to HPCC.
void populateGpuToHPCCConversionPatterns(const LLVMTypeConverter &converter,
                                         RewritePatternSet &patterns,
                                         PatternBenefit benefit = 1);

/// Populate patterns that lower certain arith and math dialect ops to
/// libdevice calls.
void populateHPCCLibDeviceConversionPatterns(const LLVMTypeConverter &converter,
                                             RewritePatternSet &patterns,
                                             PatternBenefit benefit = 1);

/// Populate GpuSubgroupReduce pattern to HPCC. It generates a specific hpcc
/// op that is not available on every GPU.
void populateGpuSubgroupReduceOpLoweringPattern(LLVMTypeConverter &converter,
                                                RewritePatternSet &patterns);

/// Collect a set of patterns to convert WMMA ops from GPU dialect to HPCC.
void populateGpuWMMAToHPCCConversionPatterns(LLVMTypeConverter &converter,
                                             RewritePatternSet &patterns);
} // namespace mlir

#endif // MLIR_CONVERSION_GPUTOHPCC_GPUTOHPCCPASS_H_

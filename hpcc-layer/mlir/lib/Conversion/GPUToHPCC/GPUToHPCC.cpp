//===- GPUToHPCC.cpp - GPU dialect to HPCC dialect conversion ---*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
//
// GPU -> HPCC conversion for the Mars HTHPCC stack, reconstructed on the
// upstream llvm-project base from recovered vendor contracts:
//
// - Interface: vendor header mlir/Conversion/GPUToHPCC/GPUToHPCCPass.h
//   (recovered; populate/configure declarations).
// - Conversion surface: vendor symbol table of libMLIRGPUToHPCCTransforms.a
//   (13 HPCC op constructions = gpu::index_lowering over BlockId/ThreadId/
//   BlockDim/GridDim + gpu.barrier -> hpcc.barrier; GPUCommon FuncOp/Printf/
//   DynamicSharedMemory lowerings; arith/cf/func/memref LLVM populates;
//   gpu GlobalId/Shuffle/AllReduce normalization rewrites).
// - Behavior calibration: vendor mlir-opt oracle (SDK 3.10.2.6, 2026-12-20):
//   gpu.barrier -> hpcc.barrier; func.func -> llvm.func; math.sqrt(f32) ->
//   llvm.call @hc_math_func_sqrtf; gpu.module/gpu.YieldOp stay legal;
//   gpu.return fails legalization (no pattern); unused index ops DCE.
// - Structure mirrors upstream LowerGpuOpsToNVVMOps.cpp.
//
// Known deviations from the vendor binary (see AGENTS.md):
// - populateGpuSubgroupReduceOpLoweringPattern / populateGpuWMMAToHPCC... /
//   convertMMAToLLVMType are declared in the recovered header but have no
//   implementation in the vendor library either (dead declarations); they are
//   not wired here.
// - gpu.return has no pattern (matches vendor: legalization error).
//
//===----------------------------------------------------------------------===//

#include "mlir/Conversion/GPUToHPCC/GPUToHPCCPass.h"

#include "mlir/Conversion/ArithToLLVM/ArithToLLVM.h"
#include "mlir/Conversion/ControlFlowToLLVM/ControlFlowToLLVM.h"
#include "mlir/Conversion/ConvertToLLVM/ToLLVMPass.h"
#include "mlir/Conversion/ConvertToLLVM/ToLLVMInterface.h"
#include "mlir/Conversion/FuncToLLVM/ConvertFuncToLLVM.h"
#include "mlir/Conversion/LLVMCommon/ConversionTarget.h"
#include "mlir/Conversion/LLVMCommon/LoweringOptions.h"
#include "mlir/Conversion/LLVMCommon/TypeConverter.h"
#include "mlir/Conversion/MemRefToLLVM/MemRefToLLVM.h"
#include "mlir/Dialect/Arith/IR/Arith.h"
#include "mlir/Dialect/ControlFlow/IR/ControlFlowOps.h"
#include "mlir/Dialect/Func/IR/FuncOps.h"
#include "mlir/Dialect/GPU/IR/GPUDialect.h"
#include "mlir/Dialect/GPU/Transforms/Passes.h"
#include "mlir/Dialect/LLVMIR/HPCCDialect.h"
#include "mlir/Dialect/LLVMIR/HPCCOps.h.inc"
#include "mlir/Dialect/LLVMIR/LLVMDialect.h"
#include "mlir/Dialect/Math/IR/Math.h"
#include "mlir/Dialect/MemRef/IR/MemRef.h"
#include "mlir/IR/SymbolTable.h"
#include "mlir/Transforms/DialectConversion.h"
#include "mlir/Transforms/GreedyPatternRewriteDriver.h"
#include "../GPUCommon/GPUOpsLowering.h"
#include "../GPUCommon/IndexIntrinsicsOpLowering.h"

#define GEN_PASS_DEF_CONVERTGPUOPSTOHPCCOPS
#include "mlir/Conversion/Passes.h.inc"

namespace mlir {
namespace {

/// gpu.barrier -> hpcc.barrier
struct ConvertBarrierOpToHPCC : public ConvertOpToLLVMPattern<gpu::BarrierOp> {
  using ConvertOpToLLVMPattern<gpu::BarrierOp>::ConvertOpToLLVMPattern;

  LogicalResult
  matchAndRewrite(gpu::BarrierOp op, OpAdaptor adaptor,
                  ConversionPatternRewriter &rewriter) const override {
    rewriter.replaceOpWithNewOp<HPCC::BarrierOp>(op);
    return success();
  }
};

/// math.<op> -> call to the SDK math library function (hc_math_func_* family,
/// resolved at link time from the platform math library). The declaration is
/// hoisted to the nearest symbol table on first use (mirrors MathToLibm).
template <typename Op>
struct MathToHcMathFuncCall : public ConvertOpToLLVMPattern<Op> {
  StringRef floatName;
  StringRef doubleName;

  MathToHcMathFuncCall(const LLVMTypeConverter &converter,
                       PatternBenefit benefit, StringRef floatName,
                       StringRef doubleName)
      : ConvertOpToLLVMPattern<Op>(converter, benefit), floatName(floatName),
        doubleName(doubleName) {}

  LogicalResult
  matchAndRewrite(Op op, typename Op::Adaptor adaptor,
                  ConversionPatternRewriter &rewriter) const override {
    Type resultType = op.getType();
    if (!isa<Float32Type, Float64Type>(resultType))
      return failure();
    if (adaptor.getOperands().empty())
      return failure();
    Type operandType = adaptor.getOperands()[0].getType();
    StringRef name = isa<Float64Type>(resultType) ? doubleName : floatName;

    Operation *symbolTableOp = SymbolTable::getNearestSymbolTable(op);
    if (!symbolTableOp)
      return failure();

    // Forward declare if not already present.
    if (!SymbolTable::lookupSymbolIn(symbolTableOp, name)) {
      OpBuilder::InsertionGuard guard(rewriter);
      rewriter.setInsertionPointToStart(&symbolTableOp->getRegion(0).front());
      LLVM::LLVMFunctionType funcType =
          LLVM::LLVMFunctionType::get(resultType, {operandType});
      LLVM::LLVMFuncOp::create(rewriter, rewriter.getUnknownLoc(), name,
                               funcType);
    }

    rewriter.replaceOpWithNewOp<LLVM::CallOp>(op, resultType,
                                              FlatSymbolRefAttr::get(rewriter.getContext(), name),
                                              adaptor.getOperands());
    return success();
  }
};

struct LowerGpuOpsToHPCCOpsPass final
    : public ::impl::ConvertGpuOpsToHPCCOpsBase<LowerGpuOpsToHPCCOpsPass> {
  using Base::Base;

  void getDependentDialects(DialectRegistry &registry) const override {
    Base::getDependentDialects(registry);
    registerConvertToLLVMDependentDialectLoading(registry);
  }

  void runOnOperation() override {
    Operation *root = getOperation();
    MLIRContext *ctx = &getContext();

    LowerToLLVMOptions options(ctx);
    LLVMTypeConverter converter(ctx, options);

    // Target-independent gpu normalization rewrites (vendor call graph):
    // gpu.global_id -> block_id/thread_id arithmetic, gpu.shuffle splitting,
    // gpu.all_reduce -> shuffle sequences.
    {
      RewritePatternSet normalizePatterns(ctx);
      populateGpuGlobalIdPatterns(normalizePatterns);
      populateGpuShufflePatterns(normalizePatterns);
      populateGpuAllReducePatterns(normalizePatterns);
      if (failed(applyPatternsGreedily(root, std::move(normalizePatterns))))
        return signalPassFailure();
    }

    LLVMConversionTarget target(*ctx);
    RewritePatternSet patterns(ctx);

    // Higher benefit so HPCC patterns run before generic LLVM lowering.
    populateGpuToHPCCConversionPatterns(converter, patterns,
                                        /*benefit=*/10);
    populateHPCCLibDeviceConversionPatterns(converter, patterns);

    // Standard LLVM lowering for the supporting dialects.
    arith::populateArithToLLVMConversionPatterns(converter, patterns);
    cf::populateControlFlowToLLVMConversionPatterns(converter, patterns);
    populateFuncToLLVMConversionPatterns(converter, patterns);
    populateFinalizeMemRefToLLVMConversionPatterns(converter, patterns);

    // GPUCommon lowerings (vendor symbol surface).
    GPUFuncOpLoweringOptions funcOpts;
    funcOpts.allocaAddrSpace = 0;    // private memory
    funcOpts.workgroupAddrSpace = 3; // hpcc shared address space (HPCCOps.td)
    patterns.add<GPUFuncOpLowering>(converter, funcOpts);
    patterns.add<GPUPrintfOpToVPrintfLowering>(converter);
    patterns.add<GPUDynamicSharedMemoryOpLowering>(converter);

    configureGpuToHPCCConversionLegality(target);
    ConversionConfig config;
    if (failed(
            applyPartialConversion(root, target, std::move(patterns), config)))
      signalPassFailure();
  }
};

} // namespace

void configureGpuToHPCCConversionLegality(ConversionTarget &target) {
  target.addIllegalOp<func::FuncOp>();
  target.addIllegalOp<cf::AssertOp>();
  target.addLegalDialect<::mlir::LLVM::LLVMDialect>();
  target.addLegalDialect<::mlir::HPCC::HPCCDialect>();
  target.addIllegalDialect<::mlir::gpu::GPUDialect>();
  target.addIllegalOp<math::SqrtOp, math::SinOp, math::CosOp, math::ExpOp,
                      math::LogOp, math::Log2Op, math::Log10Op, math::FloorOp,
                      math::CeilOp, math::RoundOp, math::TanhOp,
                      math::ErfOp>();

  // Containers stay legal (same rationale as upstream GPUToNVVM: replacing
  // non-root container ops is not supported by a single conversion).
  target.addLegalOp<gpu::YieldOp, gpu::GPUModuleOp>();
}

void populateGpuToHPCCConversionPatterns(
    const LLVMTypeConverter &converter, RewritePatternSet &patterns,
    PatternBenefit benefit) {
  using namespace ::mlir::gpu;
  patterns.add<::mlir::gpu::index_lowering::OpLowering<
      BlockIdOp, ::mlir::HPCC::BlockIdXOp, ::mlir::HPCC::BlockIdYOp,
      ::mlir::HPCC::BlockIdZOp>>(converter, benefit);
  patterns.add<::mlir::gpu::index_lowering::OpLowering<
      ThreadIdOp, ::mlir::HPCC::ThreadIdXOp, ::mlir::HPCC::ThreadIdYOp,
      ::mlir::HPCC::ThreadIdZOp>>(converter, benefit);
  patterns.add<::mlir::gpu::index_lowering::OpLowering<
      BlockDimOp, ::mlir::HPCC::BlockDimXOp, ::mlir::HPCC::BlockDimYOp,
      ::mlir::HPCC::BlockDimZOp>>(converter, benefit);
  patterns.add<::mlir::gpu::index_lowering::OpLowering<
      GridDimOp, ::mlir::HPCC::GridDimXOp, ::mlir::HPCC::GridDimYOp,
      ::mlir::HPCC::GridDimZOp>>(converter, benefit);
  patterns.add<ConvertBarrierOpToHPCC>(converter, benefit);
}

void populateHPCCLibDeviceConversionPatterns(
    const LLVMTypeConverter &converter, RewritePatternSet &patterns,
    PatternBenefit benefit) {
  patterns.add<MathToHcMathFuncCall<math::SqrtOp>>(converter, benefit,
                                                   "hc_math_func_sqrtf",
                                                   "hc_math_func_sqrt");
  patterns.add<MathToHcMathFuncCall<math::SinOp>>(converter, benefit,
                                                  "hc_math_func_sinf",
                                                  "hc_math_func_sin");
  patterns.add<MathToHcMathFuncCall<math::CosOp>>(converter, benefit,
                                                  "hc_math_func_cosf",
                                                  "hc_math_func_cos");
  patterns.add<MathToHcMathFuncCall<math::ExpOp>>(converter, benefit,
                                                  "hc_math_func_expf",
                                                  "hc_math_func_exp");
  patterns.add<MathToHcMathFuncCall<math::LogOp>>(converter, benefit,
                                                  "hc_math_func_logf",
                                                  "hc_math_func_log");
  patterns.add<MathToHcMathFuncCall<math::Log2Op>>(converter, benefit,
                                                   "hc_math_func_log2f",
                                                   "hc_math_func_log2");
  patterns.add<MathToHcMathFuncCall<math::Log10Op>>(converter, benefit,
                                                    "hc_math_func_log10f",
                                                    "hc_math_func_log10");
  patterns.add<MathToHcMathFuncCall<math::FloorOp>>(converter, benefit,
                                                    "hc_math_func_floorf",
                                                    "hc_math_func_floor");
  patterns.add<MathToHcMathFuncCall<math::CeilOp>>(converter, benefit,
                                                   "hc_math_func_ceilf",
                                                   "hc_math_func_ceil");
  patterns.add<MathToHcMathFuncCall<math::RoundOp>>(converter, benefit,
                                                    "hc_math_func_roundf",
                                                    "hc_math_func_round");
  patterns.add<MathToHcMathFuncCall<math::TanhOp>>(converter, benefit,
                                                   "hc_math_func_tanhf",
                                                   "hc_math_func_tanh");
  patterns.add<MathToHcMathFuncCall<math::ErfOp>>(converter, benefit,
                                                  "hc_math_func_erff",
                                                  "hc_math_func_erf");
}

} // namespace mlir

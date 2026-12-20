add_mlir_conversion_library(MLIRGPUToHPCCTransforms
  GPUToHPCC.cpp

  DEPENDS
  MLIRConversionPassIncGen

  LINK_LIBS PUBLIC
  MLIRArithToLLVM
  MLIRControlFlowToLLVM
  MLIRFuncToLLVM
  MLIRGPUDialect
  MLIRGPUToGPURuntimeTransforms
  MLIRHPCCDialect
  MLIRLLVMCommonConversion
  MLIRLLVMDialect
  MLIRMathDialect
  MLIRMemRefToLLVM
  MLIRPass
  MLIRTransformUtils
  )

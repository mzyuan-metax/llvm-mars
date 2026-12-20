/*===- TableGen'erated file -------------------------------------*- C++ -*-===*\
|*                                                                            *|
|* Dialect Definitions                                                        *|
|*                                                                            *|
|* Automatically generated file, do not edit!                                 *|
|* From: HPCCOps.td                                                           *|
|*                                                                            *|
\*===----------------------------------------------------------------------===*/

MLIR_DEFINE_EXPLICIT_TYPE_ID(::mlir::HPCC::HPCCDialect)
namespace mlir::HPCC {


HPCCDialect::HPCCDialect(::mlir::MLIRContext *context)
    : ::mlir::Dialect(getDialectNamespace(), context, ::mlir::TypeID::get<HPCCDialect>())
    
     {
  getContext()->loadDialect<LLVM::LLVMDialect>();
  initialize();
}

HPCCDialect::~HPCCDialect() = default;


} // namespace mlir::HPCC

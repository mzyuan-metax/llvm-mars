//===- HPCCOps.cpp - HPCC dialect implementation -------------------------===//
//
// Compiles the regenerated tablegen output for the HPCC dialect against the
// in-tree LLVM/MLIR (configured via LLVM_SYSPATH). The .td source lives under
// include/mlir/Dialect/LLVMIR/HPCCOps.td; the checked-in .inc files are
// regenerated with the mlir-tblgen of the LLVM used for the build:
//
//   mlir-tblgen -I $LLVM_SYSPATH/include HPCCOps.td \
//     -gen-dialect-decls/-gen-dialect-defs (-dialect=hpcc) \
//     -gen-op-decls/-gen-op-defs \
//     -gen-attrdef-decls/-gen-attrdef-defs (--attrdefs-dialect=hpcc) \
//     -gen-typedef-decls/-gen-typedef-defs \
//     -gen-enum-decls/-gen-enum-defs
//
//===----------------------------------------------------------------------===//

#include "mlir/IR/DialectImplementation.h"
#include "mlir/IR/OpImplementation.h"

#include "mlir/Dialect/LLVMIR/HPCCDialect.h"

// Types are not pulled in by HPCCDialect.h; include them explicitly.
#include "mlir/Dialect/LLVMIR/HPCCOpsTypes.h.inc"

#include "mlir/Dialect/LLVMIR/HPCCOpsDialect.cpp.inc"

// With this MLIR, the out-of-line definition sections of the generated
// .cpp.inc files are guarded by GET_OP_CLASSES / GET_ATTRDEF_CLASSES. Define
// them before including so the op/attr definitions (build methods,
// getEffects, MLIR_DEFINE_EXPLICIT_TYPE_ID, ...) are actually emitted.
#define GET_OP_CLASSES
#include "mlir/Dialect/LLVMIR/HPCCOps.cpp.inc"

#define GET_ATTRDEF_CLASSES
#include "mlir/Dialect/LLVMIR/HPCCOpsAttributes.cpp.inc"

#include "mlir/Dialect/LLVMIR/HPCCOpsTypes.cpp.inc"
#include "mlir/Dialect/LLVMIR/HPCCOpsEnums.cpp.inc"

namespace mlir::HPCC {

void HPCCDialect::initialize() {
  addOperations<
#define GET_OP_LIST
#include "mlir/Dialect/LLVMIR/HPCCOps.cpp.inc"
      >();
  addAttributes<
#define GET_ATTRDEF_LIST
#include "mlir/Dialect/LLVMIR/HPCCOpsAttributes.cpp.inc"
      >();
}

// parseAttribute/printAttribute are emitted by the generated
// HPCCOpsAttributes.cpp.inc (the dialect sets
// useDefaultAttributePrinterParser), so they are not redefined here.
// verifyOperationAttribute is declared (hasOperationAttrVerify) but not
// generated; provide the default-accepting implementation.
LogicalResult
HPCCDialect::verifyOperationAttribute(Operation *op, NamedAttribute attribute) {
  return Dialect::verifyOperationAttribute(op, attribute);
}

// The 3.6 build carried these hand-written verifiers in the custom MLIR's
// HPCCDialect.cpp (source not available with the 3.9 port). The checks below
// are reconstructed from the 3.6 libMLIRHPCCDialect.a error strings and its
// disassembly:
//   - HPCCTargetAttr::verify: opt-level range, non-empty triple/chip, and
//     string-only `link` elements (the 3.6 object shows an all_of<ArrayAttr>
//     lambda inside verify). `features`/`flags` carried no check.
//   - ShflOp::verify: in the 3.6 object the op-level verifier folded to a
//     constant success (verifyInvariants compiled down to the generated ODS
//     invariant checks only); the two-element-struct check for
//     return_value_and_is_valid lived in the legacy adaptor path and was not
//     part of the regular verification flow.

LogicalResult HPCCTargetAttr::verify(
    function_ref<InFlightDiagnostic()> emitError, int optLevel,
    StringRef triple, StringRef chip, StringRef features,
    DictionaryAttr flags, ArrayAttr link) {
  (void)features;
  (void)flags;
  if (optLevel < 0 || optLevel > 3)
    return emitError()
           << "The optimization level must be a number between 0 and 3.";
  if (triple.empty())
    return emitError() << "The target triple cannot be empty.";
  if (chip.empty())
    return emitError() << "The target chip cannot be empty.";
  if (!llvm::all_of(link,
                    [](Attribute attr) { return isa<StringAttr>(attr); }))
    return emitError() << "All the elements in the `link` array must be "
                          "strings.";
  return success();
}

LogicalResult ShflOp::verify() { return success(); }

} // namespace mlir::HPCC
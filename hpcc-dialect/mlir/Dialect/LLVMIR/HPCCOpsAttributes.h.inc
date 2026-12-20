/*===- TableGen'erated file -------------------------------------*- C++ -*-===*\
|*                                                                            *|
|* AttrDef Declarations                                                       *|
|*                                                                            *|
|* Automatically generated file, do not edit!                                 *|
|*                                                                            *|
\*===----------------------------------------------------------------------===*/

#ifdef GET_ATTRDEF_CLASSES
#undef GET_ATTRDEF_CLASSES


namespace mlir {
class AsmParser;
class AsmPrinter;
} // namespace mlir
namespace mlir::HPCC {

/// GPU target attribute for controlling compilation of NVIDIA targets. All
/// parameters decay into default values if not present.
/// 
/// Examples:
/// 
/// 1. Target with default values.
/// ```
///   gpu.module @mymodule [#hpcc.target] attributes {...} {
///     ...
///   }
/// ```
/// 
/// 2. Target with `sm_90` chip and fast math.
/// ```
///   gpu.module @mymodule [#hpcc.target<chip = "sm_90", flags = {fast}>] {
///     ...
///   }
/// ```
class HPCCTargetAttr;
/// HPCC shuffle kind
class ShflKindAttr;
namespace detail {

struct HPCCTargetAttrStorage;

} // namespace detail
class HPCCTargetAttr : public ::mlir::Attribute::AttrBase<HPCCTargetAttr, ::mlir::Attribute, detail::HPCCTargetAttrStorage> {
public:
  using Base::Base;
  bool hasFlag(StringRef flag) const;
  bool hasFastMath() const;
  bool hasFtz() const;
  static constexpr ::llvm::StringLiteral name = "hpcc.target";
  static constexpr ::llvm::StringLiteral dialectName = "hpcc";
  using Base::getChecked;
  static HPCCTargetAttr get(::mlir::MLIRContext *context, int optLevel = 2, StringRef triple = "htcore1000-mars-hpcc", StringRef chip = "x201", StringRef features = "x201", DictionaryAttr targetFlags = nullptr, ArrayAttr linkFiles = nullptr);
  static HPCCTargetAttr getChecked(::llvm::function_ref<::mlir::InFlightDiagnostic()> emitError, ::mlir::MLIRContext *context, int optLevel = 2, StringRef triple = "htcore1000-mars-hpcc", StringRef chip = "x201", StringRef features = "x201", DictionaryAttr targetFlags = nullptr, ArrayAttr linkFiles = nullptr);
  static ::llvm::LogicalResult verify(::llvm::function_ref<::mlir::InFlightDiagnostic()> emitError, int O, ::llvm::StringRef triple, ::llvm::StringRef chip, ::llvm::StringRef features, DictionaryAttr flags, ArrayAttr link);
  static ::llvm::LogicalResult verifyInvariants(::llvm::function_ref<::mlir::InFlightDiagnostic()> emitError, int O, ::llvm::StringRef triple, ::llvm::StringRef chip, ::llvm::StringRef features, DictionaryAttr flags, ArrayAttr link);
  static constexpr ::llvm::StringLiteral getMnemonic() {
    return {"target"};
  }

  static ::mlir::Attribute parse(::mlir::AsmParser &odsParser, ::mlir::Type odsType);
  void print(::mlir::AsmPrinter &odsPrinter) const;
  int getO() const;
  ::llvm::StringRef getTriple() const;
  ::llvm::StringRef getChip() const;
  ::llvm::StringRef getFeatures() const;
  DictionaryAttr getFlags() const;
  ArrayAttr getLink() const;
};
namespace detail {

struct ShflKindAttrStorage;

} // namespace detail
class ShflKindAttr : public ::mlir::Attribute::AttrBase<ShflKindAttr, ::mlir::Attribute, detail::ShflKindAttrStorage> {
public:
  using Base::Base;
  static constexpr ::llvm::StringLiteral name = "hpcc.shfl_kind";
  static constexpr ::llvm::StringLiteral dialectName = "hpcc";
  static ShflKindAttr get(::mlir::MLIRContext *context, ::mlir::HPCC::ShflKind value);
  static constexpr ::llvm::StringLiteral getMnemonic() {
    return {"shfl_kind"};
  }

  static ::mlir::Attribute parse(::mlir::AsmParser &odsParser, ::mlir::Type odsType);
  void print(::mlir::AsmPrinter &odsPrinter) const;
  ::mlir::HPCC::ShflKind getValue() const;
};

} // namespace mlir::HPCC
MLIR_DECLARE_EXPLICIT_TYPE_ID(::mlir::HPCC::HPCCTargetAttr)
MLIR_DECLARE_EXPLICIT_TYPE_ID(::mlir::HPCC::ShflKindAttr)

#endif // GET_ATTRDEF_CLASSES


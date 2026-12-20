//===-- HPCCOps.td - HPCC IR dialect op definition file ----*- tablegen -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
//
// This is the HPCC IR operation definition file.
//
//===----------------------------------------------------------------------===//

#ifndef HPCCIR_OPS
#define HPCCIR_OPS

include "mlir/IR/EnumAttr.td"
include "mlir/Dialect/GPU/IR/CompilationAttrInterfaces.td"
include "mlir/Dialect/LLVMIR/LLVMOpBase.td"
include "mlir/Interfaces/SideEffectInterfaces.td"

def LLVM_PointerGlobal : LLVM_PointerInAddressSpace<1>;
def LLVM_PointerShared : LLVM_PointerInAddressSpace<3>;

//===----------------------------------------------------------------------===//
// HPCC dialect definitions
//===----------------------------------------------------------------------===//

def HPCC_Dialect : Dialect {
  let name = "hpcc";
  let cppNamespace = "::mlir::HPCC";
  let dependentDialects = ["LLVM::LLVMDialect"];
  let hasOperationAttrVerify = 1;

  let extraClassDeclaration = [{
    /// Get the name of the attribute used to annotate external kernel
    /// functions.
    static StringRef getKernelFuncAttrName() { return "marsgpu_kernel"; }
    /// Get the name of the attribute used to annotate max threads required
    /// per CTA for kernel functions.
    static StringRef getMaxntidAttrName() { return "hpcc.maxntid"; }
    /// Get the name of the metadata names for each dimension
    static StringRef getMaxntidXName() { return "maxntidx"; }
    static StringRef getMaxntidYName() { return "maxntidy"; }
    static StringRef getMaxntidZName() { return "maxntidz"; }

    /// Get the name of the attribute used to annotate exact threads required
    /// per CTA for kernel functions.
    static StringRef getReqntidAttrName() { return "hpcc.reqntid"; }
    /// Get the name of the metadata names for each dimension
    static StringRef getReqntidXName() { return "reqntidx"; }
    static StringRef getReqntidYName() { return "reqntidy"; }
    static StringRef getReqntidZName() { return "reqntidz"; }

    /// Get the name of the attribute used to annotate min CTA required
    /// per SM for kernel functions.
    static StringRef getMinctasmAttrName() { return "hpcc.minctasm"; }

    /// Get the name of the attribute used to annotate max number of
    /// registers that can be allocated per thread.
    static StringRef getMaxnregAttrName() { return "hpcc.maxnreg"; }
  }];

  let useDefaultAttributePrinterParser = 1;
}

//===----------------------------------------------------------------------===//
// HPCC op definitions
//===----------------------------------------------------------------------===//

class HPCC_Op<string mnemonic, list<Trait> traits = []> :
  LLVM_OpBase<HPCC_Dialect, mnemonic, traits> {
}

//===----------------------------------------------------------------------===//
// HPCC attribute definitions
//===----------------------------------------------------------------------===//

class HPCC_Attr<string attrName, string attrMnemonic, list<Trait> traits = []>
    : AttrDef<HPCC_Dialect, attrName, traits> {
  let mnemonic = attrMnemonic;
}

//===----------------------------------------------------------------------===//
// HPCC intrinsic operations
//===----------------------------------------------------------------------===//

class HPCC_IntrOp<string mnem, list<Trait> traits,
                  int numResults>
  : LLVM_IntrOpBase<HPCC_Dialect, mnem, "hpcc_" # !subst(".", "_", mnem),
                    /*list<int> overloadedResults=*/[],
                    /*list<int> overloadedOperands=*/[],
                    traits, numResults>;


//===----------------------------------------------------------------------===//
// HPCC special register op definitions
//===----------------------------------------------------------------------===//

class HPCC_SpecialRegisterOp<string mnemonic,
    list<Trait> traits = []> :
  HPCC_Op<mnemonic, !listconcat(traits, [Pure])>,
  Results<(outs LLVM_Type:$res)>, Arguments<(ins)> {
  string llvmBuilder = "$res = createIntrinsicCall(builder,"
    # "llvm::Intrinsic::htc_" # !subst(".","_", mnemonic) # ");";
  let assemblyFormat = "attr-dict `:` type($res)";
}

class HPCC_DeviceFunctionOp<string mnemonic, string device_function,
                             int parameter, list<Trait> traits = []> :
  HPCC_Op<mnemonic, !listconcat(traits, [Pure])>,
  Results<(outs LLVM_Type:$res)>, Arguments<(ins)> {
  string llvmBuilder = "$res = createDeviceFunctionCall(builder, \""
  # device_function # "\", " # parameter # ");";
  let assemblyFormat = "attr-dict `:` type($res)";
}

class HPCC_DeviceFunctionWithoutParamOp<string mnemonic, string device_function,
    list<Trait> traits = []> :
  HPCC_Op<mnemonic, !listconcat(traits, [Pure])>,
  Results<(outs LLVM_Type:$res)>, Arguments<(ins)> {
  string llvmBuilder = "$res = createDeviceFunctionWithoutParamCall(builder, \""
  # device_function # "\");";
  let assemblyFormat = "attr-dict `:` type($res)";
}

//===----------------------------------------------------------------------===//
// Lane index

def HPCC_LaneIdOp : HPCC_DeviceFunctionWithoutParamOp<"lane.id", "__hckl_lane_u32">;

//===----------------------------------------------------------------------===//
// Thread index and Block index

def HPCC_ThreadIdXOp : HPCC_SpecialRegisterOp<"thread.id.x">;
def HPCC_ThreadIdYOp : HPCC_SpecialRegisterOp<"thread.id.y">;
def HPCC_ThreadIdZOp : HPCC_SpecialRegisterOp<"thread.id.z">;

def HPCC_BlockIdXOp : HPCC_SpecialRegisterOp<"block.id.x">;
def HPCC_BlockIdYOp : HPCC_SpecialRegisterOp<"block.id.y">;
def HPCC_BlockIdZOp : HPCC_SpecialRegisterOp<"block.id.z">;

//===----------------------------------------------------------------------===//
// Thread range and Block range

def HPCC_BlockDimXOp : HPCC_DeviceFunctionOp<"block.dim.x",
                                               "__hckl_get_local_size", 0>;

def HPCC_BlockDimYOp : HPCC_DeviceFunctionOp<"block.dim.y",
                                               "__hckl_get_local_size", 1>;

def HPCC_BlockDimZOp : HPCC_DeviceFunctionOp<"block.dim.z",
                                               "__hckl_get_local_size", 2>;

def HPCC_GridDimXOp : HPCC_DeviceFunctionOp<"grid.dim.x",
                                               "__hckl_get_num_groups", 0>;

def HPCC_GridDimYOp : HPCC_DeviceFunctionOp<"grid.dim.y",
                                               "__hckl_get_num_groups", 1>;

def HPCC_GridDimZOp : HPCC_DeviceFunctionOp<"grid.dim.z",
                                               "__hckl_get_num_groups", 2>;

//===----------------------------------------------------------------------===//
// Synchronization primitives

def HPCC_BarrierOp : HPCC_Op<"barrier"> {
  string llvmBuilder = [{
    llvm::LLVMContext &llvmContext = builder.getContext();
    builder.CreateFence(llvm::AtomicOrdering::Release,
                        llvmContext.getOrInsertSyncScopeID("block"));
    createIntrinsicCall(builder, llvm::Intrinsic::htc_barrier);
    builder.CreateFence(llvm::AtomicOrdering::Acquire,
                        llvmContext.getOrInsertSyncScopeID("block"));
  }];
  let assemblyFormat = "attr-dict";
}

//===----------------------------------------------------------------------===//
// HPCC target attribute.
//===----------------------------------------------------------------------===//

def HPCC_TargettAttr : HPCC_Attr<"HPCCTarget", "target"> {
  let description = [{
    GPU target attribute for controlling compilation of NVIDIA targets. All
    parameters decay into default values if not present.

    Examples:

    1. Target with default values.
    ```
      gpu.module @mymodule [#hpcc.target] attributes {...} {
        ...
      }
    ```

    2. Target with `sm_90` chip and fast math.
    ```
      gpu.module @mymodule [#hpcc.target<chip = "sm_90", flags = {fast}>] {
        ...
      }
    ```
  }];
  let parameters = (ins
    DefaultValuedParameter<"int", "2", "Optimization level to apply.">:$O,
    StringRefParameter<"Target triple.", "\"htcore1000-mars-hpcc\"">:$triple,
    StringRefParameter<"Target chip.", "\"x201\"">:$chip,
    StringRefParameter<"Target chip features.", "\"+x201\"">:$features,
    OptionalParameter<"DictionaryAttr", "Target specific flags.">:$flags,
    OptionalParameter<"ArrayAttr", "Files to link to the LLVM module.">:$link
  );
  let assemblyFormat = [{
    (`<` struct($O, $triple, $chip, $features, $flags, $link)^ `>`)?
  }];
  let builders = [
    AttrBuilder<(ins CArg<"int", "2">:$optLevel,
                     CArg<"StringRef", "\"htcore1000-mars-hpcc\"">:$triple,
                     CArg<"StringRef", "\"x201\"">:$chip,
                     CArg<"StringRef", "\"x201\"">:$features,
                     CArg<"DictionaryAttr", "nullptr">:$targetFlags,
                     CArg<"ArrayAttr", "nullptr">:$linkFiles), [{
      return Base::get($_ctxt, optLevel, triple, chip, features, targetFlags, linkFiles);
    }]>
  ];
  let skipDefaultBuilders = 1;
  let genVerifyDecl = 1;
  let extraClassDeclaration = [{
    bool hasFlag(StringRef flag) const;
    bool hasFastMath() const;
    bool hasFtz() const;
  }];
  let extraClassDefinition = [{
    bool $cppClass::hasFlag(StringRef flag) const {
      if (DictionaryAttr flags = getFlags())
        return flags.get(flag) != nullptr;
      return false;
    }
    bool $cppClass::hasFastMath() const {
      return hasFlag("fast");
    }
    bool $cppClass::hasFtz() const {
      return hasFlag("ftz");
    }
  }];
}

def ShflKindBfly : I32EnumAttrCase<"bfly", 0>;
def ShflKindUp   : I32EnumAttrCase<"up", 1>;
def ShflKindDown : I32EnumAttrCase<"down", 2>;
def ShflKindIdx  : I32EnumAttrCase<"idx", 3>;

/// Enum attribute of the different shuffle kinds.
def ShflKind : I32EnumAttr<"ShflKind", "HPCC shuffle kind",
  [ShflKindBfly, ShflKindUp, ShflKindDown, ShflKindIdx]> {
  let genSpecializedAttr = 0;
  let cppNamespace = "::mlir::HPCC";
}
def ShflKindAttr : EnumAttr<HPCC_Dialect, ShflKind, "shfl_kind">;

def HPCC_ShflOp :
  HPCC_Op<"shfl.sync">,
  Results<(outs LLVM_Type:$res)>,
  Arguments<(ins I32:$dst,
                 LLVM_Type:$val,
                 I32:$offset,
                 I32:$mask_and_clamp,
                 ShflKindAttr:$kind,
                 OptionalAttr<UnitAttr>:$return_value_and_is_valid)> {
  string llvmBuilder = [{
      auto intId = getShflIntrinsicId(
          $_resultType, $kind, static_cast<bool>($return_value_and_is_valid));
      $res = createIntrinsicCall(builder,
          intId, {$dst, $val, $offset, $mask_and_clamp});
  }];
  let assemblyFormat = [{
    $kind $dst `,` $val `,` $offset `,` $mask_and_clamp  attr-dict
     `:` type($val) `->` type($res)
   }];
   let hasVerifier = 1;
}

#endif

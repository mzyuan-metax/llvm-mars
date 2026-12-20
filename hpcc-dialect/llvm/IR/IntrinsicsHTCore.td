//==- IntrinsicsHTCore.td - HTCore intrinsics                 -*- tablegen -*-==//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
//
// This file defines all of the HTCore-specific intrinsics.
//
//===----------------------------------------------------------------------===//

let TargetPrefix = "htcore" in {  // All intrinsics start with "llvm.htcore.".
  // Miscellaneous instructions.
  def int_htcore_bitrev : Intrinsic<[llvm_i32_ty],[llvm_i32_ty],[IntrNoMem]>,
                         ClangBuiltin<"__builtin_bitrev">;
  def int_htcore_crc8 : Intrinsic<[llvm_i32_ty, llvm_i32_ty],
                                 [llvm_i32_ty,llvm_i32_ty,llvm_i32_ty],
                                 [IntrNoMem]>;
  def int_htcore_crc32 : Intrinsic<[llvm_i32_ty],
                                  [llvm_i32_ty,llvm_i32_ty,llvm_i32_ty],
                                  [IntrNoMem]>;
  def int_htcore_sext : Intrinsic<[llvm_i32_ty], [llvm_i32_ty, llvm_i32_ty],
                                 [IntrNoMem]>;
  def int_htcore_zext : Intrinsic<[llvm_i32_ty], [llvm_i32_ty, llvm_i32_ty],
                                 [IntrNoMem]>;
  def int_htcore_getid : Intrinsic<[llvm_i32_ty],[],[IntrNoMem]>,
                        ClangBuiltin<"__builtin_getid">;
  def int_htcore_getps : Intrinsic<[llvm_i32_ty],[llvm_i32_ty]>,
                        ClangBuiltin<"__builtin_getps">;
  def int_htcore_setps : Intrinsic<[],[llvm_i32_ty, llvm_i32_ty]>,
                        ClangBuiltin<"__builtin_setps">;
  def int_htcore_geted : Intrinsic<[llvm_i32_ty],[]>;
  def int_htcore_getet : Intrinsic<[llvm_i32_ty],[]>;
  def int_htcore_setsr : Intrinsic<[],[llvm_i32_ty]>;
  def int_htcore_clrsr : Intrinsic<[],[llvm_i32_ty]>;

  // Resource instructions.
  def int_htcore_getr : Intrinsic<[llvm_anyptr_ty],[llvm_i32_ty]>;
  def int_htcore_freer : Intrinsic<[],[llvm_anyptr_ty],
                                   [NoCapture<ArgIndex<0>>]>;
  def int_htcore_in : Intrinsic<[llvm_i32_ty],[llvm_anyptr_ty],[NoCapture<ArgIndex<0>>]>;
  def int_htcore_int : Intrinsic<[llvm_i32_ty],[llvm_anyptr_ty],
                                [NoCapture<ArgIndex<0>>]>;
  def int_htcore_inct : Intrinsic<[llvm_i32_ty],[llvm_anyptr_ty],
                                 [NoCapture<ArgIndex<0>>]>;
  def int_htcore_out : Intrinsic<[],[llvm_anyptr_ty, llvm_i32_ty],
                                [NoCapture<ArgIndex<0>>]>;
  def int_htcore_outt : Intrinsic<[],[llvm_anyptr_ty, llvm_i32_ty],
                                 [NoCapture<ArgIndex<0>>]>;
  def int_htcore_outct : Intrinsic<[],[llvm_anyptr_ty, llvm_i32_ty],
                                  [NoCapture<ArgIndex<0>>]>;
  def int_htcore_chkct : Intrinsic<[],[llvm_anyptr_ty, llvm_i32_ty],
                                  [NoCapture<ArgIndex<0>>]>;
  def int_htcore_testct : Intrinsic<[llvm_i32_ty],[llvm_anyptr_ty],
                                   [NoCapture<ArgIndex<0>>]>;
  def int_htcore_testwct : Intrinsic<[llvm_i32_ty],[llvm_anyptr_ty],
                                    [NoCapture<ArgIndex<0>>]>;
  def int_htcore_setd : Intrinsic<[],[llvm_anyptr_ty, llvm_i32_ty],
                                  [NoCapture<ArgIndex<0>>]>;
  def int_htcore_setc : Intrinsic<[],[llvm_anyptr_ty, llvm_i32_ty],
                                  [NoCapture<ArgIndex<0>>]>;
  def int_htcore_inshr : Intrinsic<[llvm_i32_ty],[llvm_anyptr_ty, llvm_i32_ty],
                                  [NoCapture<ArgIndex<0>>]>;
  def int_htcore_outshr : Intrinsic<[llvm_i32_ty],[llvm_anyptr_ty, llvm_i32_ty],
                                  [NoCapture<ArgIndex<0>>]>;
  def int_htcore_setpt : Intrinsic<[],[llvm_anyptr_ty, llvm_i32_ty],
                                  [NoCapture<ArgIndex<0>>]>;
  def int_htcore_clrpt : Intrinsic<[],[llvm_anyptr_ty],
                                  [NoCapture<ArgIndex<0>>]>;
  def int_htcore_getts : Intrinsic<[llvm_i32_ty],[llvm_anyptr_ty],
                                  [NoCapture<ArgIndex<0>>]>;
  def int_htcore_syncr : Intrinsic<[],[llvm_anyptr_ty],
                                  [NoCapture<ArgIndex<0>>]>;
  def int_htcore_settw : Intrinsic<[],[llvm_anyptr_ty, llvm_i32_ty],
                                  [NoCapture<ArgIndex<0>>]>;
  def int_htcore_setv : Intrinsic<[],[llvm_anyptr_ty, llvm_ptr_ty],
                                 [NoCapture<ArgIndex<0>>]>;
  def int_htcore_setev : Intrinsic<[],[llvm_anyptr_ty, llvm_ptr_ty],
                                  [NoCapture<ArgIndex<0>>]>;
  def int_htcore_eeu : Intrinsic<[],[llvm_anyptr_ty], [NoCapture<ArgIndex<0>>]>;
  def int_htcore_edu : Intrinsic<[],[llvm_anyptr_ty], [NoCapture<ArgIndex<0>>]>;
  def int_htcore_setclk : Intrinsic<[],[llvm_anyptr_ty, llvm_anyptr_ty],
                                   [NoCapture<ArgIndex<0>>, NoCapture<ArgIndex<1>>]>;
  def int_htcore_setrdy : Intrinsic<[],[llvm_anyptr_ty, llvm_anyptr_ty],
                                   [NoCapture<ArgIndex<0>>, NoCapture<ArgIndex<1>>]>;
  def int_htcore_setpsc : Intrinsic<[],[llvm_anyptr_ty, llvm_i32_ty],
                                   [NoCapture<ArgIndex<0>>]>;
  def int_htcore_peek : Intrinsic<[llvm_i32_ty],[llvm_anyptr_ty],
                                 [NoCapture<ArgIndex<0>>]>;
  def int_htcore_endin : Intrinsic<[llvm_i32_ty],[llvm_anyptr_ty],
                                 [NoCapture<ArgIndex<0>>]>;

  // Intrinsics for events.
  def int_htcore_waitevent : Intrinsic<[llvm_ptr_ty],[], [IntrReadMem]>;

  // If any of the resources owned by the thread are ready this returns the
  // vector of one of the ready resources. If no resources owned by the thread
  // are ready then the operand passed to the intrinsic is returned.
  def int_htcore_checkevent : Intrinsic<[llvm_ptr_ty],[llvm_ptr_ty]>;

  def int_htcore_clre : Intrinsic<[],[],[]>;

  // Intrinsics for threads.
  def int_htcore_getst : Intrinsic <[llvm_anyptr_ty],[llvm_anyptr_ty],
                                   [NoCapture<ArgIndex<0>>]>;
  def int_htcore_msync : Intrinsic <[],[llvm_anyptr_ty], [NoCapture<ArgIndex<0>>]>;
  def int_htcore_ssync : Intrinsic <[],[]>;
  def int_htcore_mjoin : Intrinsic <[],[llvm_anyptr_ty], [NoCapture<ArgIndex<0>>]>;
  def int_htcore_initsp : Intrinsic <[],[llvm_anyptr_ty, llvm_ptr_ty],
                                    [NoCapture<ArgIndex<0>>]>;
  def int_htcore_initpc : Intrinsic <[],[llvm_anyptr_ty, llvm_ptr_ty],
                                    [NoCapture<ArgIndex<0>>]>;
  def int_htcore_initlr : Intrinsic <[],[llvm_anyptr_ty, llvm_ptr_ty],
                                    [NoCapture<ArgIndex<0>>]>;
  def int_htcore_initcp : Intrinsic <[],[llvm_anyptr_ty, llvm_ptr_ty],
                                    [NoCapture<ArgIndex<0>>]>;
  def int_htcore_initdp : Intrinsic <[],[llvm_anyptr_ty, llvm_ptr_ty],
                                    [NoCapture<ArgIndex<0>>]>;
}

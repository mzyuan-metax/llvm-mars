if (auto op = dyn_cast<::mlir::HPCC::BarrierOp>(opInst)) {

    llvm::LLVMContext &llvmContext = builder.getContext();
    builder.CreateFence(llvm::AtomicOrdering::Release,
                        llvmContext.getOrInsertSyncScopeID("block"));
    createIntrinsicCall(builder, llvm::Intrinsic::htc_barrier);
    builder.CreateFence(llvm::AtomicOrdering::Acquire,
                        llvmContext.getOrInsertSyncScopeID("block"));
  
  return success();
}
if (auto op = dyn_cast<::mlir::HPCC::BlockDimXOp>(opInst)) {
moduleTranslation.mapValue(op.getRes()) = createDeviceFunctionCall(builder, "__hckl_get_local_size", 0);
  return success();
}
if (auto op = dyn_cast<::mlir::HPCC::BlockDimYOp>(opInst)) {
moduleTranslation.mapValue(op.getRes()) = createDeviceFunctionCall(builder, "__hckl_get_local_size", 1);
  return success();
}
if (auto op = dyn_cast<::mlir::HPCC::BlockDimZOp>(opInst)) {
moduleTranslation.mapValue(op.getRes()) = createDeviceFunctionCall(builder, "__hckl_get_local_size", 2);
  return success();
}
if (auto op = dyn_cast<::mlir::HPCC::BlockIdXOp>(opInst)) {
moduleTranslation.mapValue(op.getRes()) = createIntrinsicCall(builder,llvm::Intrinsic::htc_block_id_x);
  return success();
}
if (auto op = dyn_cast<::mlir::HPCC::BlockIdYOp>(opInst)) {
moduleTranslation.mapValue(op.getRes()) = createIntrinsicCall(builder,llvm::Intrinsic::htc_block_id_y);
  return success();
}
if (auto op = dyn_cast<::mlir::HPCC::BlockIdZOp>(opInst)) {
moduleTranslation.mapValue(op.getRes()) = createIntrinsicCall(builder,llvm::Intrinsic::htc_block_id_z);
  return success();
}
if (auto op = dyn_cast<::mlir::HPCC::GridDimXOp>(opInst)) {
moduleTranslation.mapValue(op.getRes()) = createDeviceFunctionCall(builder, "__hckl_get_num_groups", 0);
  return success();
}
if (auto op = dyn_cast<::mlir::HPCC::GridDimYOp>(opInst)) {
moduleTranslation.mapValue(op.getRes()) = createDeviceFunctionCall(builder, "__hckl_get_num_groups", 1);
  return success();
}
if (auto op = dyn_cast<::mlir::HPCC::GridDimZOp>(opInst)) {
moduleTranslation.mapValue(op.getRes()) = createDeviceFunctionCall(builder, "__hckl_get_num_groups", 2);
  return success();
}
if (auto op = dyn_cast<::mlir::HPCC::LaneIdOp>(opInst)) {
moduleTranslation.mapValue(op.getRes()) = createDeviceFunctionWithoutParamCall(builder, "__hckl_lane_u32");
  return success();
}
if (auto op = dyn_cast<::mlir::HPCC::ShflOp>(opInst)) {

      auto intId = getShflIntrinsicId(
          moduleTranslation.convertType(op.getResult().getType()), op.getKind(), static_cast<bool>(op.getReturnValueAndIsValid()));
      moduleTranslation.mapValue(op.getRes()) = createIntrinsicCall(builder,
          intId, {moduleTranslation.lookupValue(op.getDst()), moduleTranslation.lookupValue(op.getVal()), moduleTranslation.lookupValue(op.getOffset()), moduleTranslation.lookupValue(op.getMaskAndClamp())});
  
  return success();
}
if (auto op = dyn_cast<::mlir::HPCC::ThreadIdXOp>(opInst)) {
moduleTranslation.mapValue(op.getRes()) = createIntrinsicCall(builder,llvm::Intrinsic::htc_thread_id_x);
  return success();
}
if (auto op = dyn_cast<::mlir::HPCC::ThreadIdYOp>(opInst)) {
moduleTranslation.mapValue(op.getRes()) = createIntrinsicCall(builder,llvm::Intrinsic::htc_thread_id_y);
  return success();
}
if (auto op = dyn_cast<::mlir::HPCC::ThreadIdZOp>(opInst)) {
moduleTranslation.mapValue(op.getRes()) = createIntrinsicCall(builder,llvm::Intrinsic::htc_thread_id_z);
  return success();
}

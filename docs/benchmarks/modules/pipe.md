# pipe · modules

<!-- current:start -->
[Current suite](../README.md#current-suite) · [Measurement method](../README.md#current-method)

## Current run

**15 file pairs · 34 kernel cases · 76 scenarios**. Open a file to see its results. CUDA marks cases taken from the GPU-enabled build.

<details>
<summary>batch.cpp · 2 kernels · 8 scenarios</summary>

[Benchmark](../../../modules/pipe/benches/batch.cpp) · [Tests](../../../modules/pipe/tests/batch.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `DispatchOfflineJobs/256` | cpu | 176.193 µs | 8.880 µs | 176.180 µs | 1,452,952.0 |
| `DispatchOfflineJobs/4096` | cpu | 2.777 ms | 53.421 µs | 2.806 ms | 1,474,875.9 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Batch.OfflineTailBorrowsInputsAndDeliversOwnedTensorsOnCallerThread` | 152.779 µs | 932.000 ns |
| `Batch.ReversedCompletionCannotReorderDeliveryOrReuseABlockedSlot` | 416.096 µs | 31.659 µs |
| `Batch.BlockedSinkKeepsItsSlotUntilTheCallbackReturns` | 361.302 µs | 8.326 µs |
| `Batch.LiveBurstReportsExactVictimsAndLimitingResource` | 268.777 µs | 2.364 µs |
| `Batch.MissingObservationAndProviderFailureDoNotLoseFollowingJobs` | 359.749 µs | 23.775 µs |
| `Batch.CancellationAccountsForEveryUnstartedJob` | 248.469 µs | 13.776 µs |
| `Batch.SinkFailureJoinsWorkersAndLeavesPreparedPlanReusable` | 358.277 µs | 9.898 µs |
| `Batch.InvalidOrOverflowingLimitsFailBeforeExecution` | 95.580 µs | 2.665 µs |

</details>

<details>
<summary>graph.cpp · 2 kernels · 8 scenarios</summary>

[Benchmark](../../../modules/pipe/benches/graph.cpp) · [Tests](../../../modules/pipe/tests/graph.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `SelectStageChain/256` | cpu | 2.428 µs | 23.102 ns | 2.450 µs | 105,427,866.8 |
| `SelectStageChain/4096` | cpu | 31.899 µs | 1.105 µs | 32.155 µs | 128,403,736.5 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Graph.StableDiamondAndRequestedBranches` | 187.975 µs | 29.076 µs |
| `Graph.ExplicitBypassSelectsOnlyOneProducer` | 194.817 µs | 31.168 µs |
| `Graph.ClosedCycleExcludesBlockedDescendant` | 99.328 µs | 18.204 µs |
| `Graph.RejectAmbiguousMissingAndIncompatibleEndpoints` | 446.663 µs | 57.529 µs |
| `Graph.RejectDuplicateBindingsAndBadDeclarations` | 305.907 µs | 17.974 µs |
| `Graph.MultipleOutputsAndIndependentSources` | 53.370 µs | 9.668 µs |
| `Graph.IndependentBudgetsAndCancellation` | 163.859 µs | 721.000 ns |
| `Graph.IterativeChainWithZeroAndSparseIdentities` | 141.911 ms | 5.704 ms |

</details>

<details>
<summary>image.cpp · 2 kernels · 5 scenarios</summary>

[Benchmark](../../../modules/pipe/benches/image.cpp) · [Tests](../../../modules/pipe/tests/image.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `CropImageWindow/1024` | cpu | 20.702 µs | 620.320 ns | 20.920 µs | 12,662,705,517.4 |
| `CropImageWindow/4096` | cpu | 1.420 ms | 64.854 µs | 1.420 ms | 2,953,963,890.9 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Pixels.CropTouchesOnlyTheRequestedTile` | 53.211 µs | 3.746 µs |
| `Pixels.LabelPlanesAndValidityPreserveIDs` | 53.171 µs | 4.147 µs |
| `Pixels.DeclaredResamplingsAndOrientation` | 66.936 µs | 5.881 µs |
| `Pixels.EffectiveThresholdAndNeighborhoods` | 102.504 µs | 12.633 µs |
| `Pixels.DonorOrderAndOcclusionAreExplicit` | 37.681 µs | 2.304 µs |

</details>

<details>
<summary>image_tensor.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../modules/pipe/benches/image_tensor.cpp) · [Tests](../../../modules/pipe/tests/image_tensor.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `PackChannelPlanes/512` | cpu | 2.465 ms | 106.914 µs | 2.487 ms | 106,342,136.2 |
| `PackChannelPlanes/2048` | cpu | 37.673 ms | 527.721 µs | 38.136 ms | 111,333,141.9 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Preprocess.ChannelRampAndNonSquarePacking` | 27.763 µs | 2.535 µs |
| `Preprocess.PerAxisQuantizationAndNumericCast` | 25.148 µs | 1.614 µs |

</details>

<details>
<summary>labels.cpp · 2 kernels · 5 scenarios</summary>

[Benchmark](../../../modules/pipe/benches/labels.cpp) · [Tests](../../../modules/pipe/tests/labels.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ClipObjectLabels/4096` | cpu | 1.040 ms | 68.521 µs | 1.056 ms | 3,938,140.1 |
| `ClipObjectLabels/65536` | cpu | 29.329 ms | 4.222 ms | 29.702 ms | 2,234,522.7 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Labels.TwelveObjectsReuseVisibilityAcrossPolicies` | 141.888 µs | 5.841 µs |
| `Labels.DegenerateInputHasNoVisibilityEvidence` | 36.699 µs | 30.000 ns |
| `Labels.PolygonHolesRotatedCornersAndDisconnectedLines` | 234.733 µs | 11.511 µs |
| `Labels.MirroredJointIDsUseSkeletonPairs` | 26.751 µs | 1.063 µs |
| `Labels.CropAndReflectPreserveMaskIdentity` | 164.230 µs | 1.473 µs |

</details>

<details>
<summary>labels_spatial.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../modules/pipe/benches/labels_spatial.cpp) · [Tests](../../../modules/pipe/tests/labels_spatial.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ReframeCuboids/4096` | cpu | 1.149 ms | 76.850 µs | 1.157 ms | 3,563,931.4 |
| `ReframeCuboids/65536` | cpu | 17.920 ms | 689.067 µs | 18.063 ms | 3,657,151.0 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Labels3D.ReframingPreservesOriginalCuboidAndUnknownVisibility` | 22.713 µs | 1.473 µs |
| `Labels3D.SparseFaceIDsNeverMatchAcrossSources` | 13.556 µs | 251.000 ns |

</details>

<details>
<summary>map.cpp · 2 kernels · 6 scenarios</summary>

[Benchmark](../../../modules/pipe/benches/map.cpp) · [Tests](../../../modules/pipe/tests/map.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `MapLetterboxCenters/4096` | cpu | 181.066 µs | 20.626 µs | 182.833 µs | 22,621,554.8 |
| `MapLetterboxCenters/65536` | cpu | 2.785 ms | 459.377 µs | 2.822 ms | 23,533,178.7 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Map.OddLetterboxHasNoSourceInPadding` | 21.782 µs | 199.000 ns |
| `Map.ReflectionAndCropKeepIntermediateSupport` | 29.525 µs | 561.000 ns |
| `Map.PositionDoesNotReconstructQuantizedPixels` | 10.210 µs | 221.000 ns |
| `Map.PhysicalFramesAndUnitsMustAgree` | 9.488 µs | 200.000 ns |
| `Map.SparseContributorsKeepSourceAndRevision` | 18.805 µs | 250.000 ns |
| `Map.DroppedTimeLinkCannotBeTraversed` | 6.452 µs | 40.000 ns |

</details>

<details>
<summary>plan.cpp · 2 kernels · 4 scenarios</summary>

[Benchmark](../../../modules/pipe/benches/plan.cpp) · [Tests](../../../modules/pipe/tests/plan.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `PlanImageStage/256` | cpu | 253.565 µs | 7.052 µs | 253.541 µs | 1,009,603.9 |
| `PlanImageStage/4096` | cpu | 3.921 ms | 105.666 µs | 3.947 ms | 1,044,518.3 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Plan.ForkKeepsSharedInputLiveUntilSecondBranch` | 394.154 µs | 78.438 µs |
| `Plan.UnusedBranchesNeedNoAdapterAndIdentityNeedsNoBlock` | 160.152 µs | 2.485 µs |
| `Plan.InvalidSignaturesAndLateShapeMismatch` | 314.323 µs | 2.705 µs |
| `Plan.PreviewHaloAndGlobalEvidence` | 9.307 µs | 300.000 ns |

</details>

<details>
<summary>replay.cpp · 2 kernels · 4 scenarios</summary>

[Benchmark](../../../modules/pipe/benches/replay.cpp) · [Tests](../../../modules/pipe/tests/replay.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `MatchRecordedCrops/4096` | cpu | 185.339 µs | 3.283 µs | 186.869 µs | 22,100,069.4 |
| `MatchRecordedCrops/65536` | cpu | 2.767 ms | 239.652 µs | 2.767 ms | 23,683,182.5 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Replay.ConcreteChoicesPermitPolicyOnlyChanges` | 37.080 µs | 110.000 ns |
| `Replay.ChangesToGeometryOrInputsRequireAFork` | 58.911 µs | 400.000 ns |
| `Replay.RejectMissingWronglyTypedAndMisScopedEvidence` | 66.997 µs | 371.000 ns |
| `Replay.SelectedOrderMustMatchGraph` | 50.716 µs | 871.000 ns |

</details>

<details>
<summary>run.cpp · 6 kernels · 10 scenarios</summary>

[Benchmark](../../../modules/pipe/benches/run.cpp) · [Tests](../../../modules/pipe/tests/run.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `RunFrames<false>/4096` | cpu | 1.498 µs | 62.424 ns | 1.497 µs | 2,735,194,367.8 |
| `RunFrames<false>/491520` | cpu | 75.461 µs | 5.125 µs | 76.436 µs | 6,513,582,690.4 |
| `RunFrames<false>/6220800` | cpu | 2.524 ms | 30.757 µs | 2.558 ms | 2,464,660,125.4 |
| `RunFrames<true>/4096` | cpu | 1.327 µs | 27.148 ns | 1.328 µs | 3,086,070,438.4 |
| `RunFrames<true>/491520` | cpu | 75.207 µs | 7.751 µs | 76.303 µs | 6,535,540,681.2 |
| `RunFrames<true>/6220800` | cpu | 2.540 ms | 110.938 µs | 2.572 ms | 2,448,840,447.3 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Run.ReuseOnlyPrivateBlocksAcrossSuccessAndFailure` | 212.441 µs | 2.264 µs |
| `Run.ReentrantUseIsRejectedWithoutPoisoningTheWorker` | 268.336 µs | 17.584 µs |
| `Run.SharedStageExecutesOnceAndSkippedBranchUsesExplicitBypass` | 180.411 µs | 20.569 µs |
| `Run.SamplingAndSkipPolicyAreNeverCalledDuringReplay` | 231.056 µs | 4.028 µs |
| `Run.BypassUsesPortIdentitiesAcrossDifferentDeclarationOrders` | 142.689 µs | 160.000 ns |
| `Run.DynamicOutputsExposeOnlyTheProducedPrefix` | 120.687 µs | 1.532 µs |
| `Run.InputMismatchFailsBeforeAnyKernel` | 123.663 µs | 1.562 µs |
| `Run.FailureOrCancellationCannotPublishPartialResults` | 332.006 µs | 2.746 µs |
| `Run.DisabledNodeReturnsOwnedIdentity` | 82.005 µs | 3.336 µs |
| `Run.PackedPointsSupportUnalignedSources` | 33.052 µs | 1.303 µs |

</details>

<details>
<summary>run_image.cpp · 2 kernels · 5 scenarios</summary>

[Benchmark](../../../modules/pipe/benches/run_image.cpp) · [Tests](../../../modules/pipe/tests/run_image.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ReplayCrop/256` | cpu | 739.765 µs | 48.420 µs | 749.788 µs | 346,055.9 |
| `ReplayCrop/4096` | cpu | 12.008 ms | 1.358 ms | 12.158 ms | 341,101.2 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `RunImage.RecordedCropReusesPixelsAndSourceMeasurements` | 704.540 µs | 30.678 µs |
| `RunImage.TypedAdaptersPackAndQuantizeChannelRamp` | 43.772 µs | 5.480 µs |
| `RunImage.PreviewHaloIncludesAnImpulseOutsideTheRequestedTile` | 41.919 µs | 2.094 µs |
| `RunImage.CapturesDistinguishDoubleNormalizationFromChannelReordering` | 185.691 µs | 23.715 µs |
| `RunImage.OpaqueMaskExplainsTheFirstChangeWithoutCapturingPixels` | 118.423 µs | 520.000 ns |

</details>

<details>
<summary>sample.cpp · 2 kernels · 6 scenarios</summary>

[Benchmark](../../../modules/pipe/benches/sample.cpp) · [Tests](../../../modules/pipe/tests/sample.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `DrawCrops/64` | cpu | 4.272 µs | 226.584 ns | 4.272 µs | 14,980,277.4 |
| `DrawCrops/4096` | cpu | 277.229 µs | 32.303 µs | 280.376 µs | 14,774,783.2 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Sample.VersionOneReferenceWordsAndMapping` | 180.070 µs | 5.651 µs |
| `Sample.ScopeIsIndependentOfBatchPartitionAndOrder` | 5.820 ms | 69.140 µs |
| `Sample.FiniteEndpointsAndCorrelatedDraws` | 69.922 µs | 8.717 µs |
| `Sample.RelativeWeightsAndImpossibleSelections` | 50.035 µs | 2.756 µs |
| `Sample.SparseAndDenseSubsetsMatchManualSwaps` | 1.179 ms | 58.259 µs |
| `Sample.ExhaustionNeverSilentlyChangesTheWindow` | 71.735 µs | 1.633 µs |

</details>

<details>
<summary>spatial.cpp · 2 kernels · 4 scenarios</summary>

[Benchmark](../../../modules/pipe/benches/spatial.cpp) · [Tests](../../../modules/pipe/tests/spatial.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ReframePointCloud/65536` | cpu | 1.240 ms | 65.446 µs | 1.256 ms | 52,857,510.7 |
| `ReframePointCloud/1048576` | cpu | 17.940 ms | 365.737 µs | 17.940 ms | 58,449,945.1 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Spatial.ReframeCompensatesCameraWhilePerturbationMovesSubject` | 15.239 µs | 80.000 ns |
| `Spatial.DensityReductionRetainsSparsePointIDs` | 23.754 µs | 19.000 ns |
| `Spatial.MeshCornersRetainFaceAndVertexSources` | 20.379 µs | 331.000 ns |
| `Spatial.VoxelWindowPreservesGlobalSourceAndUnknownState` | 21.070 µs | 571.000 ns |

</details>

<details>
<summary>spatial_sensor.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../modules/pipe/benches/spatial_sensor.cpp) · [Tests](../../../modules/pipe/tests/spatial_sensor.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `SynchronizeSensorFrames/4096` | cpu | 471.126 µs | 57.626 µs | 477.033 µs | 8,694,064.3 |
| `SynchronizeSensorFrames/65536` | cpu | 11.939 ms | 343.942 µs | 12.048 ms | 5,489,195.1 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Sensors.RepeatedTimestampsAndUnavailableSweepsRemainDistinct` | 31.129 µs | 341.000 ns |
| `Sensors.TwoCameraBaselineAndVersionGap` | 39.614 µs | 229.000 ns |
| `Sensors.MetricDepthHolesAndSourceIdentity` | 20.349 µs | 21.000 ns |

</details>

<details>
<summary>trace.cpp · 2 kernels · 4 scenarios</summary>

[Benchmark](../../../modules/pipe/benches/trace.cpp) · [Tests](../../../modules/pipe/tests/trace.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `TraceFirstMovement/4096` | cpu | 290.647 µs | 13.587 µs | 292.948 µs | 14,092,699.2 |
| `TraceFirstMovement/65536` | cpu | 4.838 ms | 116.122 µs | 4.838 ms | 13,546,854.1 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Trace.FillOnlyAdmittedPayloadsWithoutCopyingOrPublishingFailedWrites` | 40.797 µs | 220.000 ns |
| `Trace.IndependentBranchesHaveTwoEarliestChanges` | 35.547 µs | 310.000 ns |
| `Trace.PayloadLifetimeEvictionAndRedaction` | 24.185 µs | 20.000 ns |
| `Trace.MissingParentsAndSeparateBudgets` | 28.093 µs | 70.000 ns |

</details>

## Earlier measurements
<!-- current:end -->

[All reports](../README.md) · [Method](../README.md#method) · [Tutorial](../../tutor/pipelines.md) · [Component](../../../modules/pipe)

**15 file pairs · 34 Release cases · 76 Debug scenarios**

Graph planning, transforms, label mapping, replay and batch execution. Workspace reuse applies to compatible prepared plans.

### Workspace lifetime

The two-stage copy plan processes 6,220,800 bytes. The reused workspace
exists before timing. No model executes in this test.

```text
Reuse                ███████████████████          2.180 ms
Fresh                ████████████████████████     2.732 ms
```

## Measurements

[batch](#batch) · [graph](#graph) · [image](#image) · [image_tensor](#image_tensor) · [labels](#labels) · [labels_spatial](#labels_spatial) · [map](#map) · [plan](#plan) · [replay](#replay) · [run](#run) · [run_image](#run_image) · [sample](#sample) · [spatial](#spatial) · [spatial_sensor](#spatial_sensor) · [trace](#trace)

Median and MAD use the indicated clock. Wall is the median elapsed time.
Units/s counts the work units defined in each source. Open a scenario table
for full test times including fixtures and assertions.

### batch

[Benchmark](../../../modules/pipe/benches/batch.cpp) · [Correctness tests](../../../modules/pipe/tests/batch.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `DispatchOfflineJobs/256` | CPU | 127.58 µs | 10.54 µs | 127.67 µs | 2,006,523 |
| `DispatchOfflineJobs/4096` | CPU | 2.064 ms | 161.12 µs | 2.064 ms | 1,984,814 |

<details>
<summary>Debug scenarios (8)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Batch.OfflineTailBorrowsInputsAndDeliversOwnedTensorsOnCallerThread` | 121.24 µs | 80.0 ns |
| `Batch.ReversedCompletionCannotReorderDeliveryOrReuseABlockedSlot` | 287.74 µs | 1.39 µs |
| `Batch.BlockedSinkKeepsItsSlotUntilTheCallbackReturns` | 267.90 µs | 1.63 µs |
| `Batch.LiveBurstReportsExactVictimsAndLimitingResource` | 195.91 µs | 60.0 ns |
| `Batch.MissingObservationAndProviderFailureDoNotLoseFollowingJobs` | 271.61 µs | 26.83 µs |
| `Batch.CancellationAccountsForEveryUnstartedJob` | 175.49 µs | 5.44 µs |
| `Batch.SinkFailureJoinsWorkersAndLeavesPreparedPlanReusable` | 269.25 µs | 7.16 µs |
| `Batch.InvalidOrOverflowingLimitsFailBeforeExecution` | 72.79 µs | 21.0 ns |

</details>

### graph

[Benchmark](../../../modules/pipe/benches/graph.cpp) · [Correctness tests](../../../modules/pipe/tests/graph.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `SelectStageChain/256` | CPU | 1.88 µs | 108.8 ns | 1.88 µs | 136,022,355 |
| `SelectStageChain/4096` | CPU | 25.02 µs | 779.8 ns | 25.04 µs | 163,716,038 |

<details>
<summary>Debug scenarios (8)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Graph.StableDiamondAndRequestedBranches` | 164.67 µs | 4.79 µs |
| `Graph.ExplicitBypassSelectsOnlyOneProducer` | 170.97 µs | 2.21 µs |
| `Graph.ClosedCycleExcludesBlockedDescendant` | 86.45 µs | 330.0 ns |
| `Graph.RejectAmbiguousMissingAndIncompatibleEndpoints` | 320.94 µs | 28.27 µs |
| `Graph.RejectDuplicateBindingsAndBadDeclarations` | 198.68 µs | 3.34 µs |
| `Graph.MultipleOutputsAndIndependentSources` | 44.10 µs | 4.67 µs |
| `Graph.IndependentBudgetsAndCancellation` | 169.84 µs | 5.63 µs |
| `Graph.IterativeChainWithZeroAndSparseIdentities` | 118.222 ms | 4.656 ms |

</details>

### image

[Benchmark](../../../modules/pipe/benches/image.cpp) · [Correctness tests](../../../modules/pipe/tests/image.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `CropImageWindow/1024` | CPU | 17.57 µs | 621.2 ns | 17.57 µs | 14,920,072,903 |
| `CropImageWindow/4096` | CPU | 1.174 ms | 140.64 µs | 1.175 ms | 3,572,676,421 |

<details>
<summary>Debug scenarios (5)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Pixels.CropTouchesOnlyTheRequestedTile` | 28.22 µs | 380.0 ns |
| `Pixels.LabelPlanesAndValidityPreserveIDs` | 29.39 µs | 402.0 ns |
| `Pixels.DeclaredResamplingsAndOrientation` | 43.34 µs | 4.57 µs |
| `Pixels.EffectiveThresholdAndNeighborhoods` | 53.75 µs | 1.35 µs |
| `Pixels.DonorOrderAndOcclusionAreExplicit` | 24.14 µs | 60.0 ns |

</details>

### image_tensor

[Benchmark](../../../modules/pipe/benches/image_tensor.cpp) · [Correctness tests](../../../modules/pipe/tests/image_tensor.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `PackChannelPlanes/512` | CPU | 1.965 ms | 211.51 µs | 1.965 ms | 133,429,187 |
| `PackChannelPlanes/2048` | CPU | 32.522 ms | 1.108 ms | 32.523 ms | 128,968,480 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Preprocess.ChannelRampAndNonSquarePacking` | 18.92 µs | 50.0 ns |
| `Preprocess.PerAxisQuantizationAndNumericCast` | 18.00 µs | 50.0 ns |

</details>

### labels

[Benchmark](../../../modules/pipe/benches/labels.cpp) · [Correctness tests](../../../modules/pipe/tests/labels.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ClipObjectLabels/4096` | CPU | 684.13 µs | 46.53 µs | 684.75 µs | 5,987,123 |
| `ClipObjectLabels/65536` | CPU | 21.369 ms | 252.33 µs | 21.369 ms | 3,066,812 |

<details>
<summary>Debug scenarios (5)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Labels.TwelveObjectsReuseVisibilityAcrossPolicies` | 101.32 µs | 532.0 ns |
| `Labels.DegenerateInputHasNoVisibilityEvidence` | 27.06 µs | 11.0 ns |
| `Labels.PolygonHolesRotatedCornersAndDisconnectedLines` | 170.31 µs | 2.60 µs |
| `Labels.MirroredJointIDsUseSkeletonPairs` | 22.10 µs | 2.81 µs |
| `Labels.CropAndReflectPreserveMaskIdentity` | 114.88 µs | 3.46 µs |

</details>

### labels_spatial

[Benchmark](../../../modules/pipe/benches/labels_spatial.cpp) · [Correctness tests](../../../modules/pipe/tests/labels_spatial.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ReframeCuboids/4096` | CPU | 837.89 µs | 25.40 µs | 837.82 µs | 4,888,478 |
| `ReframeCuboids/65536` | CPU | 13.463 ms | 435.84 µs | 13.464 ms | 4,867,787 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Labels3D.ReframingPreservesOriginalCuboidAndUnknownVisibility` | 14.51 µs | 280.0 ns |
| `Labels3D.SparseFaceIDsNeverMatchAcrossSources` | 10.00 µs | 151.0 ns |

</details>

### map

[Benchmark](../../../modules/pipe/benches/map.cpp) · [Correctness tests](../../../modules/pipe/tests/map.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `MapLetterboxCenters/4096` | CPU | 131.27 µs | 2.45 µs | 131.26 µs | 31,202,062 |
| `MapLetterboxCenters/65536` | CPU | 2.283 ms | 125.16 µs | 2.282 ms | 28,712,041 |

<details>
<summary>Debug scenarios (6)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Map.OddLetterboxHasNoSourceInPadding` | 18.76 µs | 81.0 ns |
| `Map.ReflectionAndCropKeepIntermediateSupport` | 25.86 µs | 100.0 ns |
| `Map.PositionDoesNotReconstructQuantizedPixels` | 8.84 µs | 20.0 ns |
| `Map.PhysicalFramesAndUnitsMustAgree` | 7.95 µs | 80.0 ns |
| `Map.SparseContributorsKeepSourceAndRevision` | 15.82 µs | 271.0 ns |
| `Map.DroppedTimeLinkCannotBeTraversed` | 5.60 µs | 40.0 ns |

</details>

### plan

[Benchmark](../../../modules/pipe/benches/plan.cpp) · [Correctness tests](../../../modules/pipe/tests/plan.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `PlanImageStage/256` | CPU | 195.37 µs | 1.64 µs | 195.35 µs | 1,310,315 |
| `PlanImageStage/4096` | CPU | 3.177 ms | 70.13 µs | 3.176 ms | 1,289,414 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Plan.ForkKeepsSharedInputLiveUntilSecondBranch` | 277.99 µs | 752.0 ns |
| `Plan.UnusedBranchesNeedNoAdapterAndIdentityNeedsNoBlock` | 135.42 µs | 10.62 µs |
| `Plan.InvalidSignaturesAndLateShapeMismatch` | 275.34 µs | 3.46 µs |
| `Plan.PreviewHaloAndGlobalEvidence` | 7.72 µs | 50.0 ns |

</details>

### replay

[Benchmark](../../../modules/pipe/benches/replay.cpp) · [Correctness tests](../../../modules/pipe/tests/replay.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `MatchRecordedCrops/4096` | CPU | 150.42 µs | 1.96 µs | 150.41 µs | 27,230,072 |
| `MatchRecordedCrops/65536` | CPU | 2.448 ms | 47.12 µs | 2.448 ms | 26,769,636 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Replay.ConcreteChoicesPermitPolicyOnlyChanges` | 30.84 µs | 170.0 ns |
| `Replay.ChangesToGeometryOrInputsRequireAFork` | 50.01 µs | 1.05 µs |
| `Replay.RejectMissingWronglyTypedAndMisScopedEvidence` | 60.33 µs | 60.0 ns |
| `Replay.SelectedOrderMustMatchGraph` | 43.41 µs | 751.0 ns |

</details>

### run

[Benchmark](../../../modules/pipe/benches/run.cpp) · [Correctness tests](../../../modules/pipe/tests/run.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `RunFrames<false>/4096` | CPU | 1.26 µs | 177.4 ns | 1.26 µs | 3,261,327,433 |
| `RunFrames<false>/491520` | CPU | 57.65 µs | 9.40 µs | 57.64 µs | 8,526,405,957 |
| `RunFrames<false>/6220800` | CPU | 2.732 ms | 359.38 µs | 2.732 ms | 2,276,786,707 |
| `RunFrames<true>/4096` | CPU | 985.9 ns | 62.9 ns | 985.9 ns | 4,154,384,092 |
| `RunFrames<true>/491520` | CPU | 60.22 µs | 10.50 µs | 60.22 µs | 8,161,740,273 |
| `RunFrames<true>/6220800` | CPU | 2.180 ms | 170.54 µs | 2.180 ms | 2,853,162,347 |

<details>
<summary>Debug scenarios (10)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Run.ReuseOnlyPrivateBlocksAcrossSuccessAndFailure` | 163.95 µs | 3.79 µs |
| `Run.ReentrantUseIsRejectedWithoutPoisoningTheWorker` | 212.24 µs | 1.09 µs |
| `Run.SharedStageExecutesOnceAndSkippedBranchUsesExplicitBypass` | 134.28 µs | 131.0 ns |
| `Run.SamplingAndSkipPolicyAreNeverCalledDuringReplay` | 177.17 µs | 3.08 µs |
| `Run.BypassUsesPortIdentitiesAcrossDifferentDeclarationOrders` | 89.23 µs | 1.02 µs |
| `Run.DynamicOutputsExposeOnlyTheProducedPrefix` | 76.85 µs | 1.46 µs |
| `Run.InputMismatchFailsBeforeAnyKernel` | 101.06 µs | 881.0 ns |
| `Run.FailureOrCancellationCannotPublishPartialResults` | 231.82 µs | 802.0 ns |
| `Run.DisabledNodeReturnsOwnedIdentity` | 50.67 µs | 20.0 ns |
| `Run.PackedPointsSupportUnalignedSources` | 22.20 µs | 722.0 ns |

</details>

### run_image

[Benchmark](../../../modules/pipe/benches/run_image.cpp) · [Correctness tests](../../../modules/pipe/tests/run_image.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ReplayCrop/256` | CPU | 605.12 µs | 15.24 µs | 605.08 µs | 423,057 |
| `ReplayCrop/4096` | CPU | 9.814 ms | 406.72 µs | 9.822 ms | 417,348 |

<details>
<summary>Debug scenarios (5)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `RunImage.RecordedCropReusesPixelsAndSourceMeasurements` | 606.84 µs | 4.63 µs |
| `RunImage.TypedAdaptersPackAndQuantizeChannelRamp` | 32.96 µs | 1.50 µs |
| `RunImage.PreviewHaloIncludesAnImpulseOutsideTheRequestedTile` | 34.26 µs | 1.25 µs |
| `RunImage.CapturesDistinguishDoubleNormalizationFromChannelReordering` | 128.54 µs | 532.0 ns |
| `RunImage.OpaqueMaskExplainsTheFirstChangeWithoutCapturingPixels` | 100.23 µs | 1.69 µs |

</details>

### sample

[Benchmark](../../../modules/pipe/benches/sample.cpp) · [Correctness tests](../../../modules/pipe/tests/sample.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `DrawCrops/64` | CPU | 3.08 µs | 134.6 ns | 3.08 µs | 20,794,684 |
| `DrawCrops/4096` | CPU | 193.17 µs | 5.01 µs | 193.16 µs | 21,203,860 |

<details>
<summary>Debug scenarios (6)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Sample.VersionOneReferenceWordsAndMapping` | 172.49 µs | 1.82 µs |
| `Sample.ScopeIsIndependentOfBatchPartitionAndOrder` | 5.258 ms | 244.76 µs |
| `Sample.FiniteEndpointsAndCorrelatedDraws` | 72.73 µs | 3.25 µs |
| `Sample.RelativeWeightsAndImpossibleSelections` | 55.49 µs | 1.37 µs |
| `Sample.SparseAndDenseSubsetsMatchManualSwaps` | 892.85 µs | 7.92 µs |
| `Sample.ExhaustionNeverSilentlyChangesTheWindow` | 71.56 µs | 13.66 µs |

</details>

### spatial

[Benchmark](../../../modules/pipe/benches/spatial.cpp) · [Correctness tests](../../../modules/pipe/tests/spatial.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ReframePointCloud/65536` | CPU | 943.15 µs | 7.75 µs | 943.11 µs | 69,486,394 |
| `ReframePointCloud/1048576` | CPU | 15.451 ms | 571.14 µs | 15.452 ms | 67,864,306 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Spatial.ReframeCompensatesCameraWhilePerturbationMovesSubject` | 12.49 µs | 400.0 ns |
| `Spatial.DensityReductionRetainsSparsePointIDs` | 19.86 µs | 89.0 ns |
| `Spatial.MeshCornersRetainFaceAndVertexSources` | 19.46 µs | 2.52 µs |
| `Spatial.VoxelWindowPreservesGlobalSourceAndUnknownState` | 20.81 µs | 1.17 µs |

</details>

### spatial_sensor

[Benchmark](../../../modules/pipe/benches/spatial_sensor.cpp) · [Correctness tests](../../../modules/pipe/tests/spatial_sensor.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `SynchronizeSensorFrames/4096` | CPU | 385.30 µs | 31.24 µs | 385.27 µs | 10,630,750 |
| `SynchronizeSensorFrames/65536` | CPU | 10.033 ms | 2.080 ms | 10.033 ms | 6,531,922 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Sensors.RepeatedTimestampsAndUnavailableSweepsRemainDistinct` | 30.66 µs | 1.79 µs |
| `Sensors.TwoCameraBaselineAndVersionGap` | 39.01 µs | 4.27 µs |
| `Sensors.MetricDepthHolesAndSourceIdentity` | 22.54 µs | 1.45 µs |

</details>

### trace

[Benchmark](../../../modules/pipe/benches/trace.cpp) · [Correctness tests](../../../modules/pipe/tests/trace.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `TraceFirstMovement/4096` | CPU | 227.41 µs | 17.04 µs | 227.39 µs | 18,011,903 |
| `TraceFirstMovement/65536` | CPU | 3.980 ms | 84.47 µs | 3.980 ms | 16,467,217 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Trace.FillOnlyAdmittedPayloadsWithoutCopyingOrPublishingFailedWrites` | 34.15 µs | 80.0 ns |
| `Trace.IndependentBranchesHaveTwoEarliestChanges` | 29.50 µs | 280.0 ns |
| `Trace.PayloadLifetimeEvictionAndRedaction` | 20.53 µs | 190.0 ns |
| `Trace.MissingParentsAndSeparateBudgets` | 23.45 µs | 401.0 ns |

</details>

[All reports](../README.md) · [Reproduce locally](../../../benches/README.md)

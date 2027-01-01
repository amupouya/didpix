# pipe · modules

<!-- current:start -->
[Current suite](../README.md#current-suite) · [Measurement method](../README.md#current-method)

## Current run

**15 file pairs · 37 kernel cases · 77 scenarios**. Open a file to see its results. CUDA marks cases taken from the GPU-enabled build.

<details>
<summary>batch.cpp · 2 kernels · 8 scenarios</summary>

[Benchmark](../../../modules/pipe/benches/batch.cpp) · [Tests](../../../modules/pipe/tests/batch.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `DispatchOfflineJobs/256` | cpu | 128.723 µs | 5.468 µs | 129.020 µs | 1,988,771.4 |
| `DispatchOfflineJobs/4096` | cpu | 2.047 ms | 80.855 µs | 2.047 ms | 2,000,612.6 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Batch.OfflineTailBorrowsInputsAndDeliversOwnedTensorsOnCallerThread` | 111.610 µs | 360.000 ns |
| `Batch.ReversedCompletionCannotReorderDeliveryOrReuseABlockedSlot` | 281.592 µs | 9.228 µs |
| `Batch.BlockedSinkKeepsItsSlotUntilTheCallbackReturns` | 258.728 µs | 1.933 µs |
| `Batch.LiveBurstReportsExactVictimsAndLimitingResource` | 185.831 µs | 5.951 µs |
| `Batch.MissingObservationAndProviderFailureDoNotLoseFollowingJobs` | 257.736 µs | 1.743 µs |
| `Batch.CancellationAccountsForEveryUnstartedJob` | 159.390 µs | 6.321 µs |
| `Batch.SinkFailureJoinsWorkersAndLeavesPreparedPlanReusable` | 280.389 µs | 30.377 µs |
| `Batch.InvalidOrOverflowingLimitsFailBeforeExecution` | 72.697 µs | 1.723 µs |

</details>

<details>
<summary>graph.cpp · 2 kernels · 8 scenarios</summary>

[Benchmark](../../../modules/pipe/benches/graph.cpp) · [Tests](../../../modules/pipe/tests/graph.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `SelectStageChain/256` | cpu | 1.871 µs | 107.578 ns | 1.871 µs | 136,814,217.4 |
| `SelectStageChain/4096` | cpu | 27.316 µs | 3.414 µs | 27.317 µs | 149,948,671.6 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Graph.StableDiamondAndRequestedBranches` | 138.271 µs | 1.793 µs |
| `Graph.ExplicitBypassSelectsOnlyOneProducer` | 159.501 µs | 9.298 µs |
| `Graph.ClosedCycleExcludesBlockedDescendant` | 73.509 µs | 391.000 ns |
| `Graph.RejectAmbiguousMissingAndIncompatibleEndpoints` | 285.429 µs | 9.608 µs |
| `Graph.RejectDuplicateBindingsAndBadDeclarations` | 177.175 µs | 7.625 µs |
| `Graph.MultipleOutputsAndIndependentSources` | 39.004 µs | 291.000 ns |
| `Graph.IndependentBudgetsAndCancellation` | 143.511 µs | 3.296 µs |
| `Graph.IterativeChainWithZeroAndSparseIdentities` | 99.386 ms | 4.832 ms |

</details>

<details>
<summary>image.cpp · 2 kernels · 5 scenarios</summary>

[Benchmark](../../../modules/pipe/benches/image.cpp) · [Tests](../../../modules/pipe/tests/image.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `CropImageWindow/1024` | cpu | 15.522 µs | 1.189 µs | 15.613 µs | 16,888,606,465.7 |
| `CropImageWindow/4096` | cpu | 1.278 ms | 52.882 µs | 1.278 ms | 3,282,703,480.6 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Pixels.CropTouchesOnlyTheRequestedTile` | 26.620 µs | 561.000 ns |
| `Pixels.LabelPlanesAndValidityPreserveIDs` | 27.512 µs | 320.000 ns |
| `Pixels.DeclaredResamplingsAndOrientation` | 32.862 µs | 140.000 ns |
| `Pixels.EffectiveThresholdAndNeighborhoods` | 47.209 µs | 391.000 ns |
| `Pixels.DonorOrderAndOcclusionAreExplicit` | 22.843 µs | 40.000 ns |

</details>

<details>
<summary>image_tensor.cpp · 4 kernels · 2 scenarios</summary>

[Benchmark](../../../modules/pipe/benches/image_tensor.cpp) · [Tests](../../../modules/pipe/tests/image_tensor.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `PackChannelPlanes/512` | cpu | 1.814 ms | 71.927 µs | 1.814 ms | 144,529,257.1 |
| `PackChannelPlanes/2048` | cpu | 29.507 ms | 303.870 µs | 29.507 ms | 142,147,213.6 |
| `ConvertImageBatch/1` | cpu | 3.382 ms | 43.913 µs | 3.382 ms | 1,839,582,209.5 |
| `ConvertImageBatch/4` | cpu | 13.214 ms | 551.768 µs | 13.228 ms | 1,883,100,528.9 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Preprocess.ChannelRampAndNonSquarePacking` | 17.654 µs | 11.000 ns |
| `Preprocess.PerAxisQuantizationAndNumericCast` | 17.092 µs | 40.000 ns |

</details>

<details>
<summary>labels.cpp · 2 kernels · 5 scenarios</summary>

[Benchmark](../../../modules/pipe/benches/labels.cpp) · [Tests](../../../modules/pipe/tests/labels.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ClipObjectLabels/4096` | cpu | 732.595 µs | 83.501 µs | 733.068 µs | 5,591,082.8 |
| `ClipObjectLabels/65536` | cpu | 14.775 ms | 3.168 ms | 14.776 ms | 4,435,457.2 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Labels.TwelveObjectsReuseVisibilityAcrossPolicies` | 95.711 µs | 821.000 ns |
| `Labels.DegenerateInputHasNoVisibilityEvidence` | 25.257 µs | 700.000 ns |
| `Labels.PolygonHolesRotatedCornersAndDisconnectedLines` | 178.457 µs | 1.462 µs |
| `Labels.MirroredJointIDsUseSkeletonPairs` | 17.012 µs | 280.000 ns |
| `Labels.CropAndReflectPreserveMaskIdentity` | 99.378 µs | 852.000 ns |

</details>

<details>
<summary>labels_spatial.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../modules/pipe/benches/labels_spatial.cpp) · [Tests](../../../modules/pipe/tests/labels_spatial.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ReframeCuboids/4096` | cpu | 949.969 µs | 138.851 µs | 949.833 µs | 4,311,719.4 |
| `ReframeCuboids/65536` | cpu | 15.402 ms | 1.925 ms | 15.402 ms | 4,255,044.2 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Labels3D.ReframingPreservesOriginalCuboidAndUnknownVisibility` | 12.504 µs | 51.000 ns |
| `Labels3D.SparseFaceIDsNeverMatchAcrossSources` | 9.137 µs | 0.000 ns |

</details>

<details>
<summary>map.cpp · 2 kernels · 6 scenarios</summary>

[Benchmark](../../../modules/pipe/benches/map.cpp) · [Tests](../../../modules/pipe/tests/map.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `MapLetterboxCenters/4096` | cpu | 172.992 µs | 18.027 µs | 172.981 µs | 23,677,385.1 |
| `MapLetterboxCenters/65536` | cpu | 2.657 ms | 382.882 µs | 2.657 ms | 24,662,032.0 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Map.OddLetterboxHasNoSourceInPadding` | 16.632 µs | 140.000 ns |
| `Map.ReflectionAndCropKeepIntermediateSupport` | 21.862 µs | 392.000 ns |
| `Map.PositionDoesNotReconstructQuantizedPixels` | 7.474 µs | 140.000 ns |
| `Map.PhysicalFramesAndUnitsMustAgree` | 6.963 µs | 170.000 ns |
| `Map.SparseContributorsKeepSourceAndRevision` | 13.756 µs | 60.000 ns |
| `Map.DroppedTimeLinkCannotBeTraversed` | 4.789 µs | 20.000 ns |

</details>

<details>
<summary>plan.cpp · 2 kernels · 4 scenarios</summary>

[Benchmark](../../../modules/pipe/benches/plan.cpp) · [Tests](../../../modules/pipe/tests/plan.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `PlanImageStage/256` | cpu | 223.928 µs | 18.815 µs | 223.915 µs | 1,143,224.8 |
| `PlanImageStage/4096` | cpu | 3.472 ms | 164.678 µs | 3.474 ms | 1,179,869.4 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Plan.ForkKeepsSharedInputLiveUntilSecondBranch` | 244.231 µs | 7.975 µs |
| `Plan.UnusedBranchesNeedNoAdapterAndIdentityNeedsNoBlock` | 104.096 µs | 1.112 µs |
| `Plan.InvalidSignaturesAndLateShapeMismatch` | 232.760 µs | 272.000 ns |
| `Plan.PreviewHaloAndGlobalEvidence` | 6.994 µs | 41.000 ns |

</details>

<details>
<summary>replay.cpp · 2 kernels · 4 scenarios</summary>

[Benchmark](../../../modules/pipe/benches/replay.cpp) · [Tests](../../../modules/pipe/tests/replay.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `MatchRecordedCrops/4096` | cpu | 171.241 µs | 12.182 µs | 171.227 µs | 23,919,518.1 |
| `MatchRecordedCrops/65536` | cpu | 2.695 ms | 219.401 µs | 2.695 ms | 24,320,837.9 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Replay.ConcreteChoicesPermitPolicyOnlyChanges` | 27.822 µs | 110.000 ns |
| `Replay.ChangesToGeometryOrInputsRequireAFork` | 44.354 µs | 100.000 ns |
| `Replay.RejectMissingWronglyTypedAndMisScopedEvidence` | 49.433 µs | 20.000 ns |
| `Replay.SelectedOrderMustMatchGraph` | 38.172 µs | 421.000 ns |

</details>

<details>
<summary>run.cpp · 7 kernels · 11 scenarios</summary>

[Benchmark](../../../modules/pipe/benches/run.cpp) · [Tests](../../../modules/pipe/tests/run.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `RunFrames<false>/4096` | cpu | 1.335 µs | 48.666 ns | 1.337 µs | 3,067,140,763.3 |
| `RunFrames<false>/491520` | cpu | 64.043 µs | 2.282 µs | 64.039 µs | 7,674,812,924.0 |
| `RunFrames<false>/6220800` | cpu | 2.631 ms | 170.153 µs | 2.631 ms | 2,364,487,531.9 |
| `RunFrames<true>/4096` | cpu | 1.094 µs | 112.750 ns | 1.094 µs | 3,742,412,699.1 |
| `RunFrames<true>/491520` | cpu | 65.418 µs | 2.895 µs | 65.411 µs | 7,513,511,628.6 |
| `RunFrames<true>/6220800` | cpu | 2.428 ms | 73.288 µs | 2.428 ms | 2,561,892,426.7 |
| `RetainSmall/6220800` | cpu | 7.408 ms | 139.292 µs | 7.408 ms | 1,079.9 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Run.ReuseOnlyPrivateBlocksAcrossSuccessAndFailure` | 144.032 µs | 2.795 µs |
| `Run.ReentrantUseIsRejectedWithoutPoisoningTheWorker` | 189.358 µs | 2.765 µs |
| `Run.SharedStageExecutesOnceAndSkippedBranchUsesExplicitBypass` | 120.017 µs | 732.000 ns |
| `Run.SamplingAndSkipPolicyAreNeverCalledDuringReplay` | 169.370 µs | 6.913 µs |
| `Run.BypassUsesPortIdentitiesAcrossDifferentDeclarationOrders` | 80.872 µs | 641.000 ns |
| `Run.TerminalStorageDoesNotPinTheLargestIntermediate` | 22.123 ms | 333.389 µs |
| `Run.DynamicOutputsExposeOnlyTheProducedPrefix` | 99.909 µs | 1.473 µs |
| `Run.InputMismatchFailsBeforeAnyKernel` | 93.857 µs | 872.000 ns |
| `Run.FailureOrCancellationCannotPublishPartialResults` | 208.704 µs | 1.172 µs |
| `Run.DisabledNodeReturnsOwnedIdentity` | 47.680 µs | 681.000 ns |
| `Run.PackedPointsSupportUnalignedSources` | 21.300 µs | 200.000 ns |

</details>

<details>
<summary>run_image.cpp · 2 kernels · 5 scenarios</summary>

[Benchmark](../../../modules/pipe/benches/run_image.cpp) · [Tests](../../../modules/pipe/tests/run_image.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ReplayCrop/256` | cpu | 673.707 µs | 65.101 µs | 673.661 µs | 379,987.4 |
| `ReplayCrop/4096` | cpu | 9.613 ms | 358.945 µs | 9.613 ms | 426,080.9 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `RunImage.RecordedCropReusesPixelsAndSourceMeasurements` | 504.643 µs | 1.753 µs |
| `RunImage.TypedAdaptersPackAndQuantizeChannelRamp` | 28.684 µs | 310.000 ns |
| `RunImage.PreviewHaloIncludesAnImpulseOutsideTheRequestedTile` | 34.575 µs | 4.218 µs |
| `RunImage.CapturesDistinguishDoubleNormalizationFromChannelReordering` | 117.753 µs | 2.706 µs |
| `RunImage.OpaqueMaskExplainsTheFirstChangeWithoutCapturingPixels` | 92.054 µs | 240.000 ns |

</details>

<details>
<summary>sample.cpp · 2 kernels · 6 scenarios</summary>

[Benchmark](../../../modules/pipe/benches/sample.cpp) · [Tests](../../../modules/pipe/tests/sample.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `DrawCrops/64` | cpu | 3.065 µs | 130.316 ns | 3.065 µs | 20,881,973.7 |
| `DrawCrops/4096` | cpu | 226.476 µs | 16.896 µs | 226.622 µs | 18,085,798.3 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Sample.VersionOneReferenceWordsAndMapping` | 161.696 µs | 2.735 µs |
| `Sample.ScopeIsIndependentOfBatchPartitionAndOrder` | 5.156 ms | 127.480 µs |
| `Sample.FiniteEndpointsAndCorrelatedDraws` | 64.652 µs | 50.000 ns |
| `Sample.RelativeWeightsAndImpossibleSelections` | 52.889 µs | 8.175 µs |
| `Sample.SparseAndDenseSubsetsMatchManualSwaps` | 817.293 µs | 1.112 µs |
| `Sample.ExhaustionNeverSilentlyChangesTheWindow` | 51.998 µs | 371.000 ns |

</details>

<details>
<summary>spatial.cpp · 2 kernels · 4 scenarios</summary>

[Benchmark](../../../modules/pipe/benches/spatial.cpp) · [Tests](../../../modules/pipe/tests/spatial.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ReframePointCloud/65536` | cpu | 1.034 ms | 46.223 µs | 1.034 ms | 63,399,085.3 |
| `ReframePointCloud/1048576` | cpu | 15.359 ms | 511.170 µs | 15.359 ms | 68,271,538.1 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Spatial.ReframeCompensatesCameraWhilePerturbationMovesSubject` | 13.746 µs | 772.000 ns |
| `Spatial.DensityReductionRetainsSparsePointIDs` | 21.320 µs | 871.000 ns |
| `Spatial.MeshCornersRetainFaceAndVertexSources` | 20.920 µs | 160.000 ns |
| `Spatial.VoxelWindowPreservesGlobalSourceAndUnknownState` | 21.160 µs | 2.525 µs |

</details>

<details>
<summary>spatial_sensor.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../modules/pipe/benches/spatial_sensor.cpp) · [Tests](../../../modules/pipe/tests/spatial_sensor.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `SynchronizeSensorFrames/4096` | cpu | 349.296 µs | 12.587 µs | 349.265 µs | 11,726,440.2 |
| `SynchronizeSensorFrames/65536` | cpu | 10.051 ms | 1.004 ms | 10.052 ms | 6,520,222.0 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Sensors.RepeatedTimestampsAndUnavailableSweepsRemainDistinct` | 27.622 µs | 2.254 µs |
| `Sensors.TwoCameraBaselineAndVersionGap` | 34.666 µs | 1.083 µs |
| `Sensors.MetricDepthHolesAndSourceIdentity` | 17.823 µs | 611.000 ns |

</details>

<details>
<summary>trace.cpp · 2 kernels · 4 scenarios</summary>

[Benchmark](../../../modules/pipe/benches/trace.cpp) · [Tests](../../../modules/pipe/tests/trace.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `TraceFirstMovement/4096` | cpu | 206.950 µs | 5.200 µs | 206.935 µs | 19,792,216.8 |
| `TraceFirstMovement/65536` | cpu | 3.419 ms | 191.382 µs | 3.419 ms | 19,166,021.9 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Trace.FillOnlyAdmittedPayloadsWithoutCopyingOrPublishingFailedWrites` | 29.977 µs | 260.000 ns |
| `Trace.IndependentBranchesHaveTwoEarliestChanges` | 26.360 µs | 181.000 ns |
| `Trace.PayloadLifetimeEvictionAndRedaction` | 18.024 µs | 301.000 ns |
| `Trace.MissingParentsAndSeparateBudgets` | 20.679 µs | 250.000 ns |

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

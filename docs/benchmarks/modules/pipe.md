# pipe · modules

[All reports](../README.md) · [Method](../README.md#method) · [Tutorial](../../tutor/pipelines.md) · [Component](../../../modules/pipe)

**15 file pairs · 34 Release cases · 76 Debug scenarios**

Graph planning, transforms, label mapping, replay and batch execution. Workspace reuse applies to compatible prepared plans.

### Workspace lifetime

The two-stage copy plan processes 6,220,800 bytes. The reused workspace
exists before timing. No model executes in this test.

```text
Reuse                ████████████████████         2.455 ms
Fresh                ████████████████████████     2.915 ms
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
| `DispatchOfflineJobs/256` | CPU | 215.63 µs | 15.52 µs | 221.98 µs | 1,187,234 |
| `DispatchOfflineJobs/4096` | CPU | 3.429 ms | 238.99 µs | 3.429 ms | 1,194,371 |

<details>
<summary>Debug scenarios (8)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Batch.OfflineTailBorrowsInputsAndDeliversOwnedTensorsOnCallerThread` | 137.42 µs | 130.0 ns |
| `Batch.ReversedCompletionCannotReorderDeliveryOrReuseABlockedSlot` | 334.78 µs | 3.64 µs |
| `Batch.BlockedSinkKeepsItsSlotUntilTheCallbackReturns` | 324.28 µs | 4.06 µs |
| `Batch.LiveBurstReportsExactVictimsAndLimitingResource` | 224.64 µs | 1.66 µs |
| `Batch.MissingObservationAndProviderFailureDoNotLoseFollowingJobs` | 287.68 µs | 9.43 µs |
| `Batch.CancellationAccountsForEveryUnstartedJob` | 194.34 µs | 6.92 µs |
| `Batch.SinkFailureJoinsWorkersAndLeavesPreparedPlanReusable` | 309.89 µs | 12.98 µs |
| `Batch.InvalidOrOverflowingLimitsFailBeforeExecution` | 84.72 µs | 150.0 ns |

</details>

### graph

[Benchmark](../../../modules/pipe/benches/graph.cpp) · [Correctness tests](../../../modules/pipe/tests/graph.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `SelectStageChain/256` | CPU | 2.90 µs | 109.9 ns | 2.95 µs | 88,262,849 |
| `SelectStageChain/4096` | CPU | 39.68 µs | 3.98 µs | 39.68 µs | 103,232,757 |

<details>
<summary>Debug scenarios (8)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Graph.StableDiamondAndRequestedBranches` | 192.54 µs | 782.0 ns |
| `Graph.ExplicitBypassSelectsOnlyOneProducer` | 208.33 µs | 15.53 µs |
| `Graph.ClosedCycleExcludesBlockedDescendant` | 110.09 µs | 10.48 µs |
| `Graph.RejectAmbiguousMissingAndIncompatibleEndpoints` | 391.27 µs | 26.61 µs |
| `Graph.RejectDuplicateBindingsAndBadDeclarations` | 254.12 µs | 12.27 µs |
| `Graph.MultipleOutputsAndIndependentSources` | 54.50 µs | 3.29 µs |
| `Graph.IndependentBudgetsAndCancellation` | 218.09 µs | 2.43 µs |
| `Graph.IterativeChainWithZeroAndSparseIdentities` | 139.929 ms | 6.455 ms |

</details>

### image

[Benchmark](../../../modules/pipe/benches/image.cpp) · [Correctness tests](../../../modules/pipe/tests/image.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `CropImageWindow/1024` | CPU | 21.88 µs | 952.3 ns | 21.88 µs | 11,979,029,917 |
| `CropImageWindow/4096` | CPU | 1.367 ms | 80.86 µs | 1.367 ms | 3,068,603,153 |

<details>
<summary>Debug scenarios (5)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Pixels.CropTouchesOnlyTheRequestedTile` | 34.11 µs | 270.0 ns |
| `Pixels.LabelPlanesAndValidityPreserveIDs` | 35.73 µs | 300.0 ns |
| `Pixels.DeclaredResamplingsAndOrientation` | 43.89 µs | 281.0 ns |
| `Pixels.EffectiveThresholdAndNeighborhoods` | 60.95 µs | 430.0 ns |
| `Pixels.DonorOrderAndOcclusionAreExplicit` | 28.39 µs | 120.0 ns |

</details>

### image_tensor

[Benchmark](../../../modules/pipe/benches/image_tensor.cpp) · [Correctness tests](../../../modules/pipe/tests/image_tensor.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `PackChannelPlanes/512` | CPU | 2.869 ms | 124.13 µs | 2.870 ms | 91,358,135 |
| `PackChannelPlanes/2048` | CPU | 47.618 ms | 2.315 ms | 47.619 ms | 88,081,465 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Preprocess.ChannelRampAndNonSquarePacking` | 22.26 µs | 150.0 ns |
| `Preprocess.PerAxisQuantizationAndNumericCast` | 21.44 µs | 91.0 ns |

</details>

### labels

[Benchmark](../../../modules/pipe/benches/labels.cpp) · [Correctness tests](../../../modules/pipe/tests/labels.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ClipObjectLabels/4096` | CPU | 1.168 ms | 22.90 µs | 1.168 ms | 3,505,976 |
| `ClipObjectLabels/65536` | CPU | 33.746 ms | 252.65 µs | 33.761 ms | 1,942,035 |

<details>
<summary>Debug scenarios (5)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Labels.TwelveObjectsReuseVisibilityAcrossPolicies` | 113.33 µs | 2.75 µs |
| `Labels.DegenerateInputHasNoVisibilityEvidence` | 31.28 µs | 1.02 µs |
| `Labels.PolygonHolesRotatedCornersAndDisconnectedLines` | 191.50 µs | 1.80 µs |
| `Labels.MirroredJointIDsUseSkeletonPairs` | 21.44 µs | 261.0 ns |
| `Labels.CropAndReflectPreserveMaskIdentity` | 125.11 µs | 140.0 ns |

</details>

### labels_spatial

[Benchmark](../../../modules/pipe/benches/labels_spatial.cpp) · [Correctness tests](../../../modules/pipe/tests/labels_spatial.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ReframeCuboids/4096` | CPU | 1.127 ms | 15.13 µs | 1.128 ms | 3,633,415 |
| `ReframeCuboids/65536` | CPU | 19.027 ms | 1.358 ms | 19.026 ms | 3,444,441 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Labels3D.ReframingPreservesOriginalCuboidAndUnknownVisibility` | 16.02 µs | 400.0 ns |
| `Labels3D.SparseFaceIDsNeverMatchAcrossSources` | 11.47 µs | 330.0 ns |

</details>

### map

[Benchmark](../../../modules/pipe/benches/map.cpp) · [Correctness tests](../../../modules/pipe/tests/map.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `MapLetterboxCenters/4096` | CPU | 237.97 µs | 19.71 µs | 237.93 µs | 17,212,467 |
| `MapLetterboxCenters/65536` | CPU | 3.849 ms | 322.03 µs | 3.850 ms | 17,025,703 |

<details>
<summary>Debug scenarios (6)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Map.OddLetterboxHasNoSourceInPadding` | 21.86 µs | 29.0 ns |
| `Map.ReflectionAndCropKeepIntermediateSupport` | 30.16 µs | 91.0 ns |
| `Map.PositionDoesNotReconstructQuantizedPixels` | 10.62 µs | 30.0 ns |
| `Map.PhysicalFramesAndUnitsMustAgree` | 9.23 µs | 71.0 ns |
| `Map.SparseContributorsKeepSourceAndRevision` | 17.98 µs | 30.0 ns |
| `Map.DroppedTimeLinkCannotBeTraversed` | 6.20 µs | 70.0 ns |

</details>

### plan

[Benchmark](../../../modules/pipe/benches/plan.cpp) · [Correctness tests](../../../modules/pipe/tests/plan.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `PlanImageStage/256` | CPU | 352.28 µs | 11.42 µs | 352.26 µs | 726,696 |
| `PlanImageStage/4096` | CPU | 5.579 ms | 301.18 µs | 5.578 ms | 734,204 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Plan.ForkKeepsSharedInputLiveUntilSecondBranch` | 313.17 µs | 552.0 ns |
| `Plan.UnusedBranchesNeedNoAdapterAndIdentityNeedsNoBlock` | 136.78 µs | 1.05 µs |
| `Plan.InvalidSignaturesAndLateShapeMismatch` | 309.28 µs | 420.0 ns |
| `Plan.PreviewHaloAndGlobalEvidence` | 8.82 µs | 101.0 ns |

</details>

### replay

[Benchmark](../../../modules/pipe/benches/replay.cpp) · [Correctness tests](../../../modules/pipe/tests/replay.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `MatchRecordedCrops/4096` | CPU | 301.63 µs | 12.95 µs | 301.59 µs | 13,579,676 |
| `MatchRecordedCrops/65536` | CPU | 4.532 ms | 54.81 µs | 4.537 ms | 14,461,930 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Replay.ConcreteChoicesPermitPolicyOnlyChanges` | 36.88 µs | 511.0 ns |
| `Replay.ChangesToGeometryOrInputsRequireAFork` | 59.27 µs | 471.0 ns |
| `Replay.RejectMissingWronglyTypedAndMisScopedEvidence` | 68.72 µs | 1.20 µs |
| `Replay.SelectedOrderMustMatchGraph` | 48.34 µs | 661.0 ns |

</details>

### run

[Benchmark](../../../modules/pipe/benches/run.cpp) · [Correctness tests](../../../modules/pipe/tests/run.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `RunFrames<false>/4096` | CPU | 1.88 µs | 105.4 ns | 1.88 µs | 2,178,714,364 |
| `RunFrames<false>/491520` | CPU | 88.56 µs | 11.77 µs | 88.57 µs | 5,549,865,940 |
| `RunFrames<false>/6220800` | CPU | 2.915 ms | 159.48 µs | 2.915 ms | 2,133,765,794 |
| `RunFrames<true>/4096` | CPU | 1.70 µs | 120.2 ns | 1.70 µs | 2,407,856,336 |
| `RunFrames<true>/491520` | CPU | 79.72 µs | 2.84 µs | 79.80 µs | 6,165,226,041 |
| `RunFrames<true>/6220800` | CPU | 2.455 ms | 126.82 µs | 2.455 ms | 2,534,439,264 |

<details>
<summary>Debug scenarios (10)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Run.ReuseOnlyPrivateBlocksAcrossSuccessAndFailure` | 185.68 µs | 4.71 µs |
| `Run.ReentrantUseIsRejectedWithoutPoisoningTheWorker` | 239.37 µs | 1.54 µs |
| `Run.SharedStageExecutesOnceAndSkippedBranchUsesExplicitBypass` | 151.28 µs | 31.0 ns |
| `Run.SamplingAndSkipPolicyAreNeverCalledDuringReplay` | 196.83 µs | 471.0 ns |
| `Run.BypassUsesPortIdentitiesAcrossDifferentDeclarationOrders` | 99.23 µs | 400.0 ns |
| `Run.DynamicOutputsExposeOnlyTheProducedPrefix` | 89.60 µs | 3.54 µs |
| `Run.InputMismatchFailsBeforeAnyKernel` | 113.65 µs | 100.0 ns |
| `Run.FailureOrCancellationCannotPublishPartialResults` | 259.19 µs | 791.0 ns |
| `Run.DisabledNodeReturnsOwnedIdentity` | 57.78 µs | 782.0 ns |
| `Run.PackedPointsSupportUnalignedSources` | 23.68 µs | 882.0 ns |

</details>

### run_image

[Benchmark](../../../modules/pipe/benches/run_image.cpp) · [Correctness tests](../../../modules/pipe/tests/run_image.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ReplayCrop/256` | CPU | 919.25 µs | 31.45 µs | 919.21 µs | 278,488 |
| `ReplayCrop/4096` | CPU | 14.661 ms | 507.98 µs | 14.662 ms | 279,378 |

<details>
<summary>Debug scenarios (5)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `RunImage.RecordedCropReusesPixelsAndSourceMeasurements` | 679.88 µs | 501.0 ns |
| `RunImage.TypedAdaptersPackAndQuantizeChannelRamp` | 35.22 µs | 2.73 µs |
| `RunImage.PreviewHaloIncludesAnImpulseOutsideTheRequestedTile` | 37.11 µs | 661.0 ns |
| `RunImage.CapturesDistinguishDoubleNormalizationFromChannelReordering` | 156.41 µs | 6.28 µs |
| `RunImage.OpaqueMaskExplainsTheFirstChangeWithoutCapturingPixels` | 109.95 µs | 220.0 ns |

</details>

### sample

[Benchmark](../../../modules/pipe/benches/sample.cpp) · [Correctness tests](../../../modules/pipe/tests/sample.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `DrawCrops/64` | CPU | 4.64 µs | 219.0 ns | 4.64 µs | 13,786,653 |
| `DrawCrops/4096` | CPU | 293.73 µs | 8.33 µs | 293.71 µs | 13,945,005 |

<details>
<summary>Debug scenarios (6)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Sample.VersionOneReferenceWordsAndMapping` | 179.62 µs | 211.0 ns |
| `Sample.ScopeIsIndependentOfBatchPartitionAndOrder` | 5.621 ms | 982.0 ns |
| `Sample.FiniteEndpointsAndCorrelatedDraws` | 64.09 µs | 781.0 ns |
| `Sample.RelativeWeightsAndImpossibleSelections` | 52.91 µs | 91.0 ns |
| `Sample.SparseAndDenseSubsetsMatchManualSwaps` | 1.102 ms | 190.0 ns |
| `Sample.ExhaustionNeverSilentlyChangesTheWindow` | 59.65 µs | 712.0 ns |

</details>

### spatial

[Benchmark](../../../modules/pipe/benches/spatial.cpp) · [Correctness tests](../../../modules/pipe/tests/spatial.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ReframePointCloud/65536` | CPU | 1.297 ms | 31.28 µs | 1.297 ms | 50,543,931 |
| `ReframePointCloud/1048576` | CPU | 22.134 ms | 1.080 ms | 22.134 ms | 47,375,063 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Spatial.ReframeCompensatesCameraWhilePerturbationMovesSubject` | 14.10 µs | 130.0 ns |
| `Spatial.DensityReductionRetainsSparsePointIDs` | 22.35 µs | 182.0 ns |
| `Spatial.MeshCornersRetainFaceAndVertexSources` | 19.27 µs | 320.0 ns |
| `Spatial.VoxelWindowPreservesGlobalSourceAndUnknownState` | 19.78 µs | 11.0 ns |

</details>

### spatial_sensor

[Benchmark](../../../modules/pipe/benches/spatial_sensor.cpp) · [Correctness tests](../../../modules/pipe/tests/spatial_sensor.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `SynchronizeSensorFrames/4096` | CPU | 660.92 µs | 38.01 µs | 660.96 µs | 6,197,454 |
| `SynchronizeSensorFrames/65536` | CPU | 14.644 ms | 1.939 ms | 14.643 ms | 4,475,408 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Sensors.RepeatedTimestampsAndUnavailableSweepsRemainDistinct` | 29.99 µs | 151.0 ns |
| `Sensors.TwoCameraBaselineAndVersionGap` | 39.98 µs | 391.0 ns |
| `Sensors.MetricDepthHolesAndSourceIdentity` | 19.82 µs | 130.0 ns |

</details>

### trace

[Benchmark](../../../modules/pipe/benches/trace.cpp) · [Correctness tests](../../../modules/pipe/tests/trace.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `TraceFirstMovement/4096` | CPU | 393.14 µs | 19.79 µs | 394.74 µs | 10,418,753 |
| `TraceFirstMovement/65536` | CPU | 6.287 ms | 500.08 µs | 6.287 ms | 10,424,089 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Trace.FillOnlyAdmittedPayloadsWithoutCopyingOrPublishingFailedWrites` | 41.09 µs | 2.21 µs |
| `Trace.IndependentBranchesHaveTwoEarliestChanges` | 34.40 µs | 140.0 ns |
| `Trace.PayloadLifetimeEvictionAndRedaction` | 23.40 µs | 50.0 ns |
| `Trace.MissingParentsAndSeparateBudgets` | 26.98 µs | 150.0 ns |

</details>

[All reports](../README.md) · [Reproduce locally](../../../benches/README.md)

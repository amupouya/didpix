# pipe · modules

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

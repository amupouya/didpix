# model · modules

[All reports](../README.md) · [Method](../README.md#method) · [Tutorial](../../tutor/models.md) · [Component](../../../modules/model)

**15 file pairs · 33 Release cases · 52 Debug scenarios**

ONNX graph inspection, binding, prepared sessions and batch dispatch. Offline graph work and execution use different fixtures.

### Same graph, two execution providers

One prepared session runs an affine graph on 1,048,576 rows from host
memory. The [shared driver](../../../modules/model/benches/execute.hpp)
checks the host result in both cases. Times include dispatch and returning
data to the caller. Each provider uses its own build and repetition count.
These are elapsed times on the hardware listed in the [method](../README.md#method).

```text
CPU                  ████████████████████████    64.958 ms
CUDA                 ██                           4.156 ms
```

## Measurements

[backend](#backend) · [backend_cpu](#backend_cpu) · [backend_cuda](#backend_cuda) · [batch](#batch) · [batch_cuda](#batch_cuda) · [bind](#bind) · [compat](#compat) · [cuda](#cuda) · [graph](#graph) · [inspect](#inspect) · [meta](#meta) · [run](#run) · [run_cuda](#run_cuda) · [session](#session) · [signature](#signature)

Median and MAD use the indicated clock. Wall is the median elapsed time.
Units/s counts the work units defined in each source. Open a scenario table
for full test times including fixtures and assertions.

### backend

[Benchmark](../../../modules/model/benches/backend.cpp) · [Correctness tests](../../../modules/model/tests/backend.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ExecuteCpuKernel/65536/real_time` | WALL | 3.751 ms | 203.80 µs | 3.751 ms | 17,470,721 |
| `ExecuteCpuKernel/1048576/real_time` | WALL | 67.138 ms | 4.837 ms | 67.138 ms | 15,618,112 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Backend.ValidateBeforeCallingCompiler` | 276.56 µs | 1.36 µs |
| `Backend.CpuConsumesInlineAndExplicitExternalWeights` | 1.622 ms | 36.26 µs |

</details>

### backend_cpu

[Benchmark](../../../modules/model/benches/backend_cpu.cpp) · [Correctness tests](../../../modules/model/tests/backend_cpu.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ProbeAbsentAccelerator/65536` | CPU | 1.643 ms | 69.46 µs | 1.643 ms | 39,881,764 |
| `ProbeAbsentAccelerator/524288` | CPU | 13.318 ms | 290.38 µs | 13.318 ms | 39,367,292 |

<details>
<summary>Debug scenarios (1)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `CpuOnly.CudaSelectionIsUnavailableWithoutAProvider` | 4.37 µs | 220.0 ns |

</details>

### backend_cuda

[Benchmark](../../../modules/model/benches/backend_cuda.cpp) · [Correctness tests](../../../modules/model/tests/backend_cuda.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ExecuteCudaKernel/65536/real_time` | WALL | 401.20 µs | 2.53 µs | 401.20 µs | 163,350,401 |
| `ExecuteCudaKernel/1048576/real_time` | WALL | 3.918 ms | 29.01 µs | 3.918 ms | 267,598,084 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `CudaBackend.RejectInvalidConfiguration` | 1.809 ms | 36.56 µs |
| `CudaBackend.CompileVerifiedExternalWeightsAndReuseWorker` | 17.654 ms | 180.35 µs |
| `CudaBackend.CpuOnlyScalerCannotFallBackSilently` | 8.148 ms | 300.28 µs |

</details>

### batch

[Benchmark](../../../modules/model/benches/batch.cpp) · [Correctness tests](../../../modules/model/tests/batch.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `BatchCpu/262147/8/real_time` | WALL | 280.882 ms | 6.390 ms | 280.882 ms | 933,300 |
| `BatchCpu/1048579/4096/real_time` | WALL | 65.370 ms | 1.972 ms | 65.370 ms | 16,040,697 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Batch.FiveRowsUseThreeRealCallsAndASharedBias` | 1.035 ms | 56.02 µs |
| `Batch.ZeroCopyRowWindowsAndCancellationAtDelivery` | 277.50 µs | 16.92 µs |
| `Batch.RejectUnalignedIdentityBeforeDispatchAndPropagateSinkFailure` | 779.69 µs | 27.71 µs |
| `Batch.ReusesFullWindowsAndValidatesTailBeforeDelivery` | 56.938 ms | 57.32 µs |

</details>

### batch_cuda

[Benchmark](../../../modules/model/benches/batch_cuda.cpp) · [Correctness tests](../../../modules/model/tests/batch_cuda.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `BatchCuda/65539/128/real_time` | WALL | 28.359 ms | 253.32 µs | 28.359 ms | 2,311,022 |
| `BatchCuda/1048579/4096/real_time` | WALL | 19.098 ms | 1.30 µs | 19.098 ms | 54,906,134 |

<details>
<summary>Debug scenarios (1)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `CudaBatch.BoundRowsBeforeRunningAndMatchCpuById` | 29.577 ms | 9.726 ms |

</details>

### bind

[Benchmark](../../../modules/model/benches/bind.cpp) · [Correctness tests](../../../modules/model/tests/bind.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `PrepareRequests<false>/65536/1` | CPU | 24.819 ms | 670.02 µs | 24.819 ms | 2,640,528 |
| `PrepareRequests<false>/4096/32` | CPU | 32.640 ms | 270.08 µs | 32.640 ms | 125,490 |
| `PrepareRequests<true>/65536/1` | CPU | 36.842 ms | 379.27 µs | 36.857 ms | 1,778,852 |
| `PrepareRequests<true>/4096/32` | CPU | 33.634 ms | 1.698 ms | 33.633 ms | 121,783 |

<details>
<summary>Debug scenarios (5)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Bind.ReorderViewsAndPlanOnlyRequestedStorage` | 63.83 µs | 401.0 ns |
| `Bind.NestedReadsAndOverlappingWriters` | 72.37 µs | 41.0 ns |
| `Bind.RejectImplicitPackingAndUnresolvedDimensions` | 56.21 µs | 0.0 ns |
| `Bind.LaterExplicitShapeResolvesEarlierOutputAndExactBudget` | 49.62 µs | 381.0 ns |
| `Bind.ReadOnlyFastPathStillRejectsUnalignedInputs` | 17.19 µs | 89.0 ns |

</details>

### compat

[Benchmark](../../../modules/model/benches/compat.cpp) · [Correctness tests](../../../modules/model/tests/compat.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `MatchNamedConventions/1024` | CPU | 219.01 µs | 4.21 µs | 219.22 µs | 4,675,627 |
| `MatchNamedConventions/65536` | CPU | 53.115 ms | 1.256 ms | 53.116 ms | 1,233,841 |

<details>
<summary>Debug scenarios (5)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Compat.MissingOrMisspelledMeaningHasNoImplicitFallback` | 122.16 µs | 372.0 ns |
| `Compat.ExplainRevisionKernelsTypesAndShapeGaps` | 120.52 µs | 90.0 ns |
| `Compat.RequireActualSidecarEvidence` | 123.70 µs | 2.48 µs |
| `Compat.PointFieldOrderCameraOrderUnitsAndMissingCalibrationStayDistinct` | 43.65 µs | 120.0 ns |
| `Compat.SingleConventionRetainsIdentityAndMetadataValidation` | 19.49 µs | 461.0 ns |

</details>

### cuda

[Benchmark](../../../modules/model/benches/cuda.cpp) · [Correctness tests](../../../modules/model/tests/cuda.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ResidentAffine/65536/real_time` | WALL | 46.51 µs | 186.1 ns | 46.51 µs | 1,409,156,658 |
| `ResidentAffine/1048576/real_time` | WALL | 508.66 µs | 7.48 µs | 508.66 µs | 2,061,448,560 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `ResidentCuda.ChainRowViewsAndKeepIntermediatesOnDevice` | 15.962 ms | 688.05 µs |
| `ResidentCuda.RejectInvalidBindingsBeforeDispatch` | 14.761 ms | 464.35 µs |

</details>

### graph

[Benchmark](../../../modules/model/benches/graph.cpp) · [Correctness tests](../../../modules/model/tests/graph.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ParseGraph/1` | CPU | 3.040 ms | 102.21 µs | 3.041 ms | 574,279 |
| `ParseGraph/32` | CPU | 108.561 ms | 6.260 ms | 108.561 ms | 514,661 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Graph.OfflineInterfaceAndOrderedProducers` | 99.89 µs | 200.0 ns |
| `Graph.MissingSidecarIsNotOpenedDuringInspection` | 112.95 µs | 2.13 µs |
| `Graph.MalformedTopologyAndResourceLimits` | 148.10 µs | 1.86 µs |

</details>

### inspect

[Benchmark](../../../modules/model/benches/inspect.cpp) · [Correctness tests](../../../modules/model/tests/inspect.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `InspectPreparedGraph/1` | CPU | 103.72 µs | 9.16 µs | 103.72 µs | 16,833,684 |
| `InspectPreparedGraph/256` | CPU | 26.247 ms | 734.17 µs | 26.248 ms | 17,029,542 |

<details>
<summary>Debug scenarios (6)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Inspect.LogicalBytesExcludeRuntimeOverhead` | 191.37 µs | 4.69 µs |
| `Inspect.PerAxisEvidenceRemainsUnknownWhenBudgetIsExhausted` | 209.49 µs | 6.13 µs |
| `Inspect.DataDependentOutputRemainsUnresolved` | 96.76 µs | 5.16 µs |
| `Inspect.SharedRangesResolveOnceWithoutChangingDeclarations` | 77.92 µs | 81.0 ns |
| `Inspect.CombinedReportPreservesDynamicPortEvidenceAndCancellation` | 144.75 µs | 6.17 µs |
| `Inspect.MatrixProductCapturesAllThreeScalePairs` | 298.43 µs | 10.30 µs |

</details>

### meta

[Benchmark](../../../modules/model/benches/meta.cpp) · [Correctness tests](../../../modules/model/tests/meta.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `SnapshotArtifacts/64` | CPU | 8.779 ms | 367.74 µs | 8.778 ms | 1,562,581,113 |
| `SnapshotArtifacts/512` | CPU | 69.615 ms | 1.378 ms | 69.631 ms | 1,576,446,053 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Meta.SnapshotHashesOnlyTheBoundedWindow` | 26.30 µs | 350.0 ns |
| `Meta.SharedSidecarSlicesAndWholeFileChecksum` | 61.45 µs | 340.0 ns |
| `Meta.RejectAbsoluteLocationsTraversalAndInvalidRanges` | 81.16 µs | 592.0 ns |

</details>

### run

[Benchmark](../../../modules/model/benches/run.cpp) · [Correctness tests](../../../modules/model/tests/run.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `RunCpu/65536/real_time` | WALL | 4.090 ms | 340.77 µs | 4.090 ms | 16,023,316 |
| `RunCpu/1048576/real_time` | WALL | 64.958 ms | 2.271 ms | 64.958 ms | 16,142,427 |

<details>
<summary>Debug scenarios (7)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Run.ResolveOutputsBeforeFillingTheBoundInput` | 840.07 µs | 109.55 µs |
| `Run.ExplicitOutputOrderAndMixedOwnershipSurviveAnotherCall` | 913.20 µs | 15.03 µs |
| `Run.NonzeroRequiresAConcreteCapacityBeforeInvocation` | 780.91 µs | 15.08 µs |
| `Run.ZeroMatchesCanProduceAnEmptyIndexTensor` | 647.65 µs | 64.33 µs |
| `Run.RealPerAxisQuantizationSaturatesAndRoundsTiesToEven` | 516.86 µs | 28.73 µs |
| `Run.BackendFailureCannotPublishAPartialResult` | 179.51 µs | 2.15 µs |
| `Run.SlidingWindowsPreserveResultsAndRejectInvalidStorage` | 762.89 µs | 51.09 µs |

</details>

### run_cuda

[Benchmark](../../../modules/model/benches/run_cuda.cpp) · [Correctness tests](../../../modules/model/tests/run_cuda.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `RunCuda/65536/real_time` | WALL | 416.19 µs | 18.60 µs | 416.19 µs | 157,466,930 |
| `RunCuda/1048576/real_time` | WALL | 4.156 ms | 10.89 µs | 4.156 ms | 252,281,527 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `CudaInference.SpatialConvolutionMatchesCpuAndHandComputedValues` | 17.955 ms | 816.41 µs |
| `CudaInference.HalfPrecisionConvolutionUsesBinary16Storage` | 18.778 ms | 180.51 µs |
| `CudaInference.PerAxisQuantizationRoundsAndSaturates` | 17.033 ms | 406.46 µs |
| `CudaInference.DynamicOutputUsesExplicitCallerCapacity` | 17.342 ms | 329.04 µs |

</details>

### session

[Benchmark](../../../modules/model/benches/session.cpp) · [Correctness tests](../../../modules/model/tests/session.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ReuseCpuSession/1024/real_time` | WALL | 7.506 ms | 100.97 µs | 7.506 ms | 136,419 |
| `ReuseCpuSession/32768/real_time` | WALL | 232.823 ms | 8.940 ms | 232.823 ms | 140,742 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Session.CompileOnceSeparateWarmupAndRejectReentry` | 138.06 µs | 2.27 µs |
| `Session.FailureAndCancellationReleaseTheWorker` | 149.01 µs | 912.0 ns |

</details>

### signature

[Benchmark](../../../modules/model/benches/signature.cpp) · [Correctness tests](../../../modules/model/tests/signature.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `BindPortShapes/64` | CPU | 13.46 µs | 171.7 ns | 13.46 µs | 4,755,161 |
| `BindPortShapes/4096` | CPU | 844.29 µs | 35.44 µs | 844.23 µs | 4,851,409 |
| `BindPortShapes/65536` | CPU | 13.445 ms | 480.75 µs | 13.446 ms | 4,874,371 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Signature.SharedPointCountAndExplicitFrame` | 41.46 µs | 301.0 ns |
| `Signature.UnknownRankIsDifferentFromScalarAndZero` | 16.30 µs | 20.0 ns |
| `Signature.RejectAmbiguousOrImpossibleInterfaces` | 80.49 µs | 180.0 ns |
| `Signature.IntersectionsAreOwnedAndLookupsSurviveCopy` | 26.26 µs | 99.0 ns |

</details>

[All reports](../README.md) · [Reproduce locally](../../../benches/README.md)

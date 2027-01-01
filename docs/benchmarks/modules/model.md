# model · modules

<!-- current:start -->
[Current suite](../README.md#current-suite) · [Measurement method](../README.md#current-method)

## Current run

**15 file pairs · 34 kernel cases · 52 scenarios**. Open a file to see its results. CUDA marks cases taken from the GPU-enabled build.

<details>
<summary>backend.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../modules/model/benches/backend.cpp) · [Tests](../../../modules/model/tests/backend.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ExecuteCpuKernel/65536/real_time` | wall | 2.693 ms | 280.241 µs | 2.693 ms | 24,338,101.7 |
| `ExecuteCpuKernel/1048576/real_time` | wall | 45.746 ms | 1.435 ms | 45.746 ms | 22,921,575.8 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Backend.ValidateBeforeCallingCompiler` | 228.081 µs | 32.682 µs |
| `Backend.CpuConsumesInlineAndExplicitExternalWeights` | 1.270 ms | 133.982 µs |

</details>

<details>
<summary>backend_cpu.cpp · 2 kernels · 1 scenarios</summary>

[Benchmark](../../../modules/model/benches/backend_cpu.cpp) · [Tests](../../../modules/model/tests/backend_cpu.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ProbeAbsentAccelerator/65536` | cpu | 1.326 ms | 4.457 µs | 1.326 ms | 49,429,916.6 |
| `ProbeAbsentAccelerator/524288` | cpu | 10.040 ms | 422.424 µs | 10.040 ms | 52,221,717.4 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `CpuOnly.CudaSelectionIsUnavailableWithoutAProvider` | 3.717 µs | 40.000 ns |

</details>

<details>
<summary>backend_cuda.cpp · 2 kernels · 3 scenarios · CUDA</summary>

[Benchmark](../../../modules/model/benches/backend_cuda.cpp) · [Tests](../../../modules/model/tests/backend_cuda.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ExecuteCudaKernel/65536/real_time` | wall | 354.695 µs | 26.587 µs | 354.695 µs | 184,767,357.2 |
| `ExecuteCudaKernel/1048576/real_time` | wall | 3.699 ms | 25.859 µs | 3.699 ms | 283,511,189.3 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `CudaBackend.RejectInvalidConfiguration` | 1.644 ms | 23.063 µs |
| `CudaBackend.CompileVerifiedExternalWeightsAndReuseWorker` | 12.834 ms | 71.444 µs |
| `CudaBackend.CpuOnlyScalerCannotFallBackSilently` | 15.761 ms | 86.693 µs |

</details>

<details>
<summary>batch.cpp · 2 kernels · 4 scenarios</summary>

[Benchmark](../../../modules/model/benches/batch.cpp) · [Tests](../../../modules/model/tests/batch.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `BatchCpu/262147/8/real_time` | wall | 180.613 ms | 1.513 ms | 180.613 ms | 1,451,432.6 |
| `BatchCpu/1048579/4096/real_time` | wall | 40.937 ms | 1.790 ms | 40.937 ms | 25,614,188.6 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Batch.FiveRowsUseThreeRealCallsAndASharedBias` | 984.368 µs | 20.057 µs |
| `Batch.ZeroCopyRowWindowsAndCancellationAtDelivery` | 269.789 µs | 4.258 µs |
| `Batch.RejectUnalignedIdentityBeforeDispatchAndPropagateSinkFailure` | 870.222 µs | 1.494 µs |
| `Batch.ReusesFullWindowsAndValidatesTailBeforeDelivery` | 43.473 ms | 855.805 µs |

</details>

<details>
<summary>batch_cuda.cpp · 2 kernels · 1 scenarios · CUDA</summary>

[Benchmark](../../../modules/model/benches/batch_cuda.cpp) · [Tests](../../../modules/model/tests/batch_cuda.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `BatchCuda/65539/128/real_time` | wall | 25.300 ms | 1.022 ms | 25.300 ms | 2,590,473.0 |
| `BatchCuda/1048579/4096/real_time` | wall | 16.908 ms | 1.205 ms | 16.908 ms | 62,015,255.9 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `CudaBatch.BoundRowsBeforeRunningAndMatchCpuById` | 20.716 ms | 117.262 µs |

</details>

<details>
<summary>bind.cpp · 4 kernels · 5 scenarios</summary>

[Benchmark](../../../modules/model/benches/bind.cpp) · [Tests](../../../modules/model/tests/bind.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `PrepareRequests<false>/65536/1` | cpu | 16.082 ms | 292.290 µs | 16.081 ms | 4,075,210.3 |
| `PrepareRequests<false>/4096/32` | cpu | 22.009 ms | 1.775 ms | 22.009 ms | 186,102.7 |
| `PrepareRequests<true>/65536/1` | cpu | 25.452 ms | 1.766 ms | 25.455 ms | 2,574,876.0 |
| `PrepareRequests<true>/4096/32` | cpu | 22.792 ms | 923.206 µs | 22.791 ms | 179,713.0 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Bind.ReorderViewsAndPlanOnlyRequestedStorage` | 74.180 µs | 4.208 µs |
| `Bind.NestedReadsAndOverlappingWriters` | 82.746 µs | 4.820 µs |
| `Bind.RejectImplicitPackingAndUnresolvedDimensions` | 54.052 µs | 5.370 µs |
| `Bind.LaterExplicitShapeResolvesEarlierOutputAndExactBudget` | 43.211 µs | 831.000 ns |
| `Bind.ReadOnlyFastPathStillRejectsUnalignedInputs` | 14.467 µs | 250.000 ns |

</details>

<details>
<summary>compat.cpp · 2 kernels · 5 scenarios</summary>

[Benchmark](../../../modules/model/benches/compat.cpp) · [Tests](../../../modules/model/tests/compat.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `MatchNamedConventions/1024` | cpu | 155.095 µs | 6.159 µs | 155.082 µs | 6,602,411.2 |
| `MatchNamedConventions/65536` | cpu | 34.802 ms | 7.163 ms | 34.801 ms | 1,883,088.6 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Compat.MissingOrMisspelledMeaningHasNoImplicitFallback` | 166.744 µs | 13.435 µs |
| `Compat.ExplainRevisionKernelsTypesAndShapeGaps` | 129.645 µs | 3.988 µs |
| `Compat.RequireActualSidecarEvidence` | 160.664 µs | 16.831 µs |
| `Compat.PointFieldOrderCameraOrderUnitsAndMissingCalibrationStayDistinct` | 50.766 µs | 6.362 µs |
| `Compat.SingleConventionRetainsIdentityAndMetadataValidation` | 23.365 µs | 4.549 µs |

</details>

<details>
<summary>cuda.cpp · 3 kernels · 2 scenarios · CUDA</summary>

[Benchmark](../../../modules/model/benches/cuda.cpp) · [Tests](../../../modules/model/tests/cuda.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `BorrowDeviceInput/16777216/real_time` | wall | 1.090 µs | 60.727 ns | 1.090 µs | 917,374.8 |
| `ResidentAffine/65536/real_time` | wall | 41.895 µs | 1.227 µs | 41.895 µs | 1,564,285,786.5 |
| `ResidentAffine/1048576/real_time` | wall | 483.830 µs | 736.497 ns | 483.830 µs | 2,167,240,176.1 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `ResidentCuda.ChainRowViewsAndKeepIntermediatesOnDevice` | 15.887 ms | 22.353 µs |
| `ResidentCuda.RejectInvalidBindingsBeforeDispatch` | 15.063 ms | 503.921 µs |

</details>

<details>
<summary>graph.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../modules/model/benches/graph.cpp) · [Tests](../../../modules/model/tests/graph.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ParseGraph/1` | cpu | 5.217 µs | 284.723 ns | 5.217 µs | 575,042.9 |
| `ParseGraph/32` | cpu | 167.479 µs | 8.230 µs | 167.461 µs | 573,207.7 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Graph.OfflineInterfaceAndOrderedProducers` | 83.748 µs | 2.314 µs |
| `Graph.MissingSidecarIsNotOpenedDuringInspection` | 89.659 µs | 811.000 ns |
| `Graph.MalformedTopologyAndResourceLimits` | 130.567 µs | 530.000 ns |

</details>

<details>
<summary>inspect.cpp · 2 kernels · 6 scenarios</summary>

[Benchmark](../../../modules/model/benches/inspect.cpp) · [Tests](../../../modules/model/tests/inspect.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `InspectPreparedGraph/1` | cpu | 470.883 ns | 10.082 ns | 470.829 ns | 6,371,009.0 |
| `InspectPreparedGraph/256` | cpu | 117.809 µs | 1.866 µs | 117.803 µs | 6,519,003.7 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Inspect.LogicalBytesExcludeRuntimeOverhead` | 175.461 µs | 5.581 µs |
| `Inspect.PerAxisEvidenceRemainsUnknownWhenBudgetIsExhausted` | 192.764 µs | 7.203 µs |
| `Inspect.DataDependentOutputRemainsUnresolved` | 90.761 µs | 1.522 µs |
| `Inspect.SharedRangesResolveOnceWithoutChangingDeclarations` | 71.746 µs | 4.279 µs |
| `Inspect.CombinedReportPreservesDynamicPortEvidenceAndCancellation` | 135.726 µs | 7.003 µs |
| `Inspect.MatrixProductCapturesAllThreeScalePairs` | 280.690 µs | 26.270 µs |

</details>

<details>
<summary>meta.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../modules/model/benches/meta.cpp) · [Tests](../../../modules/model/tests/meta.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `SnapshotArtifacts/64` | cpu | 55.526 µs | 1.247 µs | 55.521 µs | 287,002,985.7 |
| `SnapshotArtifacts/512` | cpu | 427.490 µs | 15.923 µs | 427.455 µs | 298,224,519.9 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Meta.SnapshotHashesOnlyTheBoundedWindow` | 27.942 µs | 2.816 µs |
| `Meta.SharedSidecarSlicesAndWholeFileChecksum` | 51.527 µs | 3.456 µs |
| `Meta.RejectAbsoluteLocationsTraversalAndInvalidRanges` | 62.388 µs | 481.000 ns |

</details>

<details>
<summary>run.cpp · 2 kernels · 7 scenarios</summary>

[Benchmark](../../../modules/model/benches/run.cpp) · [Tests](../../../modules/model/tests/run.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `RunCpu/65536/real_time` | wall | 2.663 ms | 61.557 µs | 2.663 ms | 24,610,132.4 |
| `RunCpu/1048576/real_time` | wall | 48.116 ms | 881.784 µs | 48.116 ms | 21,792,814.0 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Run.ResolveOutputsBeforeFillingTheBoundInput` | 737.001 µs | 69.962 µs |
| `Run.ExplicitOutputOrderAndMixedOwnershipSurviveAnotherCall` | 781.956 µs | 86.643 µs |
| `Run.NonzeroRequiresAConcreteCapacityBeforeInvocation` | 645.999 µs | 129.474 µs |
| `Run.ZeroMatchesCanProduceAnEmptyIndexTensor` | 486.448 µs | 104.908 µs |
| `Run.RealPerAxisQuantizationSaturatesAndRoundsTiesToEven` | 482.932 µs | 21.441 µs |
| `Run.BackendFailureCannotPublishAPartialResult` | 172.245 µs | 4.528 µs |
| `Run.SlidingWindowsPreserveResultsAndRejectInvalidStorage` | 659.214 µs | 8.135 µs |

</details>

<details>
<summary>run_cuda.cpp · 2 kernels · 4 scenarios · CUDA</summary>

[Benchmark](../../../modules/model/benches/run_cuda.cpp) · [Tests](../../../modules/model/tests/run_cuda.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `RunCuda/65536/real_time` | wall | 411.635 µs | 51.899 µs | 411.635 µs | 159,209,196.7 |
| `RunCuda/1048576/real_time` | wall | 4.127 ms | 65.699 µs | 4.127 ms | 254,105,930.7 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `CudaInference.SpatialConvolutionMatchesCpuAndHandComputedValues` | 14.042 ms | 259.139 µs |
| `CudaInference.HalfPrecisionConvolutionUsesBinary16Storage` | 14.589 ms | 185.521 µs |
| `CudaInference.PerAxisQuantizationRoundsAndSaturates` | 12.661 ms | 12.213 µs |
| `CudaInference.DynamicOutputUsesExplicitCallerCapacity` | 13.224 ms | 183.376 µs |

</details>

<details>
<summary>session.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../modules/model/benches/session.cpp) · [Tests](../../../modules/model/tests/session.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ReuseCpuSession/1024/real_time` | wall | 5.257 ms | 306.014 µs | 5.257 ms | 194,785.3 |
| `ReuseCpuSession/32768/real_time` | wall | 162.128 ms | 3.139 ms | 162.128 ms | 202,112.5 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Session.CompileOnceSeparateWarmupAndRejectReentry` | 170.893 µs | 15.209 µs |
| `Session.FailureAndCancellationReleaseTheWorker` | 182.194 µs | 170.000 ns |

</details>

<details>
<summary>signature.cpp · 3 kernels · 4 scenarios</summary>

[Benchmark](../../../modules/model/benches/signature.cpp) · [Tests](../../../modules/model/tests/signature.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `BindPortShapes/64` | cpu | 8.865 µs | 394.054 ns | 8.864 µs | 7,219,200.5 |
| `BindPortShapes/4096` | cpu | 574.415 µs | 39.381 µs | 574.373 µs | 7,130,734.3 |
| `BindPortShapes/65536` | cpu | 9.176 ms | 1.303 ms | 9.176 ms | 7,141,988.0 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Signature.SharedPointCountAndExplicitFrame` | 31.530 µs | 341.000 ns |
| `Signature.UnknownRankIsDifferentFromScalarAndZero` | 12.173 µs | 120.000 ns |
| `Signature.RejectAmbiguousOrImpossibleInterfaces` | 61.085 µs | 120.000 ns |
| `Signature.IntersectionsAreOwnedAndLookupsSurviveCopy` | 21.831 µs | 0.000 ns |

</details>

## Earlier measurements
<!-- current:end -->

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
CPU                  ████████████████████████    40.699 ms
CUDA                 ██                           4.087 ms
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
| `ExecuteCpuKernel/65536/real_time` | WALL | 2.592 ms | 193.49 µs | 2.592 ms | 25,283,310 |
| `ExecuteCpuKernel/1048576/real_time` | WALL | 45.435 ms | 1.869 ms | 45.435 ms | 23,078,395 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Backend.ValidateBeforeCallingCompiler` | 296.28 µs | 63.44 µs |
| `Backend.CpuConsumesInlineAndExplicitExternalWeights` | 2.154 ms | 219.71 µs |

</details>

### backend_cpu

[Benchmark](../../../modules/model/benches/backend_cpu.cpp) · [Correctness tests](../../../modules/model/tests/backend_cpu.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ProbeAbsentAccelerator/65536` | CPU | 1.258 ms | 39.47 µs | 1.258 ms | 52,094,975 |
| `ProbeAbsentAccelerator/524288` | CPU | 9.835 ms | 285.16 µs | 9.842 ms | 53,308,172 |

<details>
<summary>Debug scenarios (1)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `CpuOnly.CudaSelectionIsUnavailableWithoutAProvider` | 5.24 µs | 721.0 ns |

</details>

### backend_cuda

[Benchmark](../../../modules/model/benches/backend_cuda.cpp) · [Correctness tests](../../../modules/model/tests/backend_cuda.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ExecuteCudaKernel/65536/real_time` | WALL | 364.45 µs | 16.23 µs | 364.45 µs | 179,819,523 |
| `ExecuteCudaKernel/1048576/real_time` | WALL | 3.725 ms | 29.83 µs | 3.725 ms | 281,509,004 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `CudaBackend.RejectInvalidConfiguration` | 1.815 ms | 27.67 µs |
| `CudaBackend.CompileVerifiedExternalWeightsAndReuseWorker` | 15.622 ms | 1.756 ms |
| `CudaBackend.CpuOnlyScalerCannotFallBackSilently` | 8.107 ms | 261.17 µs |

</details>

### batch

[Benchmark](../../../modules/model/benches/batch.cpp) · [Correctness tests](../../../modules/model/tests/batch.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `BatchCpu/262147/8/real_time` | WALL | 179.225 ms | 2.419 ms | 179.225 ms | 1,462,667 |
| `BatchCpu/1048579/4096/real_time` | WALL | 40.058 ms | 691.02 µs | 40.058 ms | 26,176,291 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Batch.FiveRowsUseThreeRealCallsAndASharedBias` | 1.021 ms | 128.46 µs |
| `Batch.ZeroCopyRowWindowsAndCancellationAtDelivery` | 288.77 µs | 7.87 µs |
| `Batch.RejectUnalignedIdentityBeforeDispatchAndPropagateSinkFailure` | 912.09 µs | 42.23 µs |
| `Batch.ReusesFullWindowsAndValidatesTailBeforeDelivery` | 53.884 ms | 1.077 ms |

</details>

### batch_cuda

[Benchmark](../../../modules/model/benches/batch_cuda.cpp) · [Correctness tests](../../../modules/model/tests/batch_cuda.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `BatchCuda/65539/128/real_time` | WALL | 26.627 ms | 1.332 ms | 26.627 ms | 2,461,350 |
| `BatchCuda/1048579/4096/real_time` | WALL | 17.421 ms | 736.92 µs | 17.421 ms | 60,191,232 |

<details>
<summary>Debug scenarios (1)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `CudaBatch.BoundRowsBeforeRunningAndMatchCpuById` | 20.715 ms | 956.46 µs |

</details>

### bind

[Benchmark](../../../modules/model/benches/bind.cpp) · [Correctness tests](../../../modules/model/tests/bind.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `PrepareRequests<false>/65536/1` | CPU | 16.212 ms | 991.03 µs | 16.211 ms | 4,042,416 |
| `PrepareRequests<false>/4096/32` | CPU | 21.863 ms | 780.43 µs | 21.863 ms | 187,350 |
| `PrepareRequests<true>/65536/1` | CPU | 23.138 ms | 386.27 µs | 23.148 ms | 2,832,422 |
| `PrepareRequests<true>/4096/32` | CPU | 21.722 ms | 1.104 ms | 21.722 ms | 188,565 |

<details>
<summary>Debug scenarios (5)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Bind.ReorderViewsAndPlanOnlyRequestedStorage` | 55.55 µs | 1.33 µs |
| `Bind.NestedReadsAndOverlappingWriters` | 63.08 µs | 831.0 ns |
| `Bind.RejectImplicitPackingAndUnresolvedDimensions` | 49.13 µs | 281.0 ns |
| `Bind.LaterExplicitShapeResolvesEarlierOutputAndExactBudget` | 42.51 µs | 11.0 ns |
| `Bind.ReadOnlyFastPathStillRejectsUnalignedInputs` | 14.14 µs | 111.0 ns |

</details>

### compat

[Benchmark](../../../modules/model/benches/compat.cpp) · [Correctness tests](../../../modules/model/tests/compat.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `MatchNamedConventions/1024` | CPU | 155.72 µs | 10.67 µs | 155.71 µs | 6,576,092 |
| `MatchNamedConventions/65536` | CPU | 36.172 ms | 4.724 ms | 36.173 ms | 1,811,804 |

<details>
<summary>Debug scenarios (5)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Compat.MissingOrMisspelledMeaningHasNoImplicitFallback` | 134.05 µs | 4.89 µs |
| `Compat.ExplainRevisionKernelsTypesAndShapeGaps` | 116.76 µs | 2.94 µs |
| `Compat.RequireActualSidecarEvidence` | 117.47 µs | 1.59 µs |
| `Compat.PointFieldOrderCameraOrderUnitsAndMissingCalibrationStayDistinct` | 43.56 µs | 1.80 µs |
| `Compat.SingleConventionRetainsIdentityAndMetadataValidation` | 19.04 µs | 1.20 µs |

</details>

### cuda

[Benchmark](../../../modules/model/benches/cuda.cpp) · [Correctness tests](../../../modules/model/tests/cuda.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ResidentAffine/65536/real_time` | WALL | 41.65 µs | 357.9 ns | 41.65 µs | 1,573,364,107 |
| `ResidentAffine/1048576/real_time` | WALL | 485.85 µs | 4.56 µs | 485.85 µs | 2,158,220,761 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `ResidentCuda.ChainRowViewsAndKeepIntermediatesOnDevice` | 15.173 ms | 2.81 µs |
| `ResidentCuda.RejectInvalidBindingsBeforeDispatch` | 14.161 ms | 1.159 ms |

</details>

### graph

[Benchmark](../../../modules/model/benches/graph.cpp) · [Correctness tests](../../../modules/model/tests/graph.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ParseGraph/1` | CPU | 2.076 ms | 193.72 µs | 2.078 ms | 841,061 |
| `ParseGraph/32` | CPU | 61.802 ms | 2.976 ms | 61.802 ms | 904,048 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Graph.OfflineInterfaceAndOrderedProducers` | 121.05 µs | 22.85 µs |
| `Graph.MissingSidecarIsNotOpenedDuringInspection` | 112.52 µs | 3.97 µs |
| `Graph.MalformedTopologyAndResourceLimits` | 160.32 µs | 17.51 µs |

</details>

### inspect

[Benchmark](../../../modules/model/benches/inspect.cpp) · [Correctness tests](../../../modules/model/tests/inspect.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `InspectPreparedGraph/1` | CPU | 65.74 µs | 2.28 µs | 65.75 µs | 26,557,248 |
| `InspectPreparedGraph/256` | CPU | 17.517 ms | 676.22 µs | 17.518 ms | 25,516,681 |

<details>
<summary>Debug scenarios (6)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Inspect.LogicalBytesExcludeRuntimeOverhead` | 153.28 µs | 6.87 µs |
| `Inspect.PerAxisEvidenceRemainsUnknownWhenBudgetIsExhausted` | 196.55 µs | 1.40 µs |
| `Inspect.DataDependentOutputRemainsUnresolved` | 91.43 µs | 10.27 µs |
| `Inspect.SharedRangesResolveOnceWithoutChangingDeclarations` | 63.68 µs | 1.87 µs |
| `Inspect.CombinedReportPreservesDynamicPortEvidenceAndCancellation` | 119.58 µs | 1.82 µs |
| `Inspect.MatrixProductCapturesAllThreeScalePairs` | 227.93 µs | 99.0 ns |

</details>

### meta

[Benchmark](../../../modules/model/benches/meta.cpp) · [Correctness tests](../../../modules/model/tests/meta.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `SnapshotArtifacts/64` | CPU | 8.214 ms | 117.67 µs | 8.214 ms | 1,670,085,155 |
| `SnapshotArtifacts/512` | CPU | 65.504 ms | 1.059 ms | 65.519 ms | 1,675,372,193 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Meta.SnapshotHashesOnlyTheBoundedWindow` | 27.37 µs | 3.55 µs |
| `Meta.SharedSidecarSlicesAndWholeFileChecksum` | 66.28 µs | 9.17 µs |
| `Meta.RejectAbsoluteLocationsTraversalAndInvalidRanges` | 79.21 µs | 10.09 µs |

</details>

### run

[Benchmark](../../../modules/model/benches/run.cpp) · [Correctness tests](../../../modules/model/tests/run.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `RunCpu/65536/real_time` | WALL | 2.361 ms | 64.57 µs | 2.361 ms | 27,754,861 |
| `RunCpu/1048576/real_time` | WALL | 40.699 ms | 1.155 ms | 40.699 ms | 25,764,317 |

<details>
<summary>Debug scenarios (7)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Run.ResolveOutputsBeforeFillingTheBoundInput` | 1.271 ms | 11.97 µs |
| `Run.ExplicitOutputOrderAndMixedOwnershipSurviveAnotherCall` | 1.375 ms | 130.98 µs |
| `Run.NonzeroRequiresAConcreteCapacityBeforeInvocation` | 979.18 µs | 210.81 µs |
| `Run.ZeroMatchesCanProduceAnEmptyIndexTensor` | 1.037 ms | 325.03 µs |
| `Run.RealPerAxisQuantizationSaturatesAndRoundsTiesToEven` | 1.039 ms | 83.97 µs |
| `Run.BackendFailureCannotPublishAPartialResult` | 238.47 µs | 5.14 µs |
| `Run.SlidingWindowsPreserveResultsAndRejectInvalidStorage` | 1.001 ms | 50.27 µs |

</details>

### run_cuda

[Benchmark](../../../modules/model/benches/run_cuda.cpp) · [Correctness tests](../../../modules/model/tests/run_cuda.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `RunCuda/65536/real_time` | WALL | 390.11 µs | 3.91 µs | 390.11 µs | 167,992,761 |
| `RunCuda/1048576/real_time` | WALL | 4.087 ms | 35.56 µs | 4.087 ms | 256,563,786 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `CudaInference.SpatialConvolutionMatchesCpuAndHandComputedValues` | 15.377 ms | 445.36 µs |
| `CudaInference.HalfPrecisionConvolutionUsesBinary16Storage` | 15.035 ms | 1.246 ms |
| `CudaInference.PerAxisQuantizationRoundsAndSaturates` | 14.124 ms | 96.92 µs |
| `CudaInference.DynamicOutputUsesExplicitCallerCapacity` | 13.830 ms | 348.39 µs |

</details>

### session

[Benchmark](../../../modules/model/benches/session.cpp) · [Correctness tests](../../../modules/model/tests/session.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ReuseCpuSession/1024/real_time` | WALL | 4.862 ms | 163.04 µs | 4.862 ms | 210,616 |
| `ReuseCpuSession/32768/real_time` | WALL | 149.731 ms | 1.263 ms | 149.731 ms | 218,846 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Session.CompileOnceSeparateWarmupAndRejectReentry` | 130.49 µs | 2.94 µs |
| `Session.FailureAndCancellationReleaseTheWorker` | 141.40 µs | 2.79 µs |

</details>

### signature

[Benchmark](../../../modules/model/benches/signature.cpp) · [Correctness tests](../../../modules/model/tests/signature.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `BindPortShapes/64` | CPU | 7.36 µs | 114.4 ns | 7.36 µs | 8,695,689 |
| `BindPortShapes/4096` | CPU | 527.81 µs | 64.95 µs | 528.29 µs | 7,760,419 |
| `BindPortShapes/65536` | CPU | 7.806 ms | 398.04 µs | 7.806 ms | 8,395,464 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Signature.SharedPointCountAndExplicitFrame` | 52.43 µs | 1.05 µs |
| `Signature.UnknownRankIsDifferentFromScalarAndZero` | 20.62 µs | 431.0 ns |
| `Signature.RejectAmbiguousOrImpossibleInterfaces` | 91.31 µs | 1.45 µs |
| `Signature.IntersectionsAreOwnedAndLookupsSurviveCopy` | 28.35 µs | 40.0 ns |

</details>

[All reports](../README.md) · [Reproduce locally](../../../benches/README.md)

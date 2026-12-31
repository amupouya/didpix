# model · modules

<!-- current:start -->
[Current suite](../README.md#current-suite) · [Measurement method](../README.md#current-method)

## Current run

**15 file pairs · 33 kernel cases · 52 scenarios**. Open a file to see its results. CUDA marks cases taken from the GPU-enabled build.

<details>
<summary>backend.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../modules/model/benches/backend.cpp) · [Tests](../../../modules/model/tests/backend.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ExecuteCpuKernel/65536/real_time` | wall | 2.943 ms | 165.442 µs | 2.943 ms | 22,267,230.5 |
| `ExecuteCpuKernel/1048576/real_time` | wall | 51.583 ms | 1.725 ms | 51.583 ms | 20,327,826.4 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Backend.ValidateBeforeCallingCompiler` | 402.970 µs | 3.817 µs |
| `Backend.CpuConsumesInlineAndExplicitExternalWeights` | 2.588 ms | 5.280 µs |

</details>

<details>
<summary>backend_cpu.cpp · 2 kernels · 1 scenarios</summary>

[Benchmark](../../../modules/model/benches/backend_cpu.cpp) · [Tests](../../../modules/model/tests/backend_cpu.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ProbeAbsentAccelerator/65536` | cpu | 1.414 ms | 92.324 µs | 1.414 ms | 46,339,302.8 |
| `ProbeAbsentAccelerator/524288` | cpu | 11.696 ms | 580.126 µs | 11.697 ms | 44,825,598.5 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `CpuOnly.CudaSelectionIsUnavailableWithoutAProvider` | 5.821 µs | 40.000 ns |

</details>

<details>
<summary>backend_cuda.cpp · 2 kernels · 3 scenarios · CUDA</summary>

[Benchmark](../../../modules/model/benches/backend_cuda.cpp) · [Tests](../../../modules/model/tests/backend_cuda.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ExecuteCudaKernel/65536/real_time` | wall | 367.896 µs | 6.270 µs | 367.896 µs | 178,137,530.8 |
| `ExecuteCudaKernel/1048576/real_time` | wall | 6.477 ms | 802.427 µs | 6.477 ms | 161,884,092.4 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `CudaBackend.RejectInvalidConfiguration` | 5.978 ms | 133.743 µs |
| `CudaBackend.CompileVerifiedExternalWeightsAndReuseWorker` | 43.623 ms | 1.654 ms |
| `CudaBackend.CpuOnlyScalerCannotFallBackSilently` | 42.704 ms | 4.190 ms |

</details>

<details>
<summary>batch.cpp · 2 kernels · 4 scenarios</summary>

[Benchmark](../../../modules/model/benches/batch.cpp) · [Tests](../../../modules/model/tests/batch.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `BatchCpu/262147/8/real_time` | wall | 215.520 ms | 16.116 ms | 215.520 ms | 1,216,344.0 |
| `BatchCpu/1048579/4096/real_time` | wall | 51.118 ms | 11.122 ms | 51.118 ms | 20,512,886.0 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Batch.FiveRowsUseThreeRealCallsAndASharedBias` | 1.068 ms | 108.465 µs |
| `Batch.ZeroCopyRowWindowsAndCancellationAtDelivery` | 307.760 µs | 19.918 µs |
| `Batch.RejectUnalignedIdentityBeforeDispatchAndPropagateSinkFailure` | 908.585 µs | 56.586 µs |
| `Batch.ReusesFullWindowsAndValidatesTailBeforeDelivery` | 50.808 ms | 1.555 ms |

</details>

<details>
<summary>batch_cuda.cpp · 2 kernels · 1 scenarios · CUDA</summary>

[Benchmark](../../../modules/model/benches/batch_cuda.cpp) · [Tests](../../../modules/model/tests/batch_cuda.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `BatchCuda/65539/128/real_time` | wall | 53.145 ms | 5.486 ms | 53.145 ms | 1,233,216.9 |
| `BatchCuda/1048579/4096/real_time` | wall | 18.048 ms | 667.972 µs | 18.048 ms | 58,100,728.6 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `CudaBatch.BoundRowsBeforeRunningAndMatchCpuById` | 64.400 ms | 4.093 ms |

</details>

<details>
<summary>bind.cpp · 4 kernels · 5 scenarios</summary>

[Benchmark](../../../modules/model/benches/bind.cpp) · [Tests](../../../modules/model/tests/bind.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `PrepareRequests<false>/65536/1` | cpu | 18.178 ms | 2.378 ms | 18.369 ms | 3,605,178.6 |
| `PrepareRequests<false>/4096/32` | cpu | 22.924 ms | 1.297 ms | 23.142 ms | 178,679.5 |
| `PrepareRequests<true>/65536/1` | cpu | 26.947 ms | 2.562 ms | 27.169 ms | 2,432,077.6 |
| `PrepareRequests<true>/4096/32` | cpu | 25.447 ms | 2.699 ms | 25.727 ms | 160,959.1 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Bind.ReorderViewsAndPlanOnlyRequestedStorage` | 82.465 µs | 6.331 µs |
| `Bind.NestedReadsAndOverlappingWriters` | 86.373 µs | 5.530 µs |
| `Bind.RejectImplicitPackingAndUnresolvedDimensions` | 64.782 µs | 290.000 ns |
| `Bind.LaterExplicitShapeResolvesEarlierOutputAndExactBudget` | 57.659 µs | 2.424 µs |
| `Bind.ReadOnlyFastPathStillRejectsUnalignedInputs` | 19.897 µs | 321.000 ns |

</details>

<details>
<summary>compat.cpp · 2 kernels · 5 scenarios</summary>

[Benchmark](../../../modules/model/benches/compat.cpp) · [Tests](../../../modules/model/tests/compat.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `MatchNamedConventions/1024` | cpu | 184.202 µs | 15.310 µs | 186.768 µs | 5,559,123.9 |
| `MatchNamedConventions/65536` | cpu | 42.538 ms | 1.525 ms | 42.934 ms | 1,540,655.4 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Compat.MissingOrMisspelledMeaningHasNoImplicitFallback` | 162.567 µs | 8.125 µs |
| `Compat.ExplainRevisionKernelsTypesAndShapeGaps` | 144.353 µs | 492.000 ns |
| `Compat.RequireActualSidecarEvidence` | 169.941 µs | 20.819 µs |
| `Compat.PointFieldOrderCameraOrderUnitsAndMissingCalibrationStayDistinct` | 53.281 µs | 1.153 µs |
| `Compat.SingleConventionRetainsIdentityAndMetadataValidation` | 32.571 µs | 521.000 ns |

</details>

<details>
<summary>cuda.cpp · 2 kernels · 2 scenarios · CUDA</summary>

[Benchmark](../../../modules/model/benches/cuda.cpp) · [Tests](../../../modules/model/tests/cuda.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ResidentAffine/65536/real_time` | wall | 95.380 µs | 8.661 µs | 95.380 µs | 687,107,288.4 |
| `ResidentAffine/1048576/real_time` | wall | 1.138 ms | 160.103 µs | 1.138 ms | 921,021,393.5 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `ResidentCuda.ChainRowViewsAndKeepIntermediatesOnDevice` | 51.287 ms | 8.037 ms |
| `ResidentCuda.RejectInvalidBindingsBeforeDispatch` | 40.496 ms | 5.038 ms |

</details>

<details>
<summary>graph.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../modules/model/benches/graph.cpp) · [Tests](../../../modules/model/tests/graph.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ParseGraph/1` | cpu | 5.440 µs | 205.708 ns | 5.440 µs | 551,443.9 |
| `ParseGraph/32` | cpu | 176.106 µs | 8.327 µs | 176.095 µs | 545,125.2 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Graph.OfflineInterfaceAndOrderedProducers` | 110.008 µs | 6.032 µs |
| `Graph.MissingSidecarIsNotOpenedDuringInspection` | 116.400 µs | 1.192 µs |
| `Graph.MalformedTopologyAndResourceLimits` | 152.939 µs | 1.673 µs |

</details>

<details>
<summary>inspect.cpp · 2 kernels · 6 scenarios</summary>

[Benchmark](../../../modules/model/benches/inspect.cpp) · [Tests](../../../modules/model/tests/inspect.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `InspectPreparedGraph/1` | cpu | 477.684 ns | 14.352 ns | 481.228 ns | 6,280,296.8 |
| `InspectPreparedGraph/256` | cpu | 129.193 µs | 5.352 µs | 129.184 µs | 5,944,576.7 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Inspect.LogicalBytesExcludeRuntimeOverhead` | 171.073 µs | 8.837 µs |
| `Inspect.PerAxisEvidenceRemainsUnknownWhenBudgetIsExhausted` | 183.266 µs | 240.000 ns |
| `Inspect.DataDependentOutputRemainsUnresolved` | 91.273 µs | 1.000 ns |
| `Inspect.SharedRangesResolveOnceWithoutChangingDeclarations` | 66.857 µs | 901.000 ns |
| `Inspect.CombinedReportPreservesDynamicPortEvidenceAndCancellation` | 128.252 µs | 230.000 ns |
| `Inspect.MatrixProductCapturesAllThreeScalePairs` | 241.476 µs | 391.000 ns |

</details>

<details>
<summary>meta.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../modules/model/benches/meta.cpp) · [Tests](../../../modules/model/tests/meta.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `SnapshotArtifacts/64` | cpu | 60.803 µs | 3.417 µs | 60.796 µs | 262,094,017.7 |
| `SnapshotArtifacts/512` | cpu | 480.169 µs | 24.456 µs | 480.131 µs | 265,506,422.0 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Meta.SnapshotHashesOnlyTheBoundedWindow` | 30.357 µs | 261.000 ns |
| `Meta.SharedSidecarSlicesAndWholeFileChecksum` | 72.577 µs | 8.005 µs |
| `Meta.RejectAbsoluteLocationsTraversalAndInvalidRanges` | 84.590 µs | 3.427 µs |

</details>

<details>
<summary>run.cpp · 2 kernels · 7 scenarios</summary>

[Benchmark](../../../modules/model/benches/run.cpp) · [Tests](../../../modules/model/tests/run.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `RunCpu/65536/real_time` | wall | 2.993 ms | 123.241 µs | 2.993 ms | 21,898,568.8 |
| `RunCpu/1048576/real_time` | wall | 48.379 ms | 3.295 ms | 48.379 ms | 21,674,420.1 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Run.ResolveOutputsBeforeFillingTheBoundInput` | 974.209 µs | 144.673 µs |
| `Run.ExplicitOutputOrderAndMixedOwnershipSurviveAnotherCall` | 1.036 ms | 67.006 µs |
| `Run.NonzeroRequiresAConcreteCapacityBeforeInvocation` | 748.743 µs | 52.038 µs |
| `Run.ZeroMatchesCanProduceAnEmptyIndexTensor` | 755.867 µs | 105.789 µs |
| `Run.RealPerAxisQuantizationSaturatesAndRoundsTiesToEven` | 877.396 µs | 72.808 µs |
| `Run.BackendFailureCannotPublishAPartialResult` | 286.521 µs | 10.950 µs |
| `Run.SlidingWindowsPreserveResultsAndRejectInvalidStorage` | 1.104 ms | 25.739 µs |

</details>

<details>
<summary>run_cuda.cpp · 2 kernels · 4 scenarios · CUDA</summary>

[Benchmark](../../../modules/model/benches/run_cuda.cpp) · [Tests](../../../modules/model/tests/run_cuda.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `RunCuda/65536/real_time` | wall | 915.982 µs | 130.629 µs | 915.982 µs | 71,547,248.3 |
| `RunCuda/1048576/real_time` | wall | 7.009 ms | 1.860 ms | 7.009 ms | 149,607,990.6 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `CudaInference.SpatialConvolutionMatchesCpuAndHandComputedValues` | 46.179 ms | 1.305 ms |
| `CudaInference.HalfPrecisionConvolutionUsesBinary16Storage` | 56.387 ms | 73.438 µs |
| `CudaInference.PerAxisQuantizationRoundsAndSaturates` | 31.724 ms | 3.762 ms |
| `CudaInference.DynamicOutputUsesExplicitCallerCapacity` | 29.481 ms | 13.782 ms |

</details>

<details>
<summary>session.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../modules/model/benches/session.cpp) · [Tests](../../../modules/model/tests/session.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ReuseCpuSession/1024/real_time` | wall | 6.444 ms | 1.162 ms | 6.444 ms | 158,906.2 |
| `ReuseCpuSession/32768/real_time` | wall | 170.808 ms | 3.991 ms | 170.808 ms | 191,840.7 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Session.CompileOnceSeparateWarmupAndRejectReentry` | 236.166 µs | 24.797 µs |
| `Session.FailureAndCancellationReleaseTheWorker` | 297.322 µs | 30.206 µs |

</details>

<details>
<summary>signature.cpp · 3 kernels · 4 scenarios</summary>

[Benchmark](../../../modules/model/benches/signature.cpp) · [Tests](../../../modules/model/tests/signature.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `BindPortShapes/64` | cpu | 9.548 µs | 514.692 ns | 9.547 µs | 6,702,850.6 |
| `BindPortShapes/4096` | cpu | 563.512 µs | 28.925 µs | 563.433 µs | 7,268,702.8 |
| `BindPortShapes/65536` | cpu | 11.115 ms | 1.075 ms | 11.162 ms | 5,896,332.6 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Signature.SharedPointCountAndExplicitFrame` | 38.944 µs | 742.000 ns |
| `Signature.UnknownRankIsDifferentFromScalarAndZero` | 15.038 µs | 29.000 ns |
| `Signature.RejectAmbiguousOrImpossibleInterfaces` | 70.653 µs | 341.000 ns |
| `Signature.IntersectionsAreOwnedAndLookupsSurviveCopy` | 24.276 µs | 151.000 ns |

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

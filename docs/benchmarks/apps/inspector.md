# inspector · workflows

<!-- current:start -->
[Current suite](../README.md#current-suite) · [Measurement method](../README.md#current-method)

## Current run

**13 file pairs · 28 kernel cases · 31 scenarios**. Open a file to see its results. CUDA marks cases taken from the GPU-enabled build.

<details>
<summary>adapter.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/inspector/benches/adapter.cpp) · [Tests](../../../apps/inspector/tests/adapter.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `MapOutputNames/1024` | cpu | 681.011 µs | 26.418 µs | 680.968 µs | 1,503,646.1 |
| `MapOutputNames/32768` | cpu | 39.012 ms | 2.592 ms | 39.013 ms | 839,946.8 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Adapter.MissingMeaningAndExplicitRawAreDifferent` | 119.776 µs | 1.362 µs |
| `Adapter.RejectDuplicateUnknownAndConflictingDeclarations` | 36.138 µs | 5.891 µs |

</details>

<details>
<summary>artifact.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/inspector/benches/artifact.cpp) · [Tests](../../../apps/inspector/tests/artifact.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `DecodeSnapshots/1` | cpu | 6.640 µs | 42.222 ns | 6.640 µs | 37,499,422.0 |
| `DecodeSnapshots/64` | cpu | 400.323 µs | 12.494 µs | 400.283 µs | 39,807,841.7 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Artifact.ReadMetadataWithoutExecutingOrMovingTheInputCursor` | 128.412 µs | 8.786 µs |
| `Artifact.RejectCorruptionAndExcessiveWork` | 176.133 µs | 8.467 µs |

</details>

<details>
<summary>compat.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/inspector/benches/compat.cpp) · [Tests](../../../apps/inspector/tests/compat.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `AssessRuntime/4096` | cpu | 2.510 ms | 59.013 µs | 2.510 ms | 1,631,901.6 |
| `AssessRuntime/32768` | cpu | 19.390 ms | 769.407 µs | 19.404 ms | 1,689,983.2 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Compat.CheckEveryRoleAndPinTheRequestedRuntime` | 156.345 µs | 521.000 ns |
| `Compat.FilesAndSpatialEvidenceGateReadiness` | 179.629 µs | 1.032 µs |

</details>

<details>
<summary>files.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/inspector/benches/files.cpp) · [Tests](../../../apps/inspector/tests/files.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `CheckSidecars/4096` | cpu | 441.821 µs | 22.133 µs | 452.468 µs | 9,270,730.3 |
| `CheckSidecars/65536` | cpu | 6.797 ms | 153.071 µs | 6.802 ms | 9,641,301.8 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Files.ReportMissingAndShortSidecarsByRequiredEnd` | 139.513 µs | 1.903 µs |
| `Files.AvailableIsDistinctFromChecksumVerified` | 306.979 µs | 16.892 µs |

</details>

<details>
<summary>graph.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/inspector/benches/graph.cpp) · [Tests](../../../apps/inspector/tests/graph.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `TraceOutput/1` | cpu | 404.811 ns | 12.577 ns | 404.769 ns | 7,410,873.5 |
| `TraceOutput/128` | cpu | 51.032 µs | 1.357 µs | 51.029 µs | 7,524,758.3 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Graph.FollowIntermediateAndDownstreamOperators` | 122.281 µs | 6.112 µs |
| `Graph.RootsUnknownValuesAndCancellation` | 123.703 µs | 5.440 µs |

</details>

<details>
<summary>memory.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/inspector/benches/memory.cpp) · [Tests](../../../apps/inspector/tests/memory.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `PlanWorkers/4096` | cpu | 118.727 µs | 1.342 µs | 118.830 µs | 34,499,244.6 |
| `PlanWorkers/262144` | cpu | 7.426 ms | 25.017 µs | 7.430 ms | 35,302,807.8 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Memory.DenseStorageAndSharedInitializerAssumptions` | 136.728 µs | 10.240 µs |
| `Memory.RejectOverflowAndZeroConcurrency` | 19.146 µs | 130.000 ns |

</details>

<details>
<summary>parity.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../apps/inspector/benches/parity.cpp) · [Tests](../../../apps/inspector/tests/parity.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `LocateLastMismatch/65536` | cpu | 714.121 µs | 2.980 µs | 714.096 µs | 91,771,529.0 |
| `LocateLastMismatch/2097152` | cpu | 23.065 ms | 274.877 µs | 23.065 ms | 90,921,620.4 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Parity.EarliestMeasuredMismatchUsesStageSpecificTolerance` | 38.112 µs | 2.765 µs |
| `Parity.MissingNamesAndDuplicatePortsCannotPass` | 47.519 µs | 3.005 µs |
| `Parity.DtypeChangeCanBeJudgedSeparatelyFromValues` | 25.799 µs | 2.224 µs |

</details>

<details>
<summary>ports.cpp · 3 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/inspector/benches/ports.cpp) · [Tests](../../../apps/inspector/tests/ports.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ResolvePorts/8` | cpu | 2.916 µs | 70.152 ns | 2.916 µs | 2,743,720.2 |
| `ResolvePorts/128` | cpu | 46.899 µs | 1.562 µs | 46.895 µs | 2,729,294.7 |
| `ResolvePorts/65536` | cpu | 23.906 ms | 851.371 µs | 23.906 ms | 2,741,382.7 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Ports.SharedSymbolBoundsAcrossDirections` | 69.571 µs | 4.098 µs |
| `Ports.ScalarUnknownAndEmptyAreDifferent` | 22.953 µs | 532.000 ns |

</details>

<details>
<summary>quant.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/inspector/benches/quant.cpp) · [Tests](../../../apps/inspector/tests/quant.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `CheckPerChannelScales/1024` | cpu | 212.149 µs | 13.601 µs | 212.134 µs | 308,914,551.7 |
| `CheckPerChannelScales/32768` | cpu | 6.806 ms | 179.527 µs | 6.879 ms | 308,126,236.8 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Quant.ActualPerAxisValuesAndClippedEvidence` | 172.526 µs | 551.000 ns |
| `Quant.InvalidScalesAndUnknownAxisRemainDistinct` | 10.029 µs | 221.000 ns |

</details>

<details>
<summary>report.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../apps/inspector/benches/report.cpp) · [Tests](../../../apps/inspector/tests/report.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `InspectOffline/1` | cpu | 958.915 ns | 71.198 ns | 970.235 ns | 3,128,536.2 |
| `InspectOffline/256` | cpu | 254.814 µs | 17.481 µs | 257.601 µs | 3,013,968.3 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Report.OfflineFindingsAndPrivateSummary` | 323.460 µs | 9.838 µs |
| `Report.ExplicitContractAndShapeAssumptions` | 193.154 µs | 16.340 µs |
| `Report.QuantizationBudgetAndCancellationAreVisible` | 180.391 µs | 6.662 µs |

</details>

<details>
<summary>spatial.cpp · 3 kernels · 4 scenarios</summary>

[Benchmark](../../../apps/inspector/benches/spatial.cpp) · [Tests](../../../apps/inspector/tests/spatial.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `InspectOneSensor/1` | cpu | 572.595 ns | 31.662 ns | 572.558 ns | 1,746,434.5 |
| `InspectOneSensor/512` | cpu | 587.475 ns | 45.355 ns | 587.426 ns | 1,702,199.2 |
| `InspectOneSensor/8192` | cpu | 563.636 ns | 2.813 ns | 563.682 ns | 1,774,194.7 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Spatial.DynamicCloudAndMissingCalibration` | 62.668 µs | 1.582 µs |
| `Spatial.CameraOrderAndUnclassifiedPointFields` | 36.469 µs | 1.754 µs |
| `Spatial.CalibrationShapeAndNumericTypeMustFitTheGraph` | 23.865 µs | 441.000 ns |
| `Spatial.InvalidAxesAreReportedOnceAndFieldNamesRemainChecked` | 49.063 µs | 311.000 ns |

</details>

<details>
<summary>trial.cpp · 2 kernels · 4 scenarios</summary>

[Benchmark](../../../apps/inspector/benches/trial.cpp) · [Tests](../../../apps/inspector/tests/trial.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `SampleCpuOutputs/4096/real_time` | wall | 411.184 µs | 10.423 µs | 411.184 µs | 9,961,479.5 |
| `SampleCpuOutputs/262144/real_time` | wall | 25.837 ms | 766.706 µs | 25.837 ms | 10,146,255.7 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Trial.ActualCpuOutputsAndBoundedPrefixes` | 883.317 µs | 16.952 µs |
| `Trial.NoInvocationOnUnknownRolesStaleMappingOrLimits` | 305.236 µs | 16.291 µs |
| `Trial.RejectReplacedExternalWeightsBeforeDispatch` | 1.015 ms | 28.654 µs |
| `Trial.RequireExplicitDataDependentOutputCapacity` | 826.851 µs | 72.247 µs |

</details>

<details>
<summary>trial_cuda.cpp · 2 kernels · 1 scenarios · CUDA</summary>

[Benchmark](../../../apps/inspector/benches/trial_cuda.cpp) · [Tests](../../../apps/inspector/tests/trial_cuda.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `SampleCudaConvolutions/1024/real_time` | wall | 103.590 ms | 12.847 ms | 103.590 ms | 9,885.2 |
| `SampleCudaConvolutions/8192/real_time` | wall | 714.522 ms | 69.310 ms | 714.522 ms | 11,465.0 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Trial.CudaConvolutionMatchesHandComputedValues` | 48.469 ms | 1.352 ms |

</details>

## Earlier measurements
<!-- current:end -->

[All reports](../README.md) · [Method](../README.md#method) · [Tutorial](../../tutor/workflows.md) · [Component](../../../apps/inspector)

**13 file pairs · 28 Release cases · 31 Debug scenarios**

Offline artifacts, graph analysis, compatibility and optional trials. Only the execution cases require a runtime.

## Measurements

[adapter](#adapter) · [artifact](#artifact) · [compat](#compat) · [files](#files) · [graph](#graph) · [memory](#memory) · [parity](#parity) · [ports](#ports) · [quant](#quant) · [report](#report) · [spatial](#spatial) · [trial](#trial) · [trial_cuda](#trial_cuda)

Median and MAD use the indicated clock. Wall is the median elapsed time.
Units/s counts the work units defined in each source. Open a scenario table
for full test times including fixtures and assertions.

### adapter

[Benchmark](../../../apps/inspector/benches/adapter.cpp) · [Correctness tests](../../../apps/inspector/tests/adapter.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `MapOutputNames/1024` | CPU | 604.64 µs | 7.55 µs | 608.90 µs | 1,693,565 |
| `MapOutputNames/32768` | CPU | 35.566 ms | 5.638 ms | 35.565 ms | 921,334 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Adapter.MissingMeaningAndExplicitRawAreDifferent` | 125.36 µs | 70.0 ns |
| `Adapter.RejectDuplicateUnknownAndConflictingDeclarations` | 26.46 µs | 191.0 ns |

</details>

### artifact

[Benchmark](../../../apps/inspector/benches/artifact.cpp) · [Correctness tests](../../../apps/inspector/tests/artifact.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `DecodeSnapshots/1` | CPU | 1.908 ms | 90.62 µs | 1.908 ms | 112,348,586 |
| `DecodeSnapshots/64` | CPU | 160.328 ms | 29.307 ms | 160.362 ms | 85,562,060 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Artifact.ReadMetadataWithoutExecutingOrMovingTheInputCursor` | 139.68 µs | 4.43 µs |
| `Artifact.RejectCorruptionAndExcessiveWork` | 188.55 µs | 28.81 µs |

</details>

### compat

[Benchmark](../../../apps/inspector/benches/compat.cpp) · [Correctness tests](../../../apps/inspector/tests/compat.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `AssessRuntime/4096` | CPU | 2.308 ms | 164.13 µs | 2.307 ms | 1,774,999 |
| `AssessRuntime/32768` | CPU | 17.947 ms | 1.048 ms | 17.960 ms | 1,825,868 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Compat.CheckEveryRoleAndPinTheRequestedRuntime` | 180.53 µs | 37.21 µs |
| `Compat.FilesAndSpatialEvidenceGateReadiness` | 214.67 µs | 39.75 µs |

</details>

### files

[Benchmark](../../../apps/inspector/benches/files.cpp) · [Correctness tests](../../../apps/inspector/tests/files.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `CheckSidecars/4096` | CPU | 467.83 µs | 54.59 µs | 467.82 µs | 8,755,245 |
| `CheckSidecars/65536` | CPU | 8.137 ms | 185.33 µs | 8.137 ms | 8,053,963 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Files.ReportMissingAndShortSidecarsByRequiredEnd` | 130.82 µs | 2.46 µs |
| `Files.AvailableIsDistinctFromChecksumVerified` | 224.58 µs | 2.81 µs |

</details>

### graph

[Benchmark](../../../apps/inspector/benches/graph.cpp) · [Correctness tests](../../../apps/inspector/tests/graph.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `TraceOutput/1` | CPU | 345.92 µs | 57.82 µs | 345.93 µs | 5,047,377 |
| `TraceOutput/128` | CPU | 45.650 ms | 6.580 ms | 45.650 ms | 4,895,689 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Graph.FollowIntermediateAndDownstreamOperators` | 114.80 µs | 2.17 µs |
| `Graph.RootsUnknownValuesAndCancellation` | 131.04 µs | 2.31 µs |

</details>

### memory

[Benchmark](../../../apps/inspector/benches/memory.cpp) · [Correctness tests](../../../apps/inspector/tests/memory.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `PlanWorkers/4096` | CPU | 126.20 µs | 12.47 µs | 126.19 µs | 32,456,125 |
| `PlanWorkers/262144` | CPU | 7.482 ms | 387.88 µs | 7.483 ms | 35,034,434 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Memory.DenseStorageAndSharedInitializerAssumptions` | 136.72 µs | 12.10 µs |
| `Memory.RejectOverflowAndZeroConcurrency` | 19.58 µs | 2.03 µs |

</details>

### parity

[Benchmark](../../../apps/inspector/benches/parity.cpp) · [Correctness tests](../../../apps/inspector/tests/parity.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `LocateLastMismatch/65536` | CPU | 698.88 µs | 35.49 µs | 698.82 µs | 93,772,424 |
| `LocateLastMismatch/2097152` | CPU | 23.125 ms | 1.610 ms | 23.125 ms | 90,687,552 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Parity.EarliestMeasuredMismatchUsesStageSpecificTolerance` | 33.71 µs | 1.24 µs |
| `Parity.MissingNamesAndDuplicatePortsCannotPass` | 35.97 µs | 511.0 ns |
| `Parity.DtypeChangeCanBeJudgedSeparatelyFromValues` | 17.92 µs | 41.0 ns |

</details>

### ports

[Benchmark](../../../apps/inspector/benches/ports.cpp) · [Correctness tests](../../../apps/inspector/tests/ports.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ResolvePorts/8` | CPU | 3.10 µs | 216.8 ns | 3.10 µs | 2,583,317 |
| `ResolvePorts/128` | CPU | 52.74 µs | 8.24 µs | 52.74 µs | 2,426,892 |
| `ResolvePorts/65536` | CPU | 25.158 ms | 2.953 ms | 25.158 ms | 2,605,013 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Ports.SharedSymbolBoundsAcrossDirections` | 50.41 µs | 1.04 µs |
| `Ports.ScalarUnknownAndEmptyAreDifferent` | 17.38 µs | 81.0 ns |

</details>

### quant

[Benchmark](../../../apps/inspector/benches/quant.cpp) · [Correctness tests](../../../apps/inspector/tests/quant.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `CheckPerChannelScales/1024` | CPU | 213.63 µs | 28.68 µs | 213.62 µs | 306,774,392 |
| `CheckPerChannelScales/32768` | CPU | 7.205 ms | 1.294 ms | 7.205 ms | 291,082,312 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Quant.ActualPerAxisValuesAndClippedEvidence` | 190.63 µs | 16.29 µs |
| `Quant.InvalidScalesAndUnknownAxisRemainDistinct` | 9.55 µs | 120.0 ns |

</details>

### report

[Benchmark](../../../apps/inspector/benches/report.cpp) · [Correctness tests](../../../apps/inspector/tests/report.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `InspectOffline/1` | CPU | 73.93 µs | 2.67 µs | 73.92 µs | 23,618,355 |
| `InspectOffline/256` | CPU | 16.958 ms | 1.017 ms | 16.960 ms | 26,357,356 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Report.OfflineFindingsAndPrivateSummary` | 214.12 µs | 15.47 µs |
| `Report.ExplicitContractAndShapeAssumptions` | 151.23 µs | 4.55 µs |
| `Report.QuantizationBudgetAndCancellationAreVisible` | 157.54 µs | 16.92 µs |

</details>

### spatial

[Benchmark](../../../apps/inspector/benches/spatial.cpp) · [Correctness tests](../../../apps/inspector/tests/spatial.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `InspectOneSensor/1` | CPU | 452.1 ns | 43.4 ns | 452.1 ns | 2,211,794 |
| `InspectOneSensor/512` | CPU | 498.8 ns | 91.6 ns | 499.0 ns | 2,004,916 |
| `InspectOneSensor/8192` | CPU | 528.1 ns | 81.2 ns | 528.1 ns | 1,893,555 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Spatial.DynamicCloudAndMissingCalibration` | 66.04 µs | 442.0 ns |
| `Spatial.CameraOrderAndUnclassifiedPointFields` | 41.89 µs | 2.42 µs |
| `Spatial.CalibrationShapeAndNumericTypeMustFitTheGraph` | 23.37 µs | 691.0 ns |
| `Spatial.InvalidAxesAreReportedOnceAndFieldNamesRemainChecked` | 44.25 µs | 1.72 µs |

</details>

### trial

[Benchmark](../../../apps/inspector/benches/trial.cpp) · [Correctness tests](../../../apps/inspector/tests/trial.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `SampleCpuOutputs/4096/real_time` | WALL | 380.65 µs | 30.09 µs | 380.65 µs | 10,760,472 |
| `SampleCpuOutputs/262144/real_time` | WALL | 24.946 ms | 2.210 ms | 24.946 ms | 10,508,397 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Trial.ActualCpuOutputsAndBoundedPrefixes` | 1.471 ms | 29.09 µs |
| `Trial.NoInvocationOnUnknownRolesStaleMappingOrLimits` | 386.01 µs | 21.90 µs |
| `Trial.RejectReplacedExternalWeightsBeforeDispatch` | 1.203 ms | 42.26 µs |
| `Trial.RequireExplicitDataDependentOutputCapacity` | 655.72 µs | 9.33 µs |

</details>

### trial_cuda

[Benchmark](../../../apps/inspector/benches/trial_cuda.cpp) · [Correctness tests](../../../apps/inspector/tests/trial_cuda.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `SampleCudaConvolutions/1024/real_time` | WALL | 50.129 ms | 1.942 ms | 50.129 ms | 20,427 |
| `SampleCudaConvolutions/8192/real_time` | WALL | 385.253 ms | 371.36 µs | 385.253 ms | 21,264 |

<details>
<summary>Debug scenarios (1)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Trial.CudaConvolutionMatchesHandComputedValues` | 14.409 ms | 834.15 µs |

</details>

[All reports](../README.md) · [Reproduce locally](../../../benches/README.md)

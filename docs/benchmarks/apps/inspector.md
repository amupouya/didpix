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
| `MapOutputNames/1024` | cpu | 711.267 µs | 47.820 µs | 711.631 µs | 1,439,685.0 |
| `MapOutputNames/32768` | cpu | 35.956 ms | 3.829 ms | 35.973 ms | 911,324.4 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Adapter.MissingMeaningAndExplicitRawAreDifferent` | 98.415 µs | 151.000 ns |
| `Adapter.RejectDuplicateUnknownAndConflictingDeclarations` | 22.282 µs | 50.000 ns |

</details>

<details>
<summary>artifact.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/inspector/benches/artifact.cpp) · [Tests](../../../apps/inspector/tests/artifact.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `DecodeSnapshots/1` | cpu | 6.337 µs | 352.457 ns | 6.337 µs | 39,290,426.7 |
| `DecodeSnapshots/64` | cpu | 390.846 µs | 10.394 µs | 390.806 µs | 40,773,117.7 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Artifact.ReadMetadataWithoutExecutingOrMovingTheInputCursor` | 98.085 µs | 3.737 µs |
| `Artifact.RejectCorruptionAndExcessiveWork` | 126.619 µs | 2.204 µs |

</details>

<details>
<summary>compat.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/inspector/benches/compat.cpp) · [Tests](../../../apps/inspector/tests/compat.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `AssessRuntime/4096` | cpu | 2.476 ms | 128.644 µs | 2.476 ms | 1,654,381.7 |
| `AssessRuntime/32768` | cpu | 19.557 ms | 588.475 µs | 19.557 ms | 1,675,506.9 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Compat.CheckEveryRoleAndPinTheRequestedRuntime` | 127.862 µs | 3.568 µs |
| `Compat.FilesAndSpatialEvidenceGateReadiness` | 145.665 µs | 2.505 µs |

</details>

<details>
<summary>files.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/inspector/benches/files.cpp) · [Tests](../../../apps/inspector/tests/files.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `CheckSidecars/4096` | cpu | 435.541 µs | 30.313 µs | 435.516 µs | 9,404,390.1 |
| `CheckSidecars/65536` | cpu | 7.515 ms | 128.101 µs | 7.520 ms | 8,721,240.5 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Files.ReportMissingAndShortSidecarsByRequiredEnd` | 100.700 µs | 250.000 ns |
| `Files.AvailableIsDistinctFromChecksumVerified` | 196.811 µs | 4.469 µs |

</details>

<details>
<summary>graph.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/inspector/benches/graph.cpp) · [Tests](../../../apps/inspector/tests/graph.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `TraceOutput/1` | cpu | 457.983 ns | 54.599 ns | 457.931 ns | 6,550,459.4 |
| `TraceOutput/128` | cpu | 57.551 µs | 3.245 µs | 57.547 µs | 6,672,318.8 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Graph.FollowIntermediateAndDownstreamOperators` | 95.650 µs | 861.000 ns |
| `Graph.RootsUnknownValuesAndCancellation` | 98.947 µs | 1.373 µs |

</details>

<details>
<summary>memory.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/inspector/benches/memory.cpp) · [Tests](../../../apps/inspector/tests/memory.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `PlanWorkers/4096` | cpu | 116.947 µs | 388.956 ns | 116.934 µs | 35,024,541.1 |
| `PlanWorkers/262144` | cpu | 7.477 ms | 139.803 µs | 7.477 ms | 35,058,916.1 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Memory.DenseStorageAndSharedInitializerAssumptions` | 103.425 µs | 29.000 ns |
| `Memory.RejectOverflowAndZeroConcurrency` | 14.939 µs | 211.000 ns |

</details>

<details>
<summary>parity.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../apps/inspector/benches/parity.cpp) · [Tests](../../../apps/inspector/tests/parity.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `LocateLastMismatch/65536` | cpu | 815.616 µs | 31.071 µs | 815.540 µs | 80,351,585.1 |
| `LocateLastMismatch/2097152` | cpu | 24.033 ms | 1.702 ms | 24.034 ms | 87,260,394.1 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Parity.EarliestMeasuredMismatchUsesStageSpecificTolerance` | 28.894 µs | 470.000 ns |
| `Parity.MissingNamesAndDuplicatePortsCannotPass` | 30.919 µs | 452.000 ns |
| `Parity.DtypeChangeCanBeJudgedSeparatelyFromValues` | 16.471 µs | 1.312 µs |

</details>

<details>
<summary>ports.cpp · 3 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/inspector/benches/ports.cpp) · [Tests](../../../apps/inspector/tests/ports.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ResolvePorts/8` | cpu | 2.993 µs | 175.675 ns | 2.993 µs | 2,672,645.6 |
| `ResolvePorts/128` | cpu | 48.885 µs | 1.900 µs | 48.881 µs | 2,618,408.7 |
| `ResolvePorts/65536` | cpu | 24.053 ms | 905.333 µs | 24.070 ms | 2,724,680.4 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Ports.SharedSymbolBoundsAcrossDirections` | 42.040 µs | 2.175 µs |
| `Ports.ScalarUnknownAndEmptyAreDifferent` | 14.227 µs | 221.000 ns |

</details>

<details>
<summary>quant.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/inspector/benches/quant.cpp) · [Tests](../../../apps/inspector/tests/quant.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `CheckPerChannelScales/1024` | cpu | 219.395 µs | 16.505 µs | 219.355 µs | 298,712,346.5 |
| `CheckPerChannelScales/32768` | cpu | 7.413 ms | 435.950 µs | 7.421 ms | 282,897,483.1 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Quant.ActualPerAxisValuesAndClippedEvidence` | 145.755 µs | 1.513 µs |
| `Quant.InvalidScalesAndUnknownAxisRemainDistinct` | 7.774 µs | 101.000 ns |

</details>

<details>
<summary>report.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../apps/inspector/benches/report.cpp) · [Tests](../../../apps/inspector/tests/report.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `InspectOffline/1` | cpu | 1.005 µs | 41.273 ns | 1.005 µs | 2,984,236.4 |
| `InspectOffline/256` | cpu | 223.751 µs | 2.870 µs | 223.737 µs | 3,432,379.9 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Report.OfflineFindingsAndPrivateSummary` | 170.632 µs | 16.010 µs |
| `Report.ExplicitContractAndShapeAssumptions` | 138.301 µs | 1.332 µs |
| `Report.QuantizationBudgetAndCancellationAreVisible` | 127.540 µs | 8.306 µs |

</details>

<details>
<summary>spatial.cpp · 3 kernels · 4 scenarios</summary>

[Benchmark](../../../apps/inspector/benches/spatial.cpp) · [Tests](../../../apps/inspector/tests/spatial.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `InspectOneSensor/1` | cpu | 445.645 ns | 21.487 ns | 445.586 ns | 2,243,938.8 |
| `InspectOneSensor/512` | cpu | 500.002 ns | 65.525 ns | 499.968 ns | 1,999,990.2 |
| `InspectOneSensor/8192` | cpu | 501.477 ns | 51.939 ns | 501.466 ns | 1,994,110.3 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Spatial.DynamicCloudAndMissingCalibration` | 47.921 µs | 11.000 ns |
| `Spatial.CameraOrderAndUnclassifiedPointFields` | 27.772 µs | 9.000 ns |
| `Spatial.CalibrationShapeAndNumericTypeMustFitTheGraph` | 18.244 µs | 19.000 ns |
| `Spatial.InvalidAxesAreReportedOnceAndFieldNamesRemainChecked` | 36.789 µs | 721.000 ns |

</details>

<details>
<summary>trial.cpp · 2 kernels · 4 scenarios</summary>

[Benchmark](../../../apps/inspector/benches/trial.cpp) · [Tests](../../../apps/inspector/tests/trial.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `SampleCpuOutputs/4096/real_time` | wall | 386.069 µs | 12.853 µs | 386.069 µs | 10,609,503.2 |
| `SampleCpuOutputs/262144/real_time` | wall | 24.729 ms | 418.030 µs | 24.729 ms | 10,600,832.5 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Trial.ActualCpuOutputsAndBoundedPrefixes` | 733.104 µs | 1.944 µs |
| `Trial.NoInvocationOnUnknownRolesStaleMappingOrLimits` | 188.627 µs | 1.304 µs |
| `Trial.RejectReplacedExternalWeightsBeforeDispatch` | 634.738 µs | 11.632 µs |
| `Trial.RequireExplicitDataDependentOutputCapacity` | 516.375 µs | 75.091 µs |

</details>

<details>
<summary>trial_cuda.cpp · 2 kernels · 1 scenarios · CUDA</summary>

[Benchmark](../../../apps/inspector/benches/trial_cuda.cpp) · [Tests](../../../apps/inspector/tests/trial_cuda.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `SampleCudaConvolutions/1024/real_time` | wall | 48.076 ms | 1.410 ms | 48.076 ms | 21,299.6 |
| `SampleCudaConvolutions/8192/real_time` | wall | 364.710 ms | 8.091 ms | 364.710 ms | 22,461.7 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Trial.CudaConvolutionMatchesHandComputedValues` | 14.629 ms | 214.234 µs |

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

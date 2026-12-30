# inspector · workflows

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

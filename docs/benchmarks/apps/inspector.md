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
| `MapOutputNames/1024` | CPU | 842.74 µs | 4.03 µs | 842.73 µs | 1,215,086 |
| `MapOutputNames/32768` | CPU | 43.604 ms | 1.684 ms | 43.604 ms | 751,495 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Adapter.MissingMeaningAndExplicitRawAreDifferent` | 124.96 µs | 280.0 ns |
| `Adapter.RejectDuplicateUnknownAndConflictingDeclarations` | 28.59 µs | 90.0 ns |

</details>

### artifact

[Benchmark](../../../apps/inspector/benches/artifact.cpp) · [Correctness tests](../../../apps/inspector/tests/artifact.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `DecodeSnapshots/1` | CPU | 2.995 ms | 179.71 µs | 2.995 ms | 71,573,253 |
| `DecodeSnapshots/64` | CPU | 195.843 ms | 6.654 ms | 195.844 ms | 70,046,009 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Artifact.ReadMetadataWithoutExecutingOrMovingTheInputCursor` | 113.81 µs | 2.20 µs |
| `Artifact.RejectCorruptionAndExcessiveWork` | 159.95 µs | 471.0 ns |

</details>

### compat

[Benchmark](../../../apps/inspector/benches/compat.cpp) · [Correctness tests](../../../apps/inspector/tests/compat.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `AssessRuntime/4096` | CPU | 3.173 ms | 43.24 µs | 3.173 ms | 1,290,964 |
| `AssessRuntime/32768` | CPU | 24.979 ms | 86.24 µs | 24.978 ms | 1,311,847 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Compat.CheckEveryRoleAndPinTheRequestedRuntime` | 160.32 µs | 1.07 µs |
| `Compat.FilesAndSpatialEvidenceGateReadiness` | 180.57 µs | 100.0 ns |

</details>

### files

[Benchmark](../../../apps/inspector/benches/files.cpp) · [Correctness tests](../../../apps/inspector/tests/files.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `CheckSidecars/4096` | CPU | 596.32 µs | 4.93 µs | 596.32 µs | 6,868,750 |
| `CheckSidecars/65536` | CPU | 9.321 ms | 22.11 µs | 9.321 ms | 7,031,033 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Files.ReportMissingAndShortSidecarsByRequiredEnd` | 130.17 µs | 411.0 ns |
| `Files.AvailableIsDistinctFromChecksumVerified` | 245.32 µs | 8.81 µs |

</details>

### graph

[Benchmark](../../../apps/inspector/benches/graph.cpp) · [Correctness tests](../../../apps/inspector/tests/graph.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `TraceOutput/1` | CPU | 416.64 µs | 15.67 µs | 416.65 µs | 4,190,620 |
| `TraceOutput/128` | CPU | 53.077 ms | 502.09 µs | 53.078 ms | 4,210,647 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Graph.FollowIntermediateAndDownstreamOperators` | 120.31 µs | 692.0 ns |
| `Graph.RootsUnknownValuesAndCancellation` | 124.23 µs | 982.0 ns |

</details>

### memory

[Benchmark](../../../apps/inspector/benches/memory.cpp) · [Correctness tests](../../../apps/inspector/tests/memory.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `PlanWorkers/4096` | CPU | 124.45 µs | 504.4 ns | 124.44 µs | 32,913,399 |
| `PlanWorkers/262144` | CPU | 8.025 ms | 222.48 µs | 8.025 ms | 32,665,829 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Memory.DenseStorageAndSharedInitializerAssumptions` | 132.57 µs | 912.0 ns |
| `Memory.RejectOverflowAndZeroConcurrency` | 19.13 µs | 321.0 ns |

</details>

### parity

[Benchmark](../../../apps/inspector/benches/parity.cpp) · [Correctness tests](../../../apps/inspector/tests/parity.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `LocateLastMismatch/65536` | CPU | 867.52 µs | 26.09 µs | 867.45 µs | 75,544,410 |
| `LocateLastMismatch/2097152` | CPU | 27.751 ms | 242.63 µs | 27.752 ms | 75,569,361 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Parity.EarliestMeasuredMismatchUsesStageSpecificTolerance` | 37.07 µs | 451.0 ns |
| `Parity.MissingNamesAndDuplicatePortsCannotPass` | 40.09 µs | 39.0 ns |
| `Parity.DtypeChangeCanBeJudgedSeparatelyFromValues` | 20.80 µs | 321.0 ns |

</details>

### ports

[Benchmark](../../../apps/inspector/benches/ports.cpp) · [Correctness tests](../../../apps/inspector/tests/ports.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ResolvePorts/8` | CPU | 4.06 µs | 63.8 ns | 4.06 µs | 1,971,161 |
| `ResolvePorts/128` | CPU | 65.19 µs | 307.0 ns | 65.18 µs | 1,963,533 |
| `ResolvePorts/65536` | CPU | 33.284 ms | 285.86 µs | 33.284 ms | 1,969,013 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Ports.SharedSymbolBoundsAcrossDirections` | 53.67 µs | 1.43 µs |
| `Ports.ScalarUnknownAndEmptyAreDifferent` | 19.72 µs | 200.0 ns |

</details>

### quant

[Benchmark](../../../apps/inspector/benches/quant.cpp) · [Correctness tests](../../../apps/inspector/tests/quant.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `CheckPerChannelScales/1024` | CPU | 312.18 µs | 6.37 µs | 312.18 µs | 209,930,642 |
| `CheckPerChannelScales/32768` | CPU | 10.327 ms | 308.50 µs | 10.336 ms | 203,075,258 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Quant.ActualPerAxisValuesAndClippedEvidence` | 182.38 µs | 4.28 µs |
| `Quant.InvalidScalesAndUnknownAxisRemainDistinct` | 10.41 µs | 131.0 ns |

</details>

### report

[Benchmark](../../../apps/inspector/benches/report.cpp) · [Correctness tests](../../../apps/inspector/tests/report.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `InspectOffline/1` | CPU | 90.93 µs | 4.61 µs | 90.93 µs | 19,201,384 |
| `InspectOffline/256` | CPU | 23.375 ms | 1.031 ms | 23.374 ms | 19,122,202 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Report.OfflineFindingsAndPrivateSummary` | 221.95 µs | 12.06 µs |
| `Report.ExplicitContractAndShapeAssumptions` | 162.26 µs | 2.27 µs |
| `Report.QuantizationBudgetAndCancellationAreVisible` | 147.87 µs | 572.0 ns |

</details>

### spatial

[Benchmark](../../../apps/inspector/benches/spatial.cpp) · [Correctness tests](../../../apps/inspector/tests/spatial.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `InspectOneSensor/1` | CPU | 666.0 ns | 14.0 ns | 666.0 ns | 1,501,415 |
| `InspectOneSensor/512` | CPU | 670.5 ns | 2.1 ns | 670.4 ns | 1,491,505 |
| `InspectOneSensor/8192` | CPU | 677.7 ns | 9.7 ns | 677.7 ns | 1,475,566 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Spatial.DynamicCloudAndMissingCalibration` | 63.32 µs | 101.0 ns |
| `Spatial.CameraOrderAndUnclassifiedPointFields` | 38.48 µs | 652.0 ns |
| `Spatial.CalibrationShapeAndNumericTypeMustFitTheGraph` | 25.59 µs | 160.0 ns |
| `Spatial.InvalidAxesAreReportedOnceAndFieldNamesRemainChecked` | 48.99 µs | 151.0 ns |

</details>

### trial

[Benchmark](../../../apps/inspector/benches/trial.cpp) · [Correctness tests](../../../apps/inspector/tests/trial.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `SampleCpuOutputs/4096/real_time` | WALL | 467.36 µs | 6.65 µs | 467.36 µs | 8,764,120 |
| `SampleCpuOutputs/262144/real_time` | WALL | 29.442 ms | 790.55 µs | 29.442 ms | 8,903,634 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Trial.ActualCpuOutputsAndBoundedPrefixes` | 837.23 µs | 1.77 µs |
| `Trial.NoInvocationOnUnknownRolesStaleMappingOrLimits` | 248.28 µs | 8.81 µs |
| `Trial.RejectReplacedExternalWeightsBeforeDispatch` | 924.35 µs | 58.42 µs |
| `Trial.RequireExplicitDataDependentOutputCapacity` | 637.78 µs | 120.84 µs |

</details>

### trial_cuda

[Benchmark](../../../apps/inspector/benches/trial_cuda.cpp) · [Correctness tests](../../../apps/inspector/tests/trial_cuda.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `SampleCudaConvolutions/1024/real_time` | WALL | 53.483 ms | 112.43 µs | 53.483 ms | 19,146 |
| `SampleCudaConvolutions/8192/real_time` | WALL | 433.222 ms | 14.347 ms | 433.222 ms | 18,909 |

<details>
<summary>Debug scenarios (1)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Trial.CudaConvolutionMatchesHandComputedValues` | 15.539 ms | 456.04 µs |

</details>

[All reports](../README.md) · [Reproduce locally](../../../benches/README.md)

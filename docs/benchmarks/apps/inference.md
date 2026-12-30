# inference · workflows

[All reports](../README.md) · [Method](../README.md#method) · [Tutorial](../../tutor/workflows.md) · [Component](../../../apps/inference)

**12 file pairs · 24 Release cases · 30 Debug scenarios**

Prepared detection sessions, tiling, frame selection, postprocessing and evidence. The sustained run below includes decoding real JPEG inputs.

### Sustained CPU inference

The [volume driver](../../../apps/inference/benches/volume/compare.py)
processes 10,240 distinct Imagenette JPEGs in 1,280 batches of eight per pass.
The host constructs one ONNX session before timing and reuses it across the
entire pass. The first dispatch is timed. The graph derives a full-frame
score from mean intensity. A trained detector will have different costs.

Each pass below is the current executable in a pair of runs with alternating
build order. All eight streams matched byte for byte. The driver checked frame
IDs, classes, bounds, cold-start state and the session invocation count.
The read column includes decoding. Dispatch includes preprocessing, execution
and restoring predictions. Elapsed time also includes result handling.
Peak RSS covers the whole process.

| Pass | Order | Read | Dispatch | Elapsed | Images/s | Batch p95 | Peak RSS |
|---:|:---|---:|---:|---:|---:|---:|---:|
| 1 | First | 2.233 s | 16.262 s | 18.513 s | 553.13 | 18.51 ms | 55.2 MiB |
| 2 | Second | 2.066 s | 15.068 s | 17.150 s | 597.09 | 15.77 ms | 55.5 MiB |
| 3 | First | 2.093 s | 15.824 s | 17.934 s | 570.99 | 17.06 ms | 55.7 MiB |
| 4 | Second | 2.078 s | 15.486 s | 17.581 s | 582.46 | 16.99 ms | 55.5 MiB |

Median throughput was **576.7 images/s**. Individual passes ranged
from 553.1 to 597.1 images/s.
One pass per build cannot separate changes in CPU availability from changes
in execution cost. [Repeat with alternating order](../../../benches/README.md#sustained-image-inference)
and keep the same physical core free of competing work.

### Sharing a physical core

The same executable ran alone, then two copies ran concurrently on the two
logical CPUs of one physical core, then one ran alone again. Each process
had its own session, buffers and output stream. All four read the same packed
10,240 images, checked the full set of frame identities and matched the
score digest from the alternating runs. Throughput and memory below are
**per process**.

| Placement | Images/s | Batch p95 | Peak RSS |
|:---|---:|---:|---:|
| Alone, first | 566.29 | 17.04 ms | 56.0 MiB |
| Concurrent, thread A | 384.88 | 23.20 ms | 55.2 MiB |
| Concurrent, thread B | 385.15 | 22.95 ms | 55.3 MiB |
| Alone, last | 590.59 | 17.10 ms | 56.2 MiB |

Logical CPUs can share execution and cache resources. Report worker placement
when comparing latency or capacity. With two simultaneous streams this test
measures contention and process scheduling on this machine. It does not
establish scaling across physical cores or different model architectures.

## Measurements

[compare](#compare) · [evidence](#evidence) · [handoff](#handoff) · [overlay](#overlay) · [run](#run) · [sample](#sample) · [source](#source) · [spatial](#spatial) · [stream](#stream) · [tiles](#tiles) · [timing](#timing) · [tune](#tune)

Median and MAD use the indicated clock. Wall is the median elapsed time.
Units/s counts the work units defined in each source. Open a scenario table
for full test times including fixtures and assertions.

### compare

[Benchmark](../../../apps/inference/benches/compare.cpp) · [Correctness tests](../../../apps/inference/tests/compare.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `CompareFrames/1024` | CPU | 452.50 µs | 46.31 µs | 452.48 µs | 2,262,964 |
| `CompareFrames/16384` | CPU | 7.323 ms | 1.196 ms | 7.323 ms | 2,237,271 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Compare.ThresholdAloneChangesOnlyTheFinalStage` | 102.69 µs | 7.51 µs |
| `Compare.TolerancesNeverExcuseMismatchedFrames` | 111.62 µs | 4.33 µs |
| `Compare.SharedKeysCannotHideAnUnrelatedSource` | 84.50 µs | 49.0 ns |

</details>

### evidence

[Benchmark](../../../apps/inference/benches/evidence.cpp) · [Correctness tests](../../../apps/inference/tests/evidence.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `RecordEvidence/1024` | CPU | 362.69 µs | 41.57 µs | 362.66 µs | 2,823,322 |
| `RecordEvidence/16384` | CPU | 13.269 ms | 583.46 µs | 13.269 ms | 1,234,754 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Evidence.NegativeFramesRetainAnExplicitDecisionAndProfile` | 111.65 µs | 22.24 µs |
| `Evidence.RejectsChangedModelOrFrameBeforeRecording` | 75.68 µs | 3.14 µs |

</details>

### handoff

[Benchmark](../../../apps/inference/benches/handoff.cpp) · [Correctness tests](../../../apps/inference/tests/handoff.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `HandOffFrames/1024` | CPU | 562.25 µs | 75.37 µs | 562.80 µs | 1,821,268 |
| `HandOffFrames/16384` | CPU | 8.931 ms | 955.87 µs | 8.931 ms | 1,834,525 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Handoff.SuggestionsRequireHumanReviewAndRejectionsSurviveNewIds` | 105.73 µs | 6.18 µs |
| `Handoff.DeniesStaleContextsWrongRowsAndUnboundedPayloads` | 76.55 µs | 9.0 ns |
| `Handoff.EmptyResultsAlsoRequireTheCurrentResourceRevision` | 56.58 µs | 20.0 ns |

</details>

### overlay

[Benchmark](../../../apps/inference/benches/overlay.cpp) · [Correctness tests](../../../apps/inference/tests/overlay.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `BoxOverlays/4096` | CPU | 71.67 µs | 1.99 µs | 71.66 µs | 57,151,674 |
| `BoxOverlays/131072` | CPU | 13.096 ms | 1.366 ms | 13.095 ms | 10,008,697 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Overlay.KeepsExactOutlineIncludingHolesAndProvenance` | 12.87 µs | 190.0 ns |
| `Overlay.BoundsStayHalfOpenAndSourceMustMatch` | 14.70 µs | 320.0 ns |

</details>

### run

[Benchmark](../../../apps/inference/benches/run.cpp) · [Correctness tests](../../../apps/inference/tests/run.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `RestoreFrames/4096` | CPU | 320.60 µs | 49.54 µs | 320.59 µs | 12,775,909 |
| `RestoreFrames/65536` | CPU | 9.031 ms | 421.45 µs | 9.031 ms | 7,256,884 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Run.SavedNegativeHasIdentityWithoutInventedTiming` | 82.94 µs | 6.27 µs |
| `Run.SavedRowsRequireTheSameClassMapSourceAndDecoder` | 214.80 µs | 2.12 µs |
| `Run.SavedGeometryMustRemainInItsSourceSupport` | 115.48 µs | 2.06 µs |
| `Run.UnorderedSavedIdsRetainFrameOrderAndMustStillBeUnique` | 100.69 µs | 651.0 ns |

</details>

### sample

[Benchmark](../../../apps/inference/benches/sample.cpp) · [Correctness tests](../../../apps/inference/tests/sample.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `SelectTimestamps/65536` | CPU | 1.659 ms | 71.37 µs | 1.659 ms | 39,499,570 |
| `SelectTimestamps/1048576` | CPU | 26.450 ms | 749.71 µs | 26.450 ms | 39,643,636 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Sample.TimeWindowSeparatesUnknownTimesFromDeliberateSkips` | 12.99 µs | 921.0 ns |
| `Sample.StrideDoesNotWrapAndCapacityNeverSilentlyTruncates` | 14.99 µs | 1.08 µs |

</details>

### source

[Benchmark](../../../apps/inference/benches/source.cpp) · [Correctness tests](../../../apps/inference/tests/source.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ReadFrames/4096` | CPU | 5.825 ms | 695.85 µs | 5.825 ms | 703,187 |
| `ReadFrames/32768` | CPU | 43.852 ms | 1.480 ms | 43.852 ms | 747,235 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Source.FolderPreservesMissingRepeatedAndCorruptSlots` | 136.04 µs | 2.52 µs |
| `Source.RealVideoReportsRequestsPastTheEnd` | 641.59 µs | 45.02 µs |

</details>

### spatial

[Benchmark](../../../apps/inference/benches/spatial.cpp) · [Correctness tests](../../../apps/inference/tests/spatial.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `MatchSensors/16384` | CPU | 1.377 ms | 24.33 µs | 1.378 ms | 23,796,574 |
| `MatchSensors/262144` | CPU | 64.997 ms | 975.60 µs | 64.997 ms | 8,066,366 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Spatial.MissingSensorAndTimeGapAreDistinct` | 35.68 µs | 6.00 µs |
| `Spatial.VersionedLidarBoxesLandInTheCameraFrame` | 82.45 µs | 6.12 µs |
| `Spatial.PreserveQueryMajorOrderAcrossChunkAndTail` | 1.783 ms | 13.64 µs |

</details>

### stream

[Benchmark](../../../apps/inference/benches/stream.cpp) · [Correctness tests](../../../apps/inference/tests/stream.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `RecycleFrames/65536` | CPU | 7.584 ms | 152.58 µs | 7.584 ms | 8,640,845 |
| `RecycleFrames/262144` | CPU | 31.034 ms | 717.68 µs | 31.034 ms | 8,446,930 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Stream.SlowConsumerAccountsForEveryFrameIncludingEqualTimestamps` | 292.00 µs | 4.10 µs |
| `Stream.BackpressureRetainsOwnershipAndNewestDropIsExplicit` | 24.75 µs | 721.0 ns |
| `Stream.VirtualCameraTransfersEveryUpstreamOrdinal` | 934.50 µs | 7.03 µs |

</details>

### tiles

[Benchmark](../../../apps/inference/benches/tiles.cpp) · [Correctness tests](../../../apps/inference/tests/tiles.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `TiledDetector/128/real_time` | WALL | 10.296 ms | 627.80 µs | 10.296 ms | 397,831 |
| `TiledDetector/512/real_time` | WALL | 163.542 ms | 3.908 ms | 163.542 ms | 400,729 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Tiles.EdgeAnchorCoversTheLastPixelWithoutExtraPadding` | 31.01 µs | 1.66 µs |
| `Tiles.PartialOverlapSuppressesDuplicateAndKeepsTouchingNeighbor` | 58.41 µs | 150.0 ns |

</details>

### timing

[Benchmark](../../../apps/inference/benches/timing.cpp) · [Correctness tests](../../../apps/inference/tests/timing.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `AggregateStages/65536` | CPU | 985.59 µs | 30.73 µs | 985.61 µs | 66,493,987 |
| `AggregateStages/1048576` | CPU | 15.899 ms | 544.18 µs | 15.900 ms | 65,954,149 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Timing.UnknownDiffersFromMeasuredZero` | 30.88 µs | 6.11 µs |
| `Timing.RejectsNegativeDurationsAndTotalOverflow` | 9.40 µs | 1.25 µs |

</details>

### tune

[Benchmark](../../../apps/inference/benches/tune.cpp) · [Correctness tests](../../../apps/inference/tests/tune.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `TuneDetections/64` | CPU | 1.91 µs | 46.7 ns | 1.92 µs | 33,493,043 |
| `TuneDetections/4096` | CPU | 106.57 µs | 5.24 µs | 106.56 µs | 38,433,719 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Tune.ClassOverrideIncludesEqualityAndPreservesWitnessIndices` | 68.11 µs | 1.38 µs |
| `Tune.RetainedRowsCannotSupportAnUnobservedLowerThreshold` | 60.97 µs | 982.0 ns |

</details>

[All reports](../README.md) · [Reproduce locally](../../../benches/README.md)

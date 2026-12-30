# inference · workflows

[All reports](../README.md) · [Method](../README.md#method) · [Tutorial](../../tutor/workflows.md) · [Component](../../../apps/inference)

**12 file pairs · 24 Release cases · 30 Debug scenarios**

Prepared detection sessions, tiling, frame selection, postprocessing and evidence. The sustained run below includes decoding real JPEG inputs.

### Sustained CPU inference

The [volume driver](../../../apps/inference/benches/volume/compare.py)
uses 10,240 distinct Imagenette JPEG images in batches of eight. Each pass
creates one session before timing. Reading, decoding, packing and the first
dispatch are included. The diagnostic ONNX graph emits a box with a score
derived from mean intensity. A trained detector will have different costs.
Both passes use the **same executable** and produce identical score streams.

| Pass | Elapsed | Images/s | Batch p95 | Peak RSS |
|:---|---:|---:|---:|---:|
| 1 | 22.754 s | 450.04 | 24.26 ms | 56.2 MiB |
| 2 | 22.514 s | 454.83 | 22.41 ms | 56.1 MiB |

### CPU contention

The two passes above shared a physical core with other work. In two further
passes the benchmark ran without a concurrent build or device benchmark.
The executable, session settings and input order stayed fixed. All four
score streams matched. The difference between conditions illustrates why
a throughput figure needs its execution context.

| Separate pass | Elapsed | Images/s | Batch p95 | Peak RSS |
|:---|---:|---:|---:|---:|
| 1 | 17.227 s | 594.42 | 15.95 ms | 56.1 MiB |
| 2 | 17.720 s | 577.87 | 16.52 ms | 56.0 MiB |

## Measurements

[compare](#compare) · [evidence](#evidence) · [handoff](#handoff) · [overlay](#overlay) · [run](#run) · [sample](#sample) · [source](#source) · [spatial](#spatial) · [stream](#stream) · [tiles](#tiles) · [timing](#timing) · [tune](#tune)

Median and MAD use the indicated clock. Wall is the median elapsed time.
Units/s counts the work units defined in each source. Open a scenario table
for full test times including fixtures and assertions.

### compare

[Benchmark](../../../apps/inference/benches/compare.cpp) · [Correctness tests](../../../apps/inference/tests/compare.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `CompareFrames/1024` | CPU | 648.18 µs | 7.56 µs | 648.11 µs | 1,579,819 |
| `CompareFrames/16384` | CPU | 10.702 ms | 375.11 µs | 10.702 ms | 1,530,957 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Compare.ThresholdAloneChangesOnlyTheFinalStage` | 105.46 µs | 952.0 ns |
| `Compare.TolerancesNeverExcuseMismatchedFrames` | 119.74 µs | 220.0 ns |
| `Compare.SharedKeysCannotHideAnUnrelatedSource` | 94.22 µs | 230.0 ns |

</details>

### evidence

[Benchmark](../../../apps/inference/benches/evidence.cpp) · [Correctness tests](../../../apps/inference/tests/evidence.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `RecordEvidence/1024` | CPU | 470.45 µs | 3.83 µs | 470.44 µs | 2,176,623 |
| `RecordEvidence/16384` | CPU | 12.989 ms | 434.41 µs | 12.990 ms | 1,261,393 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Evidence.NegativeFramesRetainAnExplicitDecisionAndProfile` | 119.16 µs | 10.55 µs |
| `Evidence.RejectsChangedModelOrFrameBeforeRecording` | 80.42 µs | 872.0 ns |

</details>

### handoff

[Benchmark](../../../apps/inference/benches/handoff.cpp) · [Correctness tests](../../../apps/inference/tests/handoff.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `HandOffFrames/1024` | CPU | 700.46 µs | 25.06 µs | 700.49 µs | 1,461,891 |
| `HandOffFrames/16384` | CPU | 11.550 ms | 344.76 µs | 11.550 ms | 1,418,503 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Handoff.SuggestionsRequireHumanReviewAndRejectionsSurviveNewIds` | 105.88 µs | 1.61 µs |
| `Handoff.DeniesStaleContextsWrongRowsAndUnboundedPayloads` | 84.68 µs | 281.0 ns |
| `Handoff.EmptyResultsAlsoRequireTheCurrentResourceRevision` | 62.20 µs | 9.0 ns |

</details>

### overlay

[Benchmark](../../../apps/inference/benches/overlay.cpp) · [Correctness tests](../../../apps/inference/tests/overlay.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `BoxOverlays/4096` | CPU | 96.29 µs | 1.74 µs | 96.29 µs | 42,536,822 |
| `BoxOverlays/131072` | CPU | 17.259 ms | 821.97 µs | 17.259 ms | 7,594,539 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Overlay.KeepsExactOutlineIncludingHolesAndProvenance` | 13.96 µs | 120.0 ns |
| `Overlay.BoundsStayHalfOpenAndSourceMustMatch` | 16.84 µs | 201.0 ns |

</details>

### run

[Benchmark](../../../apps/inference/benches/run.cpp) · [Correctness tests](../../../apps/inference/tests/run.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `RestoreFrames/4096` | CPU | 458.43 µs | 35.78 µs | 458.41 µs | 8,934,776 |
| `RestoreFrames/65536` | CPU | 11.074 ms | 1.098 ms | 11.075 ms | 5,917,848 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Run.SavedNegativeHasIdentityWithoutInventedTiming` | 79.90 µs | 350.0 ns |
| `Run.SavedRowsRequireTheSameClassMapSourceAndDecoder` | 218.62 µs | 851.0 ns |
| `Run.SavedGeometryMustRemainInItsSourceSupport` | 125.98 µs | 432.0 ns |
| `Run.UnorderedSavedIdsRetainFrameOrderAndMustStillBeUnique` | 109.46 µs | 591.0 ns |

</details>

### sample

[Benchmark](../../../apps/inference/benches/sample.cpp) · [Correctness tests](../../../apps/inference/tests/sample.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `SelectTimestamps/65536` | CPU | 1.933 ms | 220.90 µs | 1.933 ms | 33,907,729 |
| `SelectTimestamps/1048576` | CPU | 31.471 ms | 697.81 µs | 31.472 ms | 33,318,520 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Sample.TimeWindowSeparatesUnknownTimesFromDeliberateSkips` | 12.37 µs | 100.0 ns |
| `Sample.StrideDoesNotWrapAndCapacityNeverSilentlyTruncates` | 16.60 µs | 90.0 ns |

</details>

### source

[Benchmark](../../../apps/inference/benches/source.cpp) · [Correctness tests](../../../apps/inference/tests/source.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ReadFrames/4096` | CPU | 7.207 ms | 79.84 µs | 7.208 ms | 568,303 |
| `ReadFrames/32768` | CPU | 57.682 ms | 775.41 µs | 57.683 ms | 568,076 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Source.FolderPreservesMissingRepeatedAndCorruptSlots` | 137.81 µs | 9.62 µs |
| `Source.RealVideoReportsRequestsPastTheEnd` | 665.68 µs | 11.60 µs |

</details>

### spatial

[Benchmark](../../../apps/inference/benches/spatial.cpp) · [Correctness tests](../../../apps/inference/tests/spatial.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `MatchSensors/16384` | CPU | 1.619 ms | 103.19 µs | 1.619 ms | 20,244,882 |
| `MatchSensors/262144` | CPU | 91.608 ms | 2.527 ms | 94.136 ms | 5,723,179 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Spatial.MissingSensorAndTimeGapAreDistinct` | 29.70 µs | 1.01 µs |
| `Spatial.VersionedLidarBoxesLandInTheCameraFrame` | 83.55 µs | 150.0 ns |
| `Spatial.PreserveQueryMajorOrderAcrossChunkAndTail` | 1.833 ms | 8.51 µs |

</details>

### stream

[Benchmark](../../../apps/inference/benches/stream.cpp) · [Correctness tests](../../../apps/inference/tests/stream.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `RecycleFrames/65536` | CPU | 13.433 ms | 247.45 µs | 13.433 ms | 4,878,803 |
| `RecycleFrames/262144` | CPU | 49.570 ms | 3.955 ms | 49.571 ms | 5,288,375 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Stream.SlowConsumerAccountsForEveryFrameIncludingEqualTimestamps` | 357.03 µs | 15.40 µs |
| `Stream.BackpressureRetainsOwnershipAndNewestDropIsExplicit` | 27.97 µs | 220.0 ns |
| `Stream.VirtualCameraTransfersEveryUpstreamOrdinal` | 986.02 µs | 16.90 µs |

</details>

### tiles

[Benchmark](../../../apps/inference/benches/tiles.cpp) · [Correctness tests](../../../apps/inference/tests/tiles.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `TiledDetector/128/real_time` | WALL | 15.618 ms | 497.62 µs | 15.618 ms | 262,267 |
| `TiledDetector/512/real_time` | WALL | 294.369 ms | 18.750 ms | 294.369 ms | 222,632 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Tiles.EdgeAnchorCoversTheLastPixelWithoutExtraPadding` | 29.41 µs | 590.0 ns |
| `Tiles.PartialOverlapSuppressesDuplicateAndKeepsTouchingNeighbor` | 76.19 µs | 14.15 µs |

</details>

### timing

[Benchmark](../../../apps/inference/benches/timing.cpp) · [Correctness tests](../../../apps/inference/tests/timing.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `AggregateStages/65536` | CPU | 1.510 ms | 124.90 µs | 1.510 ms | 43,400,999 |
| `AggregateStages/1048576` | CPU | 24.713 ms | 1.385 ms | 24.714 ms | 42,430,327 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Timing.UnknownDiffersFromMeasuredZero` | 17.53 µs | 121.0 ns |
| `Timing.RejectsNegativeDurationsAndTotalOverflow` | 9.52 µs | 100.0 ns |

</details>

### tune

[Benchmark](../../../apps/inference/benches/tune.cpp) · [Correctness tests](../../../apps/inference/tests/tune.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `TuneDetections/64` | CPU | 3.31 µs | 86.7 ns | 3.31 µs | 19,332,425 |
| `TuneDetections/4096` | CPU | 166.80 µs | 3.73 µs | 166.80 µs | 24,555,895 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Tune.ClassOverrideIncludesEqualityAndPreservesWitnessIndices` | 68.40 µs | 150.0 ns |
| `Tune.RetainedRowsCannotSupportAnUnobservedLowerThreshold` | 65.34 µs | 10.0 ns |

</details>

[All reports](../README.md) · [Reproduce locally](../../../benches/README.md)

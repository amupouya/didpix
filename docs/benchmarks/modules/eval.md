# eval · modules

[All reports](../README.md) · [Method](../README.md#method) · [Tutorial](../../tutor/evaluation.md) · [Component](../../../modules/eval)

**12 file pairs · 26 Release cases · 30 Debug scenarios**

Matching, ranking, metrics and comparisons of saved predictions. These costs exclude producing the predictions.

## Measurements

[compare](#compare) · [confusion](#confusion) · [curve](#curve) · [depth](#depth) · [match](#match) · [metric](#metric) · [overlap](#overlap) · [pose](#pose) · [segment](#segment) · [slice](#slice) · [threshold](#threshold) · [track](#track)

Median and MAD use the indicated clock. Wall is the median elapsed time.
Units/s counts the work units defined in each source. Open a scenario table
for full test times including fixtures and assertions.

### compare

[Benchmark](../../../modules/eval/benches/compare.cpp) · [Correctness tests](../../../modules/eval/tests/compare.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `CompareLabelVersions/4096` | CPU | 2.100 ms | 138.63 µs | 2.100 ms | 1,950,893 |
| `CompareLabelVersions/65536` | CPU | 44.854 ms | 316.23 µs | 44.854 ms | 1,461,095 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Compare.CorrectedLabelsKeepTheModelAndExposeOriginalMiss` | 20.08 µs | 331.0 ns |
| `Compare.FixedPopulationAndProtocolRequired` | 16.95 µs | 381.0 ns |

</details>

### confusion

[Benchmark](../../../modules/eval/benches/confusion.cpp) · [Correctness tests](../../../modules/eval/tests/confusion.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `CountCells/64` | CPU | 1.28 µs | 63.1 ns | 1.28 µs | 50,085,481 |
| `CountCells/4096` | CPU | 57.35 µs | 2.76 µs | 57.34 µs | 71,424,462 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Confusion.VoidAndAbstentionKeepDifferentCounts` | 13.84 µs | 723.0 ns |
| `Confusion.SparseIdsAndEmptySelection` | 2.203 ms | 42.19 µs |

</details>

### curve

[Benchmark](../../../modules/eval/benches/curve.cpp) · [Correctness tests](../../../modules/eval/tests/curve.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `RecallGrid/4096` | CPU | 93.48 µs | 4.17 µs | 93.48 µs | 43,818,832 |
| `RecallGrid/65536` | CPU | 1.928 ms | 198.87 µs | 1.928 ms | 33,992,603 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Curve.PrecisionEnvelopeAndRecallGrid` | 54.03 µs | 2.29 µs |
| `Curve.TiedThresholdsAreAtomicAndMissingClassesAreExplicit` | 30.14 µs | 3.55 µs |
| `Curve.AllSixPredictionHitPatternsMatchIndependentRecallScan` | 2.107 ms | 2.90 µs |

</details>

### depth

[Benchmark](../../../modules/eval/benches/depth.cpp) · [Correctness tests](../../../modules/eval/tests/depth.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `DepthResiduals/65536` | CPU | 922.25 µs | 128.07 µs | 922.09 µs | 71,061,332 |
| `DepthResiduals/1048576` | CPU | 14.161 ms | 1.671 ms | 14.160 ms | 74,047,203 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Depth.MissingPredictionsReduceCoverageAndKeepOriginalPixel` | 4.24 µs | 71.0 ns |
| `Depth.NoMetricScaleIsNotAnEstimateInMeters` | 7.50 µs | 360.0 ns |

</details>

### match

[Benchmark](../../../modules/eval/benches/match.cpp) · [Correctness tests](../../../modules/eval/tests/match.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `OrderedMatches/4096` | CPU | 1.382 ms | 78.11 µs | 1.382 ms | 2,963,634 |
| `OrderedMatches/65536` | CPU | 29.266 ms | 1.266 ms | 29.280 ms | 2,239,296 |
| `ReverseRanking/4096` | CPU | 1.354 ms | 25.43 µs | 1.355 ms | 3,024,303 |
| `ReverseRanking/65536` | CPU | 34.217 ms | 1.184 ms | 34.217 ms | 1,915,332 |

<details>
<summary>Debug scenarios (7)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Match.PositivePrecedesCrowdAndIgnoreIsSingleUse` | 17.91 µs | 49.0 ns |
| `Match.StableTiesFilteringAndClassIsolation` | 51.06 µs | 19.0 ns |
| `Match.EmptyAndOutOfRangeSimilarity` | 15.67 µs | 30.0 ns |
| `Match.SweepReusesScoresButReassignsReferencesAtEachThreshold` | 19.04 µs | 250.0 ns |
| `Match.CountsUnionIncludingExcludedSamplesAndRejectsCrossClassDuplicates` | 36.12 µs | 60.0 ns |
| `Match.IntervalFilteringKeepsLogicalBudgetButVisitsOnlyOverlappingColumns` | 9.154 ms | 22.92 µs |
| `Match.PrefixMaximaTiesAndCrowdsAgreeWithExhaustiveScoring` | 13.215 ms | 561.0 ns |

</details>

### metric

[Benchmark](../../../modules/eval/benches/metric.cpp) · [Correctness tests](../../../modules/eval/tests/metric.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `DetectionRates/4096` | CPU | 109.74 µs | 220.1 ns | 109.73 µs | 37,325,375 |
| `DetectionRates/65536` | CPU | 1.766 ms | 13.68 µs | 1.766 ms | 37,104,262 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Metric.CountsAndLargeValues` | 3.45 µs | 99.0 ns |
| `Metric.UndefinedAndZeroAreDistinct` | 7.84 µs | 972.0 ns |

</details>

### overlap

[Benchmark](../../../modules/eval/benches/overlap.cpp) · [Correctness tests](../../../modules/eval/tests/overlap.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `BoxSimilarity/4096` | CPU | 177.37 µs | 1.38 µs | 177.35 µs | 23,093,090 |
| `BoxSimilarity/65536` | CPU | 2.835 ms | 5.76 µs | 2.835 ms | 23,117,805 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Overlap.ImageCrowdAndRotation` | 22.77 µs | 80.0 ns |
| `Overlap.IdenticalFootprintsCanBeDisjointInHeight` | 66.57 µs | 1.57 µs |

</details>

### pose

[Benchmark](../../../modules/eval/benches/pose.cpp) · [Correctness tests](../../../modules/eval/tests/pose.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `LandmarkErrors/4096` | CPU | 401.82 µs | 1.16 µs | 401.79 µs | 10,193,723 |
| `LandmarkErrors/65536` | CPU | 6.606 ms | 77.94 µs | 6.605 ms | 9,921,141 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Pose.VisibleMissingAndOccludedLandmarks` | 12.19 µs | 31.0 ns |
| `Pose.MetricJointAndQuarterTurn` | 8.66 µs | 151.0 ns |

</details>

### segment

[Benchmark](../../../modules/eval/benches/segment.cpp) · [Correctness tests](../../../modules/eval/tests/segment.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `SegmentRows/4096` | CPU | 20.92 µs | 278.9 ns | 20.92 µs | 195,797,763 |
| `SegmentRows/65536` | CPU | 339.52 µs | 7.75 µs | 339.54 µs | 193,027,086 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Segment.VoidVoxelsAreRemovedOnBothSides` | 24.49 µs | 581.0 ns |
| `Segment.NoForegroundHasNoIoU` | 10.99 µs | 50.0 ns |

</details>

### slice

[Benchmark](../../../modules/eval/benches/slice.cpp) · [Correctness tests](../../../modules/eval/tests/slice.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `SliceByScene/4096` | CPU | 314.14 µs | 4.11 µs | 314.15 µs | 13,038,846 |
| `SliceByScene/65536` | CPU | 5.606 ms | 17.25 µs | 5.607 ms | 11,689,407 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Slice.RetainsEmptyFramesAndOriginalObjectsAtHalfOpenBounds` | 19.75 µs | 441.0 ns |
| `Slice.MissingMetadataIsNotSilentlyDropped` | 20.20 µs | 683.0 ns |

</details>

### threshold

[Benchmark](../../../modules/eval/benches/threshold.cpp) · [Correctness tests](../../../modules/eval/tests/threshold.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ChooseValidationCutoff/4096` | CPU | 24.56 µs | 94.0 ns | 24.56 µs | 166,787,456 |
| `ChooseValidationCutoff/65536` | CPU | 409.93 µs | 5.36 µs | 409.95 µs | 159,869,569 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Threshold.CostsChooseAtomicCutoffsWithoutUsingTestData` | 6.89 µs | 20.0 ns |
| `Threshold.EndpointBinsAndTiedConfidence` | 14.07 µs | 340.0 ns |

</details>

### track

[Benchmark](../../../modules/eval/benches/track.cpp) · [Correctness tests](../../../modules/eval/tests/track.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `MeasureTrackContinuity/4096` | CPU | 715.13 µs | 1.47 µs | 715.10 µs | 5,727,591 |
| `MeasureTrackContinuity/65536` | CPU | 11.575 ms | 146.67 µs | 11.575 ms | 5,661,850 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Track.GapAndCutControlIdentityChanges` | 18.04 µs | 511.0 ns |
| `Track.TimeAndSampleValidation` | 14.62 µs | 420.0 ns |

</details>

[All reports](../README.md) · [Reproduce locally](../../../benches/README.md)

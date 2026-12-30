# evaluator · workflows

[All reports](../README.md) · [Method](../README.md#method) · [Tutorial](../../tutor/workflows.md) · [Component](../../../apps/evaluator)

**13 file pairs · 26 Release cases · 33 Debug scenarios**

Saved evidence, matching protocols, quality curves and error slices. No model is loaded to rescore predictions.

## Measurements

[compare](#compare) · [confusion](#confusion) · [curve](#curve) · [depth](#depth) · [detect](#detect) · [evidence](#evidence) · [pose](#pose) · [protocol](#protocol) · [roster](#roster) · [segment](#segment) · [slice](#slice) · [threshold](#threshold) · [track](#track)

Median and MAD use the indicated clock. Wall is the median elapsed time.
Units/s counts the work units defined in each source. Open a scenario table
for full test times including fixtures and assertions.

### compare

[Benchmark](../../../apps/evaluator/benches/compare.cpp) · [Correctness tests](../../../apps/evaluator/tests/compare.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `AttributeMisses/1024` | CPU | 287.90 µs | 23.94 µs | 288.60 µs | 3,556,784 |
| `AttributeMisses/16384` | CPU | 13.813 ms | 1.220 ms | 13.833 ms | 1,186,137 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Compare.AttributeLabelCorrectionThenModelRegression` | 71.29 µs | 2.49 µs |
| `Compare.IdenticalModelTokenCannotHideRemovedPrediction` | 49.63 µs | 531.0 ns |

</details>

### confusion

[Benchmark](../../../apps/evaluator/benches/confusion.cpp) · [Correctness tests](../../../apps/evaluator/tests/confusion.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `IndexPixels/64` | CPU | 2.09 µs | 25.7 ns | 2.10 µs | 30,571,149 |
| `IndexPixels/4096` | CPU | 90.71 µs | 6.44 µs | 90.70 µs | 45,154,650 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Confusion.NavigatePastPreviewAndPreserveAbstention` | 46.80 µs | 2.79 µs |
| `Confusion.RejectDuplicateOrForeignElements` | 31.49 µs | 521.0 ns |
| `Confusion.PaginateLargeCellsAndRequireExplicitSampleAbsence` | 4.755 ms | 104.63 µs |

</details>

### curve

[Benchmark](../../../apps/evaluator/benches/curve.cpp) · [Correctness tests](../../../apps/evaluator/tests/curve.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `AveragePrecisionGrid/1024` | CPU | 484.58 µs | 68.64 µs | 486.29 µs | 2,113,175 |
| `AveragePrecisionGrid/16384` | CPU | 11.988 ms | 1.389 ms | 12.066 ms | 1,366,723 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Curve.AverageAcrossLevelsBeforeDisplayCutoff` | 49.26 µs | 1.60 µs |
| `Curve.RefuseFilteredPredictionsAndUnorderedGrids` | 57.58 µs | 120.0 ns |
| `Curve.CancellationAndResourceLimits` | 47.74 µs | 290.0 ns |

</details>

### depth

[Benchmark](../../../apps/evaluator/benches/depth.cpp) · [Correctness tests](../../../apps/evaluator/tests/depth.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ScoreDepthPixels/512` | CPU | 3.098 ms | 565.31 µs | 3.098 ms | 84,622,296 |
| `ScoreDepthPixels/2048` | CPU | 40.892 ms | 5.829 ms | 40.954 ms | 102,571,424 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Depth.KeepPixelLocationAndWeightByValidPairs` | 16.46 µs | 3.60 µs |
| `Depth.RejectRelativeScaleAndTruncatedGrid` | 14.35 µs | 140.0 ns |
| `Depth.RequirePinnedCalibrationAndReportMissingDepth` | 8.46 µs | 10.0 ns |

</details>

### detect

[Benchmark](../../../apps/evaluator/benches/detect.cpp) · [Correctness tests](../../../apps/evaluator/tests/detect.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `MatchDetections/1024` | CPU | 322.67 µs | 83.21 µs | 322.69 µs | 3,173,480 |
| `MatchDetections/16384` | CPU | 6.581 ms | 1.021 ms | 6.581 ms | 2,489,454 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Detect.CountEmptyImagesAndIgnoredCrowds` | 55.91 µs | 41.0 ns |
| `Detect.DisjointHeightsKeepTheirFootprint` | 115.60 µs | 291.0 ns |
| `Detect.RotatedPolygonAndSparseInstanceOverlap` | 193.47 µs | 702.0 ns |

</details>

### evidence

[Benchmark](../../../apps/evaluator/benches/evidence.cpp) · [Correctness tests](../../../apps/evaluator/tests/evidence.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `FreezeDetections/1024` | CPU | 211.27 µs | 20.31 µs | 211.25 µs | 4,846,828 |
| `FreezeDetections/16384` | CPU | 5.097 ms | 608.34 µs | 5.097 ms | 3,214,367 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Evidence.FreezeOtherSideIncludingEmptyImages` | 50.86 µs | 2.50 µs |
| `Evidence.RejectBadGeometryWithoutCandidates` | 44.04 µs | 1.07 µs |
| `Evidence.PolygonHolesReduceOverlapAndSamplesNeverCrossMatch` | 448.22 µs | 13.19 µs |

</details>

### pose

[Benchmark](../../../apps/evaluator/benches/pose.cpp) · [Correctness tests](../../../apps/evaluator/tests/pose.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ScoreVisibleJoints/4096` | CPU | 852.27 µs | 90.99 µs | 852.25 µs | 4,805,979 |
| `ScoreVisibleJoints/65536` | CPU | 14.508 ms | 1.091 ms | 14.508 ms | 4,517,143 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Pose.MissingAndOccludedLandmarksHaveDifferentDenominators` | 28.68 µs | 4.08 µs |
| `Pose.KeepSpatialUnitsAndRejectRepeatedSubjects` | 24.82 µs | 40.0 ns |

</details>

### protocol

[Benchmark](../../../apps/evaluator/benches/protocol.cpp) · [Correctness tests](../../../apps/evaluator/tests/protocol.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `CheckVocabulary/4096` | CPU | 2.80 µs | 271.4 ns | 2.80 µs | 1,463,537,388 |
| `CheckVocabulary/65536` | CPU | 51.00 µs | 3.03 µs | 51.25 µs | 1,284,945,341 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Protocol.PinUnitsAndVocabulary` | 13.40 µs | 1.24 µs |
| `Protocol.RejectAmbiguousClassesAndDegenerateCutoffs` | 15.64 µs | 1.34 µs |

</details>

### roster

[Benchmark](../../../apps/evaluator/benches/roster.cpp) · [Correctness tests](../../../apps/evaluator/tests/roster.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `IndexSamples/4096` | CPU | 127.94 µs | 13.95 µs | 127.94 µs | 32,013,889 |
| `IndexSamples/65536` | CPU | 5.028 ms | 442.01 µs | 5.028 ms | 13,033,613 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Roster.DatasetQualifiedIdsIncludeNegatives` | 15.51 µs | 472.0 ns |
| `Roster.RevisionChangesDoNotRemoveLeakage` | 12.47 µs | 560.0 ns |

</details>

### segment

[Benchmark](../../../apps/evaluator/benches/segment.cpp) · [Correctness tests](../../../apps/evaluator/tests/segment.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ScoreVoxelMasks/4096` | CPU | 10.80 µs | 601.2 ns | 10.80 µs | 379,367,737 |
| `ScoreVoxelMasks/65536` | CPU | 173.62 µs | 8.42 µs | 173.62 µs | 377,475,164 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Segment.WeightSamplesAndCellsSeparately` | 31.44 µs | 311.0 ns |
| `Segment.CheckOrderAndSparseScratchCap` | 22.97 µs | 1.71 µs |

</details>

### slice

[Benchmark](../../../apps/evaluator/benches/slice.cpp) · [Correctness tests](../../../apps/evaluator/tests/slice.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `SelectBoxArea/1024` | CPU | 290.44 µs | 22.59 µs | 290.44 µs | 3,525,652 |
| `SelectBoxArea/16384` | CPU | 7.423 ms | 553.72 µs | 7.423 ms | 2,207,078 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Slice.HalfOpenAreaAndOriginalDatasetKeys` | 77.98 µs | 1.04 µs |
| `Slice.HumanAttributionNeverInfersCausesFromCounts` | 54.85 µs | 2.46 µs |

</details>

### threshold

[Benchmark](../../../apps/evaluator/benches/threshold.cpp) · [Correctness tests](../../../apps/evaluator/tests/threshold.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `FitValidationThreshold/1024` | CPU | 18.61 µs | 1.49 µs | 18.61 µs | 55,017,489 |
| `FitValidationThreshold/16384` | CPU | 654.69 µs | 49.94 µs | 654.64 µs | 25,025,536 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Threshold.FreezeValidationDecisionBeforeTest` | 205.76 µs | 4.91 µs |
| `Threshold.CalibrationUsesOnlyCompleteScores` | 72.42 µs | 240.0 ns |
| `Threshold.RejectAllRemainsDifferentFromScoreOne` | 50.69 µs | 801.0 ns |

</details>

### track

[Benchmark](../../../apps/evaluator/benches/track.cpp) · [Correctness tests](../../../apps/evaluator/tests/track.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ScoreLongTrack/1024` | CPU | 210.57 µs | 14.98 µs | 210.58 µs | 4,862,989 |
| `ScoreLongTrack/16384` | CPU | 3.500 ms | 387.77 µs | 3.500 ms | 4,680,768 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Track.RestoreTimelineAndResetOnCuts` | 161.69 µs | 10.47 µs |
| `Track.RequireSceneBoundariesAndCompleteTimeline` | 23.60 µs | 60.0 ns |
| `Track.MissingViewCannotContainAnIgnoredReference` | 22.66 µs | 270.0 ns |

</details>

[All reports](../README.md) · [Reproduce locally](../../../benches/README.md)

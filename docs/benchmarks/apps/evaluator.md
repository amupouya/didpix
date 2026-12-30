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
| `AttributeMisses/1024` | CPU | 354.87 µs | 3.08 µs | 354.87 µs | 2,885,592 |
| `AttributeMisses/16384` | CPU | 13.142 ms | 487.97 µs | 13.142 ms | 1,246,667 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Compare.AttributeLabelCorrectionThenModelRegression` | 76.17 µs | 1.59 µs |
| `Compare.IdenticalModelTokenCannotHideRemovedPrediction` | 57.92 µs | 20.0 ns |

</details>

### confusion

[Benchmark](../../../apps/evaluator/benches/confusion.cpp) · [Correctness tests](../../../apps/evaluator/tests/confusion.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `IndexPixels/64` | CPU | 2.76 µs | 135.8 ns | 2.76 µs | 23,205,357 |
| `IndexPixels/4096` | CPU | 116.55 µs | 1.84 µs | 116.54 µs | 35,143,500 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Confusion.NavigatePastPreviewAndPreserveAbstention` | 50.65 µs | 3.60 µs |
| `Confusion.RejectDuplicateOrForeignElements` | 40.16 µs | 40.0 ns |
| `Confusion.PaginateLargeCellsAndRequireExplicitSampleAbsence` | 5.384 ms | 73.86 µs |

</details>

### curve

[Benchmark](../../../apps/evaluator/benches/curve.cpp) · [Correctness tests](../../../apps/evaluator/tests/curve.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `AveragePrecisionGrid/1024` | CPU | 583.60 µs | 13.22 µs | 584.27 µs | 1,754,633 |
| `AveragePrecisionGrid/16384` | CPU | 12.070 ms | 126.89 µs | 12.071 ms | 1,357,455 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Curve.AverageAcrossLevelsBeforeDisplayCutoff` | 58.85 µs | 671.0 ns |
| `Curve.RefuseFilteredPredictionsAndUnorderedGrids` | 73.37 µs | 1.01 µs |
| `Curve.CancellationAndResourceLimits` | 60.52 µs | 200.0 ns |

</details>

### depth

[Benchmark](../../../apps/evaluator/benches/depth.cpp) · [Correctness tests](../../../apps/evaluator/tests/depth.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ScoreDepthPixels/512` | CPU | 3.354 ms | 51.17 µs | 3.355 ms | 78,150,224 |
| `ScoreDepthPixels/2048` | CPU | 54.314 ms | 259.35 µs | 54.332 ms | 77,223,215 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Depth.KeepPixelLocationAndWeightByValidPairs` | 13.84 µs | 231.0 ns |
| `Depth.RejectRelativeScaleAndTruncatedGrid` | 17.25 µs | 201.0 ns |
| `Depth.RequirePinnedCalibrationAndReportMissingDepth` | 9.81 µs | 30.0 ns |

</details>

### detect

[Benchmark](../../../apps/evaluator/benches/detect.cpp) · [Correctness tests](../../../apps/evaluator/tests/detect.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `MatchDetections/1024` | CPU | 353.54 µs | 10.87 µs | 353.52 µs | 2,896,412 |
| `MatchDetections/16384` | CPU | 8.959 ms | 1.323 ms | 8.959 ms | 1,828,783 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Detect.CountEmptyImagesAndIgnoredCrowds` | 67.87 µs | 130.0 ns |
| `Detect.DisjointHeightsKeepTheirFootprint` | 119.85 µs | 531.0 ns |
| `Detect.RotatedPolygonAndSparseInstanceOverlap` | 237.09 µs | 400.0 ns |

</details>

### evidence

[Benchmark](../../../apps/evaluator/benches/evidence.cpp) · [Correctness tests](../../../apps/evaluator/tests/evidence.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `FreezeDetections/1024` | CPU | 276.28 µs | 13.38 µs | 276.25 µs | 3,706,350 |
| `FreezeDetections/16384` | CPU | 8.643 ms | 237.85 µs | 8.657 ms | 1,895,684 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Evidence.FreezeOtherSideIncludingEmptyImages` | 55.44 µs | 451.0 ns |
| `Evidence.RejectBadGeometryWithoutCandidates` | 56.24 µs | 171.0 ns |
| `Evidence.PolygonHolesReduceOverlapAndSamplesNeverCrossMatch` | 453.91 µs | 8.26 µs |

</details>

### pose

[Benchmark](../../../apps/evaluator/benches/pose.cpp) · [Correctness tests](../../../apps/evaluator/tests/pose.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ScoreVisibleJoints/4096` | CPU | 1.322 ms | 185.26 µs | 1.322 ms | 3,099,070 |
| `ScoreVisibleJoints/65536` | CPU | 18.306 ms | 683.93 µs | 18.306 ms | 3,580,010 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Pose.MissingAndOccludedLandmarksHaveDifferentDenominators` | 22.89 µs | 51.0 ns |
| `Pose.KeepSpatialUnitsAndRejectRepeatedSubjects` | 26.51 µs | 140.0 ns |

</details>

### protocol

[Benchmark](../../../apps/evaluator/benches/protocol.cpp) · [Correctness tests](../../../apps/evaluator/tests/protocol.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `CheckVocabulary/4096` | CPU | 4.65 µs | 294.2 ns | 4.66 µs | 880,019,023 |
| `CheckVocabulary/65536` | CPU | 73.92 µs | 7.98 µs | 73.92 µs | 886,570,306 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Protocol.PinUnitsAndVocabulary` | 15.48 µs | 250.0 ns |
| `Protocol.RejectAmbiguousClassesAndDegenerateCutoffs` | 15.76 µs | 110.0 ns |

</details>

### roster

[Benchmark](../../../apps/evaluator/benches/roster.cpp) · [Correctness tests](../../../apps/evaluator/tests/roster.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `IndexSamples/4096` | CPU | 159.30 µs | 8.02 µs | 159.29 µs | 25,712,090 |
| `IndexSamples/65536` | CPU | 5.557 ms | 169.96 µs | 5.557 ms | 11,793,625 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Roster.DatasetQualifiedIdsIncludeNegatives` | 17.28 µs | 180.0 ns |
| `Roster.RevisionChangesDoNotRemoveLeakage` | 15.93 µs | 20.0 ns |

</details>

### segment

[Benchmark](../../../apps/evaluator/benches/segment.cpp) · [Correctness tests](../../../apps/evaluator/tests/segment.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ScoreVoxelMasks/4096` | CPU | 14.98 µs | 309.8 ns | 14.97 µs | 273,520,670 |
| `ScoreVoxelMasks/65536` | CPU | 261.09 µs | 27.95 µs | 275.91 µs | 251,013,022 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Segment.WeightSamplesAndCellsSeparately` | 30.93 µs | 261.0 ns |
| `Segment.CheckOrderAndSparseScratchCap` | 25.07 µs | 131.0 ns |

</details>

### slice

[Benchmark](../../../apps/evaluator/benches/slice.cpp) · [Correctness tests](../../../apps/evaluator/tests/slice.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `SelectBoxArea/1024` | CPU | 416.52 µs | 15.89 µs | 416.52 µs | 2,458,463 |
| `SelectBoxArea/16384` | CPU | 8.974 ms | 320.15 µs | 8.974 ms | 1,825,692 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Slice.HalfOpenAreaAndOriginalDatasetKeys` | 87.39 µs | 962.0 ns |
| `Slice.HumanAttributionNeverInfersCausesFromCounts` | 64.28 µs | 761.0 ns |

</details>

### threshold

[Benchmark](../../../apps/evaluator/benches/threshold.cpp) · [Correctness tests](../../../apps/evaluator/tests/threshold.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `FitValidationThreshold/1024` | CPU | 22.39 µs | 514.4 ns | 22.39 µs | 45,728,591 |
| `FitValidationThreshold/16384` | CPU | 724.75 µs | 36.56 µs | 724.74 µs | 22,606,516 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Threshold.FreezeValidationDecisionBeforeTest` | 188.86 µs | 221.0 ns |
| `Threshold.CalibrationUsesOnlyCompleteScores` | 72.50 µs | 1.02 µs |
| `Threshold.RejectAllRemainsDifferentFromScoreOne` | 59.43 µs | 2.15 µs |

</details>

### track

[Benchmark](../../../apps/evaluator/benches/track.cpp) · [Correctness tests](../../../apps/evaluator/tests/track.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ScoreLongTrack/1024` | CPU | 265.81 µs | 5.83 µs | 265.80 µs | 3,852,368 |
| `ScoreLongTrack/16384` | CPU | 4.420 ms | 55.14 µs | 4.420 ms | 3,706,515 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Track.RestoreTimelineAndResetOnCuts` | 119.03 µs | 441.0 ns |
| `Track.RequireSceneBoundariesAndCompleteTimeline` | 29.25 µs | 121.0 ns |
| `Track.MissingViewCannotContainAnIgnoredReference` | 27.61 µs | 10.0 ns |

</details>

[All reports](../README.md) · [Reproduce locally](../../../benches/README.md)

# evaluator · workflows

<!-- current:start -->
[Current suite](../README.md#current-suite) · [Measurement method](../README.md#current-method)

## Current run

**13 file pairs · 26 kernel cases · 33 scenarios**. Open a file to see its results. CUDA marks cases taken from the GPU-enabled build.

<details>
<summary>compare.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/evaluator/benches/compare.cpp) · [Tests](../../../apps/evaluator/tests/compare.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `AttributeMisses/1024` | cpu | 315.599 µs | 5.998 µs | 315.593 µs | 3,244,622.7 |
| `AttributeMisses/16384` | cpu | 8.332 ms | 550.976 µs | 8.338 ms | 1,966,449.1 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Compare.AttributeLabelCorrectionThenModelRegression` | 63.610 µs | 371.000 ns |
| `Compare.IdenticalModelTokenCannotHideRemovedPrediction` | 51.837 µs | 4.989 µs |

</details>

<details>
<summary>confusion.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../apps/evaluator/benches/confusion.cpp) · [Tests](../../../apps/evaluator/tests/confusion.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `IndexPixels/64` | cpu | 2.254 µs | 102.728 ns | 2.254 µs | 28,396,767.1 |
| `IndexPixels/4096` | cpu | 91.123 µs | 3.866 µs | 91.115 µs | 44,950,269.2 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Confusion.NavigatePastPreviewAndPreserveAbstention` | 41.829 µs | 2.565 µs |
| `Confusion.RejectDuplicateOrForeignElements` | 32.872 µs | 301.000 ns |
| `Confusion.PaginateLargeCellsAndRequireExplicitSampleAbsence` | 4.756 ms | 334.561 µs |

</details>

<details>
<summary>curve.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../apps/evaluator/benches/curve.cpp) · [Tests](../../../apps/evaluator/tests/curve.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `AveragePrecisionGrid/1024` | cpu | 455.582 µs | 22.226 µs | 455.599 µs | 2,247,676.9 |
| `AveragePrecisionGrid/16384` | cpu | 10.997 ms | 860.283 µs | 10.997 ms | 1,489,829.7 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Curve.AverageAcrossLevelsBeforeDisplayCutoff` | 53.641 µs | 3.206 µs |
| `Curve.RefuseFilteredPredictionsAndUnorderedGrids` | 61.456 µs | 1.011 µs |
| `Curve.CancellationAndResourceLimits` | 50.595 µs | 480.000 ns |

</details>

<details>
<summary>depth.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../apps/evaluator/benches/depth.cpp) · [Tests](../../../apps/evaluator/tests/depth.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ScoreDepthPixels/512` | cpu | 3.131 ms | 474.114 µs | 3.132 ms | 83,738,052.0 |
| `ScoreDepthPixels/2048` | cpu | 43.887 ms | 2.371 ms | 44.725 ms | 95,569,952.0 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Depth.KeepPixelLocationAndWeightByValidPairs` | 12.193 µs | 621.000 ns |
| `Depth.RejectRelativeScaleAndTruncatedGrid` | 14.287 µs | 772.000 ns |
| `Depth.RequirePinnedCalibrationAndReportMissingDepth` | 8.226 µs | 552.000 ns |

</details>

<details>
<summary>detect.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../apps/evaluator/benches/detect.cpp) · [Tests](../../../apps/evaluator/tests/detect.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `MatchDetections/1024` | cpu | 273.365 µs | 7.707 µs | 273.347 µs | 3,745,912.1 |
| `MatchDetections/16384` | cpu | 6.835 ms | 65.182 µs | 6.834 ms | 2,397,246.1 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Detect.CountEmptyImagesAndIgnoredCrowds` | 64.983 µs | 3.867 µs |
| `Detect.DisjointHeightsKeepTheirFootprint` | 115.047 µs | 1.102 µs |
| `Detect.RotatedPolygonAndSparseInstanceOverlap` | 203.735 µs | 3.197 µs |

</details>

<details>
<summary>evidence.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../apps/evaluator/benches/evidence.cpp) · [Tests](../../../apps/evaluator/tests/evidence.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `FreezeDetections/1024` | cpu | 231.068 µs | 6.313 µs | 231.048 µs | 4,431,596.9 |
| `FreezeDetections/16384` | cpu | 5.567 ms | 265.970 µs | 5.567 ms | 2,943,237.8 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Evidence.FreezeOtherSideIncludingEmptyImages` | 48.532 µs | 1.542 µs |
| `Evidence.RejectBadGeometryWithoutCandidates` | 46.748 µs | 2.915 µs |
| `Evidence.PolygonHolesReduceOverlapAndSamplesNeverCrossMatch` | 411.166 µs | 23.014 µs |

</details>

<details>
<summary>pose.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/evaluator/benches/pose.cpp) · [Tests](../../../apps/evaluator/tests/pose.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ScoreVisibleJoints/4096` | cpu | 903.977 µs | 71.619 µs | 905.342 µs | 4,531,087.3 |
| `ScoreVisibleJoints/65536` | cpu | 14.672 ms | 328.178 µs | 14.673 ms | 4,466,671.2 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Pose.MissingAndOccludedLandmarksHaveDifferentDenominators` | 20.399 µs | 480.000 ns |
| `Pose.KeepSpatialUnitsAndRejectRepeatedSubjects` | 22.502 µs | 571.000 ns |

</details>

<details>
<summary>protocol.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/evaluator/benches/protocol.cpp) · [Tests](../../../apps/evaluator/tests/protocol.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `CheckVocabulary/4096` | cpu | 2.808 µs | 228.292 ns | 2.808 µs | 1,458,487,070.7 |
| `CheckVocabulary/65536` | cpu | 44.955 µs | 2.558 µs | 44.989 µs | 1,457,814,274.3 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Protocol.PinUnitsAndVocabulary` | 12.063 µs | 81.000 ns |
| `Protocol.RejectAmbiguousClassesAndDegenerateCutoffs` | 11.973 µs | 90.000 ns |

</details>

<details>
<summary>roster.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/evaluator/benches/roster.cpp) · [Tests](../../../apps/evaluator/tests/roster.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `IndexSamples/4096` | cpu | 130.003 µs | 14.816 µs | 129.991 µs | 31,507,071.8 |
| `IndexSamples/65536` | cpu | 5.093 ms | 448.167 µs | 5.093 ms | 12,866,794.9 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Roster.DatasetQualifiedIdsIncludeNegatives` | 14.377 µs | 571.000 ns |
| `Roster.RevisionChangesDoNotRemoveLeakage` | 12.143 µs | 371.000 ns |

</details>

<details>
<summary>segment.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/evaluator/benches/segment.cpp) · [Tests](../../../apps/evaluator/tests/segment.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ScoreVoxelMasks/4096` | cpu | 12.641 µs | 836.348 ns | 12.903 µs | 324,028,458.5 |
| `ScoreVoxelMasks/65536` | cpu | 182.985 µs | 1.104 µs | 182.984 µs | 358,148,618.7 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Segment.WeightSamplesAndCellsSeparately` | 27.412 µs | 40.000 ns |
| `Segment.CheckOrderAndSparseScratchCap` | 20.799 µs | 81.000 ns |

</details>

<details>
<summary>slice.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/evaluator/benches/slice.cpp) · [Tests](../../../apps/evaluator/tests/slice.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `SelectBoxArea/1024` | cpu | 302.915 µs | 6.258 µs | 302.902 µs | 3,380,490.4 |
| `SelectBoxArea/16384` | cpu | 7.297 ms | 265.975 µs | 7.297 ms | 2,245,180.4 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Slice.HalfOpenAreaAndOriginalDatasetKeys` | 96.292 µs | 9.327 µs |
| `Slice.HumanAttributionNeverInfersCausesFromCounts` | 56.627 µs | 2.665 µs |

</details>

<details>
<summary>threshold.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../apps/evaluator/benches/threshold.cpp) · [Tests](../../../apps/evaluator/tests/threshold.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `FitValidationThreshold/1024` | cpu | 18.779 µs | 448.301 ns | 18.778 µs | 54,528,780.1 |
| `FitValidationThreshold/16384` | cpu | 590.738 µs | 12.011 µs | 590.730 µs | 27,734,807.6 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Threshold.FreezeValidationDecisionBeforeTest` | 159.361 µs | 1.523 µs |
| `Threshold.CalibrationUsesOnlyCompleteScores` | 59.933 µs | 791.000 ns |
| `Threshold.RejectAllRemainsDifferentFromScoreOne` | 49.383 µs | 120.000 ns |

</details>

<details>
<summary>track.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../apps/evaluator/benches/track.cpp) · [Tests](../../../apps/evaluator/tests/track.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ScoreLongTrack/1024` | cpu | 186.526 µs | 11.815 µs | 186.514 µs | 5,489,856.6 |
| `ScoreLongTrack/16384` | cpu | 3.258 ms | 118.636 µs | 3.258 ms | 5,029,161.2 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Track.RestoreTimelineAndResetOnCuts` | 101.682 µs | 481.000 ns |
| `Track.RequireSceneBoundariesAndCompleteTimeline` | 23.615 µs | 341.000 ns |
| `Track.MissingViewCannotContainAnIgnoredReference` | 23.054 µs | 211.000 ns |

</details>

## Earlier measurements
<!-- current:end -->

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

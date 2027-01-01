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
| `AttributeMisses/1024` | cpu | 285.196 µs | 33.431 µs | 285.200 µs | 3,590,515.5 |
| `AttributeMisses/16384` | cpu | 9.636 ms | 1.756 ms | 9.644 ms | 1,700,296.7 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Compare.AttributeLabelCorrectionThenModelRegression` | 58.992 µs | 1.283 µs |
| `Compare.IdenticalModelTokenCannotHideRemovedPrediction` | 43.072 µs | 111.000 ns |

</details>

<details>
<summary>confusion.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../apps/evaluator/benches/confusion.cpp) · [Tests](../../../apps/evaluator/tests/confusion.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `IndexPixels/64` | cpu | 1.888 µs | 31.272 ns | 1.890 µs | 33,890,335.7 |
| `IndexPixels/4096` | cpu | 89.244 µs | 9.363 µs | 89.238 µs | 45,896,395.2 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Confusion.NavigatePastPreviewAndPreserveAbstention` | 31.740 µs | 60.000 ns |
| `Confusion.RejectDuplicateOrForeignElements` | 29.054 µs | 430.000 ns |
| `Confusion.PaginateLargeCellsAndRequireExplicitSampleAbsence` | 3.691 ms | 73.929 µs |

</details>

<details>
<summary>curve.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../apps/evaluator/benches/curve.cpp) · [Tests](../../../apps/evaluator/tests/curve.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `AveragePrecisionGrid/1024` | cpu | 428.699 µs | 19.564 µs | 428.701 µs | 2,388,624.7 |
| `AveragePrecisionGrid/16384` | cpu | 9.544 ms | 781.344 µs | 9.543 ms | 1,716,729.7 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Curve.AverageAcrossLevelsBeforeDisplayCutoff` | 42.330 µs | 191.000 ns |
| `Curve.RefuseFilteredPredictionsAndUnorderedGrids` | 55.334 µs | 450.000 ns |
| `Curve.CancellationAndResourceLimits` | 47.529 µs | 1.673 µs |

</details>

<details>
<summary>depth.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../apps/evaluator/benches/depth.cpp) · [Tests](../../../apps/evaluator/tests/depth.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ScoreDepthPixels/512` | cpu | 2.557 ms | 306.539 µs | 2.559 ms | 102,520,187.6 |
| `ScoreDepthPixels/2048` | cpu | 42.572 ms | 5.516 ms | 42.574 ms | 98,522,793.7 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Depth.KeepPixelLocationAndWeightByValidPairs` | 11.202 µs | 191.000 ns |
| `Depth.RejectRelativeScaleAndTruncatedGrid` | 12.614 µs | 622.000 ns |
| `Depth.RequirePinnedCalibrationAndReportMissingDepth` | 7.174 µs | 111.000 ns |

</details>

<details>
<summary>detect.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../apps/evaluator/benches/detect.cpp) · [Tests](../../../apps/evaluator/tests/detect.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `MatchDetections/1024` | cpu | 244.917 µs | 13.186 µs | 244.898 µs | 4,181,003.1 |
| `MatchDetections/16384` | cpu | 6.089 ms | 431.271 µs | 6.090 ms | 2,690,735.0 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Detect.CountEmptyImagesAndIgnoredCrowds` | 49.483 µs | 731.000 ns |
| `Detect.DisjointHeightsKeepTheirFootprint` | 92.344 µs | 160.000 ns |
| `Detect.RotatedPolygonAndSparseInstanceOverlap` | 186.341 µs | 1.754 µs |

</details>

<details>
<summary>evidence.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../apps/evaluator/benches/evidence.cpp) · [Tests](../../../apps/evaluator/tests/evidence.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `FreezeDetections/1024` | cpu | 236.135 µs | 23.662 µs | 236.284 µs | 4,336,511.1 |
| `FreezeDetections/16384` | cpu | 6.916 ms | 764.580 µs | 6.931 ms | 2,369,170.2 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Evidence.FreezeOtherSideIncludingEmptyImages` | 41.819 µs | 251.000 ns |
| `Evidence.RejectBadGeometryWithoutCandidates` | 39.875 µs | 61.000 ns |
| `Evidence.PolygonHolesReduceOverlapAndSamplesNeverCrossMatch` | 343.217 µs | 801.000 ns |

</details>

<details>
<summary>pose.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/evaluator/benches/pose.cpp) · [Tests](../../../apps/evaluator/tests/pose.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ScoreVisibleJoints/4096` | cpu | 809.630 µs | 43.643 µs | 809.547 µs | 5,059,101.6 |
| `ScoreVisibleJoints/65536` | cpu | 13.403 ms | 398.770 µs | 13.403 ms | 4,889,535.6 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Pose.MissingAndOccludedLandmarksHaveDifferentDenominators` | 17.333 µs | 721.000 ns |
| `Pose.KeepSpatialUnitsAndRejectRepeatedSubjects` | 20.258 µs | 311.000 ns |

</details>

<details>
<summary>protocol.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/evaluator/benches/protocol.cpp) · [Tests](../../../apps/evaluator/tests/protocol.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `CheckVocabulary/4096` | cpu | 2.758 µs | 208.234 ns | 2.821 µs | 1,485,125,393.5 |
| `CheckVocabulary/65536` | cpu | 50.418 µs | 4.475 µs | 50.414 µs | 1,299,844,025.6 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Protocol.PinUnitsAndVocabulary` | 11.121 µs | 80.000 ns |
| `Protocol.RejectAmbiguousClassesAndDegenerateCutoffs` | 11.061 µs | 170.000 ns |

</details>

<details>
<summary>roster.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/evaluator/benches/roster.cpp) · [Tests](../../../apps/evaluator/tests/roster.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `IndexSamples/4096` | cpu | 126.628 µs | 16.332 µs | 126.613 µs | 32,346,650.0 |
| `IndexSamples/65536` | cpu | 4.639 ms | 566.322 µs | 4.638 ms | 14,128,521.1 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Roster.DatasetQualifiedIdsIncludeNegatives` | 12.133 µs | 140.000 ns |
| `Roster.RevisionChangesDoNotRemoveLeakage` | 10.891 µs | 131.000 ns |

</details>

<details>
<summary>segment.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/evaluator/benches/segment.cpp) · [Tests](../../../apps/evaluator/tests/segment.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ScoreVoxelMasks/4096` | cpu | 10.728 µs | 230.505 ns | 10.727 µs | 381,787,035.0 |
| `ScoreVoxelMasks/65536` | cpu | 170.473 µs | 3.308 µs | 170.468 µs | 384,436,981.9 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Segment.WeightSamplesAndCellsSeparately` | 23.053 µs | 873.000 ns |
| `Segment.CheckOrderAndSparseScratchCap` | 18.194 µs | 150.000 ns |

</details>

<details>
<summary>slice.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/evaluator/benches/slice.cpp) · [Tests](../../../apps/evaluator/tests/slice.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `SelectBoxArea/1024` | cpu | 294.506 µs | 31.937 µs | 294.532 µs | 3,477,003.9 |
| `SelectBoxArea/16384` | cpu | 6.734 ms | 720.129 µs | 6.734 ms | 2,433,185.8 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Slice.HalfOpenAreaAndOriginalDatasetKeys` | 97.063 µs | 5.661 µs |
| `Slice.HumanAttributionNeverInfersCausesFromCounts` | 49.524 µs | 81.000 ns |

</details>

<details>
<summary>threshold.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../apps/evaluator/benches/threshold.cpp) · [Tests](../../../apps/evaluator/tests/threshold.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `FitValidationThreshold/1024` | cpu | 18.241 µs | 188.884 ns | 18.240 µs | 56,136,621.1 |
| `FitValidationThreshold/16384` | cpu | 587.648 µs | 96.276 µs | 587.651 µs | 27,880,613.2 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Threshold.FreezeValidationDecisionBeforeTest` | 144.523 µs | 1.363 µs |
| `Threshold.CalibrationUsesOnlyCompleteScores` | 55.285 µs | 81.000 ns |
| `Threshold.RejectAllRemainsDifferentFromScoreOne` | 44.664 µs | 190.000 ns |

</details>

<details>
<summary>track.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../apps/evaluator/benches/track.cpp) · [Tests](../../../apps/evaluator/tests/track.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ScoreLongTrack/1024` | cpu | 185.307 µs | 8.035 µs | 185.308 µs | 5,525,970.0 |
| `ScoreLongTrack/16384` | cpu | 4.049 ms | 865.492 µs | 4.106 ms | 4,046,769.4 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Track.RestoreTimelineAndResetOnCuts` | 96.202 µs | 3.367 µs |
| `Track.RequireSceneBoundariesAndCompleteTimeline` | 22.182 µs | 531.000 ns |
| `Track.MissingViewCannotContainAnIgnoredReference` | 21.090 µs | 40.000 ns |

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

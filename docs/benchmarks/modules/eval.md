# eval · modules

<!-- current:start -->
[Current suite](../README.md#current-suite) · [Measurement method](../README.md#current-method)

## Current run

**12 file pairs · 26 kernel cases · 30 scenarios**. Open a file to see its results. CUDA marks cases taken from the GPU-enabled build.

<details>
<summary>compare.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../modules/eval/benches/compare.cpp) · [Tests](../../../modules/eval/tests/compare.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `CompareLabelVersions/4096` | cpu | 1.827 ms | 205.774 µs | 1.826 ms | 2,242,430.2 |
| `CompareLabelVersions/65536` | cpu | 40.796 ms | 602.323 µs | 40.795 ms | 1,606,431.7 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Compare.CorrectedLabelsKeepTheModelAndExposeOriginalMiss` | 16.351 µs | 301.000 ns |
| `Compare.FixedPopulationAndProtocolRequired` | 13.546 µs | 131.000 ns |

</details>

<details>
<summary>confusion.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../modules/eval/benches/confusion.cpp) · [Tests](../../../modules/eval/tests/confusion.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `CountCells/64` | cpu | 900.163 ns | 32.618 ns | 900.097 ns | 71,098,266.5 |
| `CountCells/4096` | cpu | 43.281 µs | 4.126 µs | 43.277 µs | 94,636,509.5 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Confusion.VoidAndAbstentionKeepDifferentCounts` | 12.013 µs | 11.000 ns |
| `Confusion.SparseIdsAndEmptySelection` | 1.827 ms | 13.084 µs |

</details>

<details>
<summary>curve.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../modules/eval/benches/curve.cpp) · [Tests](../../../modules/eval/tests/curve.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `RecallGrid/4096` | cpu | 74.061 µs | 2.624 µs | 74.059 µs | 55,305,797.0 |
| `RecallGrid/65536` | cpu | 1.329 ms | 63.336 µs | 1.331 ms | 49,319,184.2 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Curve.PrecisionEnvelopeAndRecallGrid` | 40.957 µs | 300.000 ns |
| `Curve.TiedThresholdsAreAtomicAndMissingClassesAreExplicit` | 21.500 µs | 370.000 ns |
| `Curve.AllSixPredictionHitPatternsMatchIndependentRecallScan` | 1.576 ms | 17.292 µs |

</details>

<details>
<summary>depth.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../modules/eval/benches/depth.cpp) · [Tests](../../../modules/eval/tests/depth.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `DepthResiduals/65536` | cpu | 719.991 µs | 34.651 µs | 719.986 µs | 91,023,390.4 |
| `DepthResiduals/1048576` | cpu | 10.254 ms | 739.821 µs | 10.264 ms | 102,264,559.4 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Depth.MissingPredictionsReduceCoverageAndKeepOriginalPixel` | 3.657 µs | 40.000 ns |
| `Depth.NoMetricScaleIsNotAnEstimateInMeters` | 6.141 µs | 139.000 ns |

</details>

<details>
<summary>match.cpp · 4 kernels · 7 scenarios</summary>

[Benchmark](../../../modules/eval/benches/match.cpp) · [Tests](../../../modules/eval/tests/match.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `OrderedMatches/4096` | cpu | 985.387 µs | 36.192 µs | 986.552 µs | 4,156,741.5 |
| `OrderedMatches/65536` | cpu | 25.053 ms | 1.844 ms | 25.054 ms | 2,615,864.0 |
| `ReverseRanking/4096` | cpu | 1.069 ms | 39.943 µs | 1.069 ms | 3,830,077.9 |
| `ReverseRanking/65536` | cpu | 27.356 ms | 1.319 ms | 27.387 ms | 2,395,653.5 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Match.PositivePrecedesCrowdAndIgnoreIsSingleUse` | 14.968 µs | 221.000 ns |
| `Match.StableTiesFilteringAndClassIsolation` | 39.986 µs | 261.000 ns |
| `Match.EmptyAndOutOfRangeSimilarity` | 12.593 µs | 210.000 ns |
| `Match.SweepReusesScoresButReassignsReferencesAtEachThreshold` | 14.758 µs | 40.000 ns |
| `Match.CountsUnionIncludingExcludedSamplesAndRejectsCrossClassDuplicates` | 27.672 µs | 1.000 ns |
| `Match.IntervalFilteringKeepsLogicalBudgetButVisitsOnlyOverlappingColumns` | 7.914 ms | 187.754 µs |
| `Match.PrefixMaximaTiesAndCrowdsAgreeWithExhaustiveScoring` | 10.819 ms | 62.268 µs |

</details>

<details>
<summary>metric.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../modules/eval/benches/metric.cpp) · [Tests](../../../modules/eval/tests/metric.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `DetectionRates/4096` | cpu | 90.871 µs | 13.196 µs | 90.862 µs | 45,075,085.4 |
| `DetectionRates/65536` | cpu | 1.594 ms | 100.317 µs | 1.594 ms | 41,126,023.2 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Metric.CountsAndLargeValues` | 3.016 µs | 30.000 ns |
| `Metric.UndefinedAndZeroAreDistinct` | 5.661 µs | 221.000 ns |

</details>

<details>
<summary>overlap.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../modules/eval/benches/overlap.cpp) · [Tests](../../../modules/eval/tests/overlap.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `BoxSimilarity/4096` | cpu | 125.979 µs | 7.542 µs | 125.959 µs | 32,513,370.1 |
| `BoxSimilarity/65536` | cpu | 2.077 ms | 155.698 µs | 2.077 ms | 31,552,325.0 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Overlap.ImageCrowdAndRotation` | 19.918 µs | 131.000 ns |
| `Overlap.IdenticalFootprintsCanBeDisjointInHeight` | 56.687 µs | 1.683 µs |

</details>

<details>
<summary>pose.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../modules/eval/benches/pose.cpp) · [Tests](../../../modules/eval/tests/pose.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `LandmarkErrors/4096` | cpu | 281.442 µs | 16.342 µs | 281.404 µs | 14,553,606.9 |
| `LandmarkErrors/65536` | cpu | 4.804 ms | 200.075 µs | 4.804 ms | 13,642,179.0 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Pose.VisibleMissingAndOccludedLandmarks` | 10.550 µs | 250.000 ns |
| `Pose.MetricJointAndQuarterTurn` | 7.594 µs | 430.000 ns |

</details>

<details>
<summary>segment.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../modules/eval/benches/segment.cpp) · [Tests](../../../modules/eval/tests/segment.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `SegmentRows/4096` | cpu | 14.069 µs | 710.792 ns | 14.067 µs | 291,138,663.3 |
| `SegmentRows/65536` | cpu | 250.361 µs | 10.043 µs | 250.356 µs | 261,766,169.4 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Segment.VoidVoxelsAreRemovedOnBothSides` | 21.040 µs | 442.000 ns |
| `Segment.NoForegroundHasNoIoU` | 9.027 µs | 70.000 ns |

</details>

<details>
<summary>slice.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../modules/eval/benches/slice.cpp) · [Tests](../../../modules/eval/tests/slice.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `SliceByScene/4096` | cpu | 264.739 µs | 19.938 µs | 264.744 µs | 15,471,833.6 |
| `SliceByScene/65536` | cpu | 4.445 ms | 95.505 µs | 4.445 ms | 14,744,640.2 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Slice.RetainsEmptyFramesAndOriginalObjectsAtHalfOpenBounds` | 15.639 µs | 160.000 ns |
| `Slice.MissingMetadataIsNotSilentlyDropped` | 16.211 µs | 411.000 ns |

</details>

<details>
<summary>threshold.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../modules/eval/benches/threshold.cpp) · [Tests](../../../modules/eval/tests/threshold.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ChooseValidationCutoff/4096` | cpu | 17.841 µs | 1.865 µs | 17.837 µs | 229,583,698.4 |
| `ChooseValidationCutoff/65536` | cpu | 332.566 µs | 20.139 µs | 332.561 µs | 197,061,611.7 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Threshold.CostsChooseAtomicCutoffsWithoutUsingTestData` | 5.681 µs | 131.000 ns |
| `Threshold.EndpointBinsAndTiedConfidence` | 11.492 µs | 80.000 ns |

</details>

<details>
<summary>track.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../modules/eval/benches/track.cpp) · [Tests](../../../modules/eval/tests/track.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `MeasureTrackContinuity/4096` | cpu | 555.959 µs | 16.308 µs | 555.944 µs | 7,367,447.1 |
| `MeasureTrackContinuity/65536` | cpu | 9.553 ms | 189.195 µs | 9.554 ms | 6,860,156.4 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Track.GapAndCutControlIdentityChanges` | 15.098 µs | 160.000 ns |
| `Track.TimeAndSampleValidation` | 11.942 µs | 280.000 ns |

</details>

## Earlier measurements
<!-- current:end -->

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
| `CompareLabelVersions/4096` | CPU | 1.620 ms | 64.19 µs | 1.620 ms | 2,527,938 |
| `CompareLabelVersions/65536` | CPU | 40.658 ms | 3.262 ms | 40.658 ms | 1,611,887 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Compare.CorrectedLabelsKeepTheModelAndExposeOriginalMiss` | 18.94 µs | 191.0 ns |
| `Compare.FixedPopulationAndProtocolRequired` | 17.22 µs | 300.0 ns |

</details>

### confusion

[Benchmark](../../../modules/eval/benches/confusion.cpp) · [Correctness tests](../../../modules/eval/tests/confusion.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `CountCells/64` | CPU | 997.2 ns | 137.9 ns | 997.1 ns | 64,177,854 |
| `CountCells/4096` | CPU | 43.48 µs | 1.72 µs | 43.47 µs | 94,212,533 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Confusion.VoidAndAbstentionKeepDifferentCounts` | 10.25 µs | 881.0 ns |
| `Confusion.SparseIdsAndEmptySelection` | 1.544 ms | 78.47 µs |

</details>

### curve

[Benchmark](../../../modules/eval/benches/curve.cpp) · [Correctness tests](../../../modules/eval/tests/curve.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `RecallGrid/4096` | CPU | 75.18 µs | 5.23 µs | 75.18 µs | 54,485,954 |
| `RecallGrid/65536` | CPU | 1.365 ms | 33.55 µs | 1.365 ms | 47,995,231 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Curve.PrecisionEnvelopeAndRecallGrid` | 47.15 µs | 1.65 µs |
| `Curve.TiedThresholdsAreAtomicAndMissingClassesAreExplicit` | 32.81 µs | 7.49 µs |
| `Curve.AllSixPredictionHitPatternsMatchIndependentRecallScan` | 1.849 ms | 15.62 µs |

</details>

### depth

[Benchmark](../../../modules/eval/benches/depth.cpp) · [Correctness tests](../../../modules/eval/tests/depth.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `DepthResiduals/65536` | CPU | 598.85 µs | 30.75 µs | 599.26 µs | 109,436,414 |
| `DepthResiduals/1048576` | CPU | 10.633 ms | 1.687 ms | 10.633 ms | 98,613,719 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Depth.MissingPredictionsReduceCoverageAndKeepOriginalPixel` | 3.63 µs | 110.0 ns |
| `Depth.NoMetricScaleIsNotAnEstimateInMeters` | 6.32 µs | 331.0 ns |

</details>

### match

[Benchmark](../../../modules/eval/benches/match.cpp) · [Correctness tests](../../../modules/eval/tests/match.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `OrderedMatches/4096` | CPU | 1.006 ms | 120.57 µs | 1.006 ms | 4,070,337 |
| `OrderedMatches/65536` | CPU | 25.891 ms | 2.623 ms | 25.891 ms | 2,531,201 |
| `ReverseRanking/4096` | CPU | 1.038 ms | 84.36 µs | 1.038 ms | 3,944,621 |
| `ReverseRanking/65536` | CPU | 30.591 ms | 4.105 ms | 30.592 ms | 2,142,350 |

<details>
<summary>Debug scenarios (7)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Match.PositivePrecedesCrowdAndIgnoreIsSingleUse` | 15.85 µs | 10.0 ns |
| `Match.StableTiesFilteringAndClassIsolation` | 44.02 µs | 471.0 ns |
| `Match.EmptyAndOutOfRangeSimilarity` | 13.23 µs | 190.0 ns |
| `Match.SweepReusesScoresButReassignsReferencesAtEachThreshold` | 15.93 µs | 60.0 ns |
| `Match.CountsUnionIncludingExcludedSamplesAndRejectsCrossClassDuplicates` | 29.96 µs | 59.0 ns |
| `Match.IntervalFilteringKeepsLogicalBudgetButVisitsOnlyOverlappingColumns` | 8.375 ms | 4.88 µs |
| `Match.PrefixMaximaTiesAndCrowdsAgreeWithExhaustiveScoring` | 11.804 ms | 71.42 µs |

</details>

### metric

[Benchmark](../../../modules/eval/benches/metric.cpp) · [Correctness tests](../../../modules/eval/tests/metric.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `DetectionRates/4096` | CPU | 101.96 µs | 2.35 µs | 101.95 µs | 40,172,840 |
| `DetectionRates/65536` | CPU | 1.494 ms | 241.62 µs | 1.499 ms | 43,852,708 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Metric.CountsAndLargeValues` | 3.45 µs | 10.0 ns |
| `Metric.UndefinedAndZeroAreDistinct` | 6.91 µs | 261.0 ns |

</details>

### overlap

[Benchmark](../../../modules/eval/benches/overlap.cpp) · [Correctness tests](../../../modules/eval/tests/overlap.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `BoxSimilarity/4096` | CPU | 130.52 µs | 8.33 µs | 130.62 µs | 31,381,448 |
| `BoxSimilarity/65536` | CPU | 2.402 ms | 284.65 µs | 2.404 ms | 27,283,796 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Overlap.ImageCrowdAndRotation` | 20.93 µs | 721.0 ns |
| `Overlap.IdenticalFootprintsCanBeDisjointInHeight` | 58.19 µs | 1.84 µs |

</details>

### pose

[Benchmark](../../../modules/eval/benches/pose.cpp) · [Correctness tests](../../../modules/eval/tests/pose.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `LandmarkErrors/4096` | CPU | 301.05 µs | 19.99 µs | 301.03 µs | 13,605,868 |
| `LandmarkErrors/65536` | CPU | 5.032 ms | 245.59 µs | 5.032 ms | 13,025,127 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Pose.VisibleMissingAndOccludedLandmarks` | 10.45 µs | 450.0 ns |
| `Pose.MetricJointAndQuarterTurn` | 7.50 µs | 240.0 ns |

</details>

### segment

[Benchmark](../../../modules/eval/benches/segment.cpp) · [Correctness tests](../../../modules/eval/tests/segment.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `SegmentRows/4096` | CPU | 15.55 µs | 1.12 µs | 15.54 µs | 263,486,417 |
| `SegmentRows/65536` | CPU | 221.62 µs | 14.25 µs | 221.61 µs | 295,712,836 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Segment.VoidVoxelsAreRemovedOnBothSides` | 21.72 µs | 381.0 ns |
| `Segment.NoForegroundHasNoIoU` | 9.42 µs | 261.0 ns |

</details>

### slice

[Benchmark](../../../modules/eval/benches/slice.cpp) · [Correctness tests](../../../modules/eval/tests/slice.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `SliceByScene/4096` | CPU | 237.28 µs | 24.37 µs | 237.28 µs | 17,262,041 |
| `SliceByScene/65536` | CPU | 5.094 ms | 208.13 µs | 5.094 ms | 12,864,264 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Slice.RetainsEmptyFramesAndOriginalObjectsAtHalfOpenBounds` | 16.48 µs | 601.0 ns |
| `Slice.MissingMetadataIsNotSilentlyDropped` | 16.80 µs | 371.0 ns |

</details>

### threshold

[Benchmark](../../../modules/eval/benches/threshold.cpp) · [Correctness tests](../../../modules/eval/tests/threshold.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ChooseValidationCutoff/4096` | CPU | 20.14 µs | 3.43 µs | 20.15 µs | 203,389,758 |
| `ChooseValidationCutoff/65536` | CPU | 411.39 µs | 33.21 µs | 411.41 µs | 159,302,349 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Threshold.CostsChooseAtomicCutoffsWithoutUsingTestData` | 5.98 µs | 371.0 ns |
| `Threshold.EndpointBinsAndTiedConfidence` | 11.72 µs | 140.0 ns |

</details>

### track

[Benchmark](../../../modules/eval/benches/track.cpp) · [Correctness tests](../../../modules/eval/tests/track.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `MeasureTrackContinuity/4096` | CPU | 573.95 µs | 99.46 µs | 573.94 µs | 7,136,482 |
| `MeasureTrackContinuity/65536` | CPU | 8.991 ms | 266.99 µs | 8.990 ms | 7,289,381 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Track.GapAndCutControlIdentityChanges` | 15.32 µs | 270.0 ns |
| `Track.TimeAndSampleValidation` | 11.69 µs | 151.0 ns |

</details>

[All reports](../README.md) · [Reproduce locally](../../../benches/README.md)

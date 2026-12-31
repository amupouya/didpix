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
| `CompareLabelVersions/4096` | cpu | 2.447 ms | 127.751 µs | 2.575 ms | 1,673,737.0 |
| `CompareLabelVersions/65536` | cpu | 46.249 ms | 1.969 ms | 46.249 ms | 1,417,009.9 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Compare.CorrectedLabelsKeepTheModelAndExposeOriginalMiss` | 21.891 µs | 190.000 ns |
| `Compare.FixedPopulationAndProtocolRequired` | 18.615 µs | 240.000 ns |

</details>

<details>
<summary>confusion.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../modules/eval/benches/confusion.cpp) · [Tests](../../../modules/eval/tests/confusion.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `CountCells/64` | cpu | 1.016 µs | 7.751 ns | 1.016 µs | 62,973,796.6 |
| `CountCells/4096` | cpu | 47.191 µs | 1.147 µs | 47.188 µs | 86,795,703.1 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Confusion.VoidAndAbstentionKeepDifferentCounts` | 16.321 µs | 411.000 ns |
| `Confusion.SparseIdsAndEmptySelection` | 2.144 ms | 184.368 µs |

</details>

<details>
<summary>curve.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../modules/eval/benches/curve.cpp) · [Tests](../../../modules/eval/tests/curve.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `RecallGrid/4096` | cpu | 82.777 µs | 1.251 µs | 82.776 µs | 49,482,573.3 |
| `RecallGrid/65536` | cpu | 1.460 ms | 150.467 µs | 1.460 ms | 44,888,392.4 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Curve.PrecisionEnvelopeAndRecallGrid` | 95.580 µs | 11.362 µs |
| `Curve.TiedThresholdsAreAtomicAndMissingClassesAreExplicit` | 52.559 µs | 8.757 µs |
| `Curve.AllSixPredictionHitPatternsMatchIndependentRecallScan` | 3.062 ms | 11.391 µs |

</details>

<details>
<summary>depth.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../modules/eval/benches/depth.cpp) · [Tests](../../../modules/eval/tests/depth.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `DepthResiduals/65536` | cpu | 746.859 µs | 27.077 µs | 746.886 µs | 87,748,814.7 |
| `DepthResiduals/1048576` | cpu | 12.643 ms | 1.051 ms | 12.650 ms | 82,938,956.9 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Depth.MissingPredictionsReduceCoverageAndKeepOriginalPixel` | 4.308 µs | 110.000 ns |
| `Depth.NoMetricScaleIsNotAnEstimateInMeters` | 8.025 µs | 371.000 ns |

</details>

<details>
<summary>match.cpp · 4 kernels · 7 scenarios</summary>

[Benchmark](../../../modules/eval/benches/match.cpp) · [Tests](../../../modules/eval/tests/match.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `OrderedMatches/4096` | cpu | 1.161 ms | 76.464 µs | 1.172 ms | 3,527,743.5 |
| `OrderedMatches/65536` | cpu | 28.269 ms | 799.463 µs | 28.269 ms | 2,318,327.5 |
| `ReverseRanking/4096` | cpu | 1.305 ms | 4.877 µs | 1.306 ms | 3,138,233.0 |
| `ReverseRanking/65536` | cpu | 31.489 ms | 407.967 µs | 31.489 ms | 2,081,247.3 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Match.PositivePrecedesCrowdAndIgnoreIsSingleUse` | 19.547 µs | 481.000 ns |
| `Match.StableTiesFilteringAndClassIsolation` | 54.012 µs | 682.000 ns |
| `Match.EmptyAndOutOfRangeSimilarity` | 16.772 µs | 531.000 ns |
| `Match.SweepReusesScoresButReassignsReferencesAtEachThreshold` | 19.387 µs | 110.000 ns |
| `Match.CountsUnionIncludingExcludedSamplesAndRejectsCrossClassDuplicates` | 36.970 µs | 91.000 ns |
| `Match.IntervalFilteringKeepsLogicalBudgetButVisitsOnlyOverlappingColumns` | 9.344 ms | 378.004 µs |
| `Match.PrefixMaximaTiesAndCrowdsAgreeWithExhaustiveScoring` | 13.967 ms | 804.368 µs |

</details>

<details>
<summary>metric.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../modules/eval/benches/metric.cpp) · [Tests](../../../modules/eval/tests/metric.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `DetectionRates/4096` | cpu | 114.873 µs | 3.519 µs | 114.865 µs | 35,656,816.1 |
| `DetectionRates/65536` | cpu | 1.659 ms | 100.960 µs | 1.659 ms | 39,508,777.3 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Metric.CountsAndLargeValues` | 3.266 µs | 120.000 ns |
| `Metric.UndefinedAndZeroAreDistinct` | 6.883 µs | 420.000 ns |

</details>

<details>
<summary>overlap.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../modules/eval/benches/overlap.cpp) · [Tests](../../../modules/eval/tests/overlap.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `BoxSimilarity/4096` | cpu | 145.273 µs | 21.815 µs | 145.258 µs | 28,195,170.1 |
| `BoxSimilarity/65536` | cpu | 2.372 ms | 465.176 µs | 2.372 ms | 27,630,276.7 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Overlap.ImageCrowdAndRotation` | 32.140 µs | 872.000 ns |
| `Overlap.IdenticalFootprintsCanBeDisjointInHeight` | 70.743 µs | 8.446 µs |

</details>

<details>
<summary>pose.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../modules/eval/benches/pose.cpp) · [Tests](../../../modules/eval/tests/pose.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `LandmarkErrors/4096` | cpu | 326.585 µs | 9.676 µs | 326.555 µs | 12,541,915.4 |
| `LandmarkErrors/65536` | cpu | 5.355 ms | 373.285 µs | 5.355 ms | 12,238,501.4 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Pose.VisibleMissingAndOccludedLandmarks` | 12.775 µs | 282.000 ns |
| `Pose.MetricJointAndQuarterTurn` | 8.987 µs | 20.000 ns |

</details>

<details>
<summary>segment.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../modules/eval/benches/segment.cpp) · [Tests](../../../modules/eval/tests/segment.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `SegmentRows/4096` | cpu | 16.924 µs | 1.289 µs | 16.922 µs | 242,029,349.1 |
| `SegmentRows/65536` | cpu | 260.388 µs | 5.512 µs | 260.406 µs | 251,685,669.4 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Segment.VoidVoxelsAreRemovedOnBothSides` | 36.740 µs | 2.875 µs |
| `Segment.NoForegroundHasNoIoU` | 15.048 µs | 2.174 µs |

</details>

<details>
<summary>slice.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../modules/eval/benches/slice.cpp) · [Tests](../../../modules/eval/tests/slice.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `SliceByScene/4096` | cpu | 298.808 µs | 31.013 µs | 298.821 µs | 13,707,813.0 |
| `SliceByScene/65536` | cpu | 5.409 ms | 235.608 µs | 5.409 ms | 12,117,137.8 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Slice.RetainsEmptyFramesAndOriginalObjectsAtHalfOpenBounds` | 22.112 µs | 301.000 ns |
| `Slice.MissingMetadataIsNotSilentlyDropped` | 22.903 µs | 521.000 ns |

</details>

<details>
<summary>threshold.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../modules/eval/benches/threshold.cpp) · [Tests](../../../modules/eval/tests/threshold.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ChooseValidationCutoff/4096` | cpu | 22.028 µs | 675.221 ns | 22.027 µs | 185,944,553.8 |
| `ChooseValidationCutoff/65536` | cpu | 349.137 µs | 39.638 µs | 349.118 µs | 187,708,681.8 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Threshold.CostsChooseAtomicCutoffsWithoutUsingTestData` | 7.484 µs | 40.000 ns |
| `Threshold.EndpointBinsAndTiedConfidence` | 15.540 µs | 181.000 ns |

</details>

<details>
<summary>track.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../modules/eval/benches/track.cpp) · [Tests](../../../modules/eval/tests/track.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `MeasureTrackContinuity/4096` | cpu | 546.435 µs | 39.073 µs | 546.453 µs | 7,495,858.5 |
| `MeasureTrackContinuity/65536` | cpu | 13.682 ms | 1.464 ms | 13.683 ms | 4,790,078.8 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Track.GapAndCutControlIdentityChanges` | 17.954 µs | 40.000 ns |
| `Track.TimeAndSampleValidation` | 15.900 µs | 1.172 µs |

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

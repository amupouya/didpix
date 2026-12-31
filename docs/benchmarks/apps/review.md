# review · workflows

<!-- current:start -->
[Current suite](../README.md#current-suite) · [Measurement method](../README.md#current-method)

## Current run

**12 file pairs · 32 kernel cases · 39 scenarios**. Open a file to see its results. CUDA marks cases taken from the GPU-enabled build.

<details>
<summary>audit.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../apps/review/benches/audit.cpp) · [Tests](../../../apps/review/tests/audit.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `LookupReviewedRows/1024` | cpu | 2.633 µs | 197.610 ns | 2.636 µs | 388,930,891.0 |
| `LookupReviewedRows/16384` | cpu | 38.107 µs | 1.803 µs | 38.107 µs | 429,942,535.2 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Audit.TraceOriginalCellThroughCorrectionAndPreserveOmissions` | 66.345 µs | 661.000 ns |
| `Audit.RejectDuplicateOrForeignVisitsAndFindingIds` | 57.408 µs | 2.474 µs |
| `Audit.RejectModifiedEligibilityAndInflatedBudget` | 33.012 µs | 40.000 ns |

</details>

<details>
<summary>budget.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/review/benches/budget.cpp) · [Tests](../../../apps/review/tests/budget.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `EstimateFromHistory/4096` | cpu | 2.985 µs | 243.663 ns | 2.985 µs | 1,372,300,678.3 |
| `EstimateFromHistory/65536` | cpu | 44.537 µs | 4.745 µs | 44.531 µs | 1,471,498,914.4 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Budget.EstimateFromHistoryOrExplicitRate` | 4.569 µs | 912.000 ns |
| `Budget.FullWidthAndInvalidInputs` | 17.262 µs | 330.000 ns |

</details>

<details>
<summary>decision.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../apps/review/benches/decision.cpp) · [Tests](../../../apps/review/tests/decision.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `RecordCorrections/4096` | cpu | 544.234 µs | 60.337 µs | 544.445 µs | 7,526,177.1 |
| `RecordCorrections/65536` | cpu | 8.022 ms | 207.285 µs | 8.022 ms | 8,169,945.2 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Decision.CorrectionKeepsPriorApprovalInHistoryOnly` | 23.534 µs | 741.000 ns |
| `Decision.ModelAndAnchorAreEvidenceOnly` | 19.537 µs | 130.000 ns |
| `Decision.InvalidOverlapPolicyCannotBeRecorded` | 7.725 µs | 121.000 ns |

</details>

<details>
<summary>match.cpp · 4 kernels · 7 scenarios</summary>

[Benchmark](../../../apps/review/benches/match.cpp) · [Tests](../../../apps/review/tests/match.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `MatchReviewedBoxes/1024` | cpu | 257.374 µs | 24.141 µs | 257.369 µs | 3,978,648.1 |
| `MatchReviewedBoxes/8192` | cpu | 2.341 ms | 127.471 µs | 2.344 ms | 3,499,398.9 |
| `ReconcileRows/512` | cpu | 130.219 µs | 5.922 µs | 130.206 µs | 3,931,831.3 |
| `ReconcileRows/4096` | cpu | 1.335 ms | 118.682 µs | 1.335 ms | 3,069,009.1 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Match.SameBoxDifferentClassReachesReview` | 34.455 µs | 281.000 ns |
| `Match.ExactClassFirstAndResidualGeometryUsesSharedBudget` | 49.473 µs | 3.797 µs |
| `Match.UnpairedAndMalformedObjects` | 14.027 µs | 39.000 ns |
| `Match.StableIdentitiesResolveTiesAndRejectDuplicateRevisions` | 20.709 µs | 0.000 ns |
| `Match.OneSidedResidualsKeepScoreOrderAndUseOneInputBuffer` | 40.756 µs | 141.000 ns |
| `Match.VerticalClassDisagreementsKeepIdentitiesAndSharedPairLimit` | 2.132 ms | 13.946 µs |
| `Match.ProjectionCannotHideUnionOverflowOnDisjointBoxes` | 128.924 µs | 841.000 ns |

</details>

<details>
<summary>passes.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/review/benches/passes.cpp) · [Tests](../../../apps/review/tests/passes.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ResolveIndependentOpinions/4096` | cpu | 877.310 µs | 119.499 µs | 877.252 µs | 4,668,817.5 |
| `ResolveIndependentOpinions/65536` | cpu | 13.369 ms | 662.064 µs | 13.370 ms | 4,901,920.5 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Passes.PreserveMinorityEvenWhenMajorityDisagreesWithReference` | 39.615 µs | 561.000 ns |
| `Passes.AbsenceIsAVoteButDuplicateReviewersAreNot` | 12.003 µs | 341.000 ns |

</details>

<details>
<summary>queue.cpp · 4 kernels · 3 scenarios</summary>

[Benchmark](../../../apps/review/benches/queue.cpp) · [Tests](../../../apps/review/tests/queue.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `SampleQueue/64/0` | cpu | 3.441 µs | 166.649 ns | 3.443 µs | 18,600,514.5 |
| `SampleQueue/4096/0` | cpu | 160.175 µs | 10.976 µs | 160.159 µs | 25,571,955.7 |
| `SampleQueue/64/1` | cpu | 3.655 µs | 49.303 ns | 3.659 µs | 17,510,878.1 |
| `SampleQueue/4096/1` | cpu | 194.544 µs | 8.078 µs | 194.534 µs | 21,054,416.0 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Queue.SameAuditAcrossModesAndReorderedInputs` | 592.187 µs | 85.410 µs |
| `Queue.CorrelatedRowsWaitUntilDistinctGroupsAreUsed` | 40.647 µs | 530.000 ns |
| `Queue.BoundedDiversityAndMissingQuota` | 73.599 µs | 471.000 ns |

</details>

<details>
<summary>rank.cpp · 4 kernels · 4 scenarios</summary>

[Benchmark](../../../apps/review/benches/rank.cpp) · [Tests](../../../apps/review/tests/rank.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `RankFlaggedSamples/1024` | cpu | 28.078 µs | 2.197 µs | 28.071 µs | 36,469,443.0 |
| `RankFlaggedSamples/16384` | cpu | 1.022 ms | 119.594 µs | 1.022 ms | 16,030,896.6 |
| `RankCohorts/65536/0` | cpu | 22.575 ms | 587.945 µs | 22.587 ms | 2,902,971.1 |
| `RankCohorts/65536/1` | cpu | 20.958 ms | 1.091 ms | 20.959 ms | 3,127,074.1 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Rank.TiesMissingAndFrozenRows` | 29.135 µs | 80.000 ns |
| `Rank.ShuffledPartialEvidenceResumesCanonicalOrderAndChecksRevisions` | 45.015 µs | 1.583 µs |
| `Rank.CompareShuffledCohortsWithIndependentPairCounts` | 11.271 ms | 432.346 µs |
| `Rank.RejectAmbiguousAndMalformedEvidence` | 59.693 µs | 1.994 µs |

</details>

<details>
<summary>resume.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/review/benches/resume.cpp) · [Tests](../../../apps/review/tests/resume.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ResumeReviewQueue/1024` | cpu | 18.216 µs | 51.309 ns | 18.233 µs | 56,213,441.1 |
| `ResumeReviewQueue/16384` | cpu | 421.339 µs | 60.424 µs | 421.717 µs | 38,885,585.0 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Resume.PinQueueAndSampleUntilHostCommits` | 29.907 µs | 1.222 µs |
| `Resume.StopAtUnknownOrOverBudgetWithoutOverflow` | 18.805 µs | 1.222 µs |

</details>

<details>
<summary>rules.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../apps/review/benches/rules.cpp) · [Tests](../../../apps/review/tests/rules.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `InferClassCorrections/1024` | cpu | 234.194 µs | 6.180 µs | 234.198 µs | 4,372,441.6 |
| `InferClassCorrections/16384` | cpu | 7.443 ms | 209.739 µs | 7.442 ms | 2,201,391.0 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Rules.OneExamplePerBurstAndNoFrozenImpact` | 81.013 µs | 8.927 µs |
| `Rules.ExcludeAuditAndNeverLearnFromOneCorrection` | 94.649 µs | 2.445 µs |
| `Rules.RespectCancellationAndOutputCaps` | 58.991 µs | 341.000 ns |

</details>

<details>
<summary>scope.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/review/benches/scope.cpp) · [Tests](../../../apps/review/tests/scope.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `IndexReviewEligibility/4096` | cpu | 469.242 µs | 9.711 µs | 469.719 µs | 8,728,977.8 |
| `IndexReviewEligibility/65536` | cpu | 13.293 ms | 537.511 µs | 13.293 ms | 4,930,217.4 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Scope.EligibilityIsExplicit` | 35.417 µs | 7.284 µs |
| `Scope.ConfirmedBurstsRemainExpandable` | 25.147 µs | 5.230 µs |

</details>

<details>
<summary>spatial.cpp · 4 kernels · 3 scenarios</summary>

[Benchmark](../../../apps/review/benches/spatial.cpp) · [Tests](../../../apps/review/tests/spatial.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `MeasureSensorResiduals/4096` | cpu | 462.834 µs | 6.492 µs | 462.837 µs | 8,849,826.3 |
| `MeasureSensorResiduals/65536` | cpu | 7.416 ms | 6.477 µs | 7.416 ms | 8,837,213.8 |
| `MeasureSensorResiduals/262144` | cpu | 28.440 ms | 495.892 µs | 28.440 ms | 9,217,359.8 |
| `MeasureSensorGaps/262144` | cpu | 18.533 ms | 1.120 ms | 18.532 ms | 14,145,095.7 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Spatial.ResidualsAndHumanOcclusionSurviveBlockBoundary` | 369.217 µs | 2.345 µs |
| `Spatial.BehindAndMissingDoNotCreateDepthEvidence` | 23.895 µs | 1.974 µs |
| `Spatial.DepthUsesMetricCameraFrameOnlyForVisiblePoints` | 544.007 µs | 23.314 µs |

</details>

<details>
<summary>stats.cpp · 2 kernels · 5 scenarios</summary>

[Benchmark](../../../apps/review/benches/stats.cpp) · [Tests](../../../apps/review/tests/stats.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `SummarizeVisits/1024` | cpu | 7.350 µs | 864.098 ns | 7.349 µs | 139,326,213.5 |
| `SummarizeVisits/16384` | cpu | 296.591 µs | 74.912 µs | 296.683 µs | 55,241,124.8 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Stats.SeparateAuditAndIncludeCleanTime` | 76.684 µs | 1.222 µs |
| `Stats.CountRepeatedCategoriesAcrossUnorderedVisits` | 114.086 µs | 2.545 µs |
| `Stats.NoComparisonForPartialOrUnequalSpending` | 193.896 µs | 3.276 µs |
| `Stats.TimeOverflowIsReported` | 47.569 µs | 561.000 ns |
| `Stats.ExcludedCohortsMustReferToTheSameSamples` | 103.054 µs | 14.948 µs |

</details>

## Earlier measurements
<!-- current:end -->

[All reports](../README.md) · [Method](../README.md#method) · [Tutorial](../../tutor/workflows.md) · [Component](../../../apps/review)

**12 file pairs · 33 Release cases · 39 Debug scenarios**

Sampling, assignment, disagreement and adjudication. The atlas matches two identical passes over tiled COCO boxes and checks each identity and overlap.

## Measurements

[audit](#audit) · [budget](#budget) · [decision](#decision) · [match](#match) · [passes](#passes) · [queue](#queue) · [rank](#rank) · [resume](#resume) · [rules](#rules) · [scope](#scope) · [spatial](#spatial) · [stats](#stats)

Median and MAD use the indicated clock. Wall is the median elapsed time.
Units/s counts the work units defined in each source. Open a scenario table
for full test times including fixtures and assertions.

### audit

[Benchmark](../../../apps/review/benches/audit.cpp) · [Correctness tests](../../../apps/review/tests/audit.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `LookupReviewedRows/1024` | CPU | 2.19 µs | 136.5 ns | 2.19 µs | 468,512,497 |
| `LookupReviewedRows/16384` | CPU | 41.10 µs | 5.20 µs | 41.51 µs | 398,599,889 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Audit.TraceOriginalCellThroughCorrectionAndPreserveOmissions` | 81.70 µs | 12.05 µs |
| `Audit.RejectDuplicateOrForeignVisitsAndFindingIds` | 55.37 µs | 3.14 µs |
| `Audit.RejectModifiedEligibilityAndInflatedBudget` | 32.21 µs | 791.0 ns |

</details>

### budget

[Benchmark](../../../apps/review/benches/budget.cpp) · [Correctness tests](../../../apps/review/tests/budget.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `EstimateFromHistory/4096` | CPU | 3.02 µs | 163.4 ns | 3.02 µs | 1,354,721,309 |
| `EstimateFromHistory/65536` | CPU | 49.22 µs | 3.27 µs | 49.22 µs | 1,331,388,310 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Budget.EstimateFromHistoryOrExplicitRate` | 3.94 µs | 161.0 ns |
| `Budget.FullWidthAndInvalidInputs` | 12.61 µs | 231.0 ns |

</details>

### decision

[Benchmark](../../../apps/review/benches/decision.cpp) · [Correctness tests](../../../apps/review/tests/decision.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `RecordCorrections/4096` | CPU | 545.37 µs | 9.16 µs | 545.35 µs | 7,510,506 |
| `RecordCorrections/65536` | CPU | 8.308 ms | 405.15 µs | 8.454 ms | 7,888,582 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Decision.CorrectionKeepsPriorApprovalInHistoryOnly` | 28.38 µs | 31.0 ns |
| `Decision.ModelAndAnchorAreEvidenceOnly` | 20.76 µs | 2.29 µs |
| `Decision.InvalidOverlapPolicyCannotBeRecorded` | 8.36 µs | 1.06 µs |

</details>

### match

[Benchmark](../../../apps/review/benches/match.cpp) · [Correctness tests](../../../apps/review/tests/match.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `MatchReviewedBoxes/1024` | CPU | 231.76 µs | 21.14 µs | 231.74 µs | 4,418,335 |
| `MatchReviewedBoxes/8192` | CPU | 2.318 ms | 95.89 µs | 2.318 ms | 3,534,209 |
| `ReconcileRows/512` | CPU | 130.05 µs | 7.71 µs | 130.13 µs | 3,936,846 |
| `ReconcileRows/4096` | CPU | 1.181 ms | 233.79 µs | 1.181 ms | 3,468,635 |
| `ReviewAtlas` | CPU | 843.800 ms | 37.954 ms | 850.629 ms | 43,061 |

<details>
<summary>Debug scenarios (7)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Match.SameBoxDifferentClassReachesReview` | 34.66 µs | 1.07 µs |
| `Match.ExactClassFirstAndResidualGeometryUsesSharedBudget` | 55.38 µs | 3.46 µs |
| `Match.UnpairedAndMalformedObjects` | 14.40 µs | 542.0 ns |
| `Match.StableIdentitiesResolveTiesAndRejectDuplicateRevisions` | 20.72 µs | 1.94 µs |
| `Match.OneSidedResidualsKeepScoreOrderAndUseOneInputBuffer` | 37.90 µs | 852.0 ns |
| `Match.VerticalClassDisagreementsKeepIdentitiesAndSharedPairLimit` | 2.315 ms | 106.04 µs |
| `Match.ProjectionCannotHideUnionOverflowOnDisjointBoxes` | 104.29 µs | 3.64 µs |

</details>

### passes

[Benchmark](../../../apps/review/benches/passes.cpp) · [Correctness tests](../../../apps/review/tests/passes.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ResolveIndependentOpinions/4096` | CPU | 696.61 µs | 5.11 µs | 696.58 µs | 5,879,928 |
| `ResolveIndependentOpinions/65536` | CPU | 12.842 ms | 1.758 ms | 12.842 ms | 5,103,297 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Passes.PreserveMinorityEvenWhenMajorityDisagreesWithReference` | 51.15 µs | 681.0 ns |
| `Passes.AbsenceIsAVoteButDuplicateReviewersAreNot` | 14.77 µs | 2.71 µs |

</details>

### queue

[Benchmark](../../../apps/review/benches/queue.cpp) · [Correctness tests](../../../apps/review/tests/queue.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `SampleQueue/64/0` | CPU | 3.18 µs | 207.8 ns | 3.18 µs | 20,149,757 |
| `SampleQueue/4096/0` | CPU | 135.36 µs | 3.10 µs | 135.36 µs | 30,259,853 |
| `SampleQueue/64/1` | CPU | 3.21 µs | 107.1 ns | 3.21 µs | 19,928,034 |
| `SampleQueue/4096/1` | CPU | 163.09 µs | 20.03 µs | 163.07 µs | 25,114,911 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Queue.SameAuditAcrossModesAndReorderedInputs` | 573.33 µs | 87.03 µs |
| `Queue.CorrelatedRowsWaitUntilDistinctGroupsAreUsed` | 41.94 µs | 4.18 µs |
| `Queue.BoundedDiversityAndMissingQuota` | 74.43 µs | 8.05 µs |

</details>

### rank

[Benchmark](../../../apps/review/benches/rank.cpp) · [Correctness tests](../../../apps/review/tests/rank.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `RankFlaggedSamples/1024` | CPU | 34.26 µs | 2.11 µs | 34.26 µs | 29,889,528 |
| `RankFlaggedSamples/16384` | CPU | 803.44 µs | 128.10 µs | 803.40 µs | 20,392,209 |
| `RankCohorts/65536/0` | CPU | 21.088 ms | 1.636 ms | 21.087 ms | 3,107,715 |
| `RankCohorts/65536/1` | CPU | 24.128 ms | 2.039 ms | 24.127 ms | 2,716,163 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Rank.TiesMissingAndFrozenRows` | 26.29 µs | 761.0 ns |
| `Rank.ShuffledPartialEvidenceResumesCanonicalOrderAndChecksRevisions` | 42.64 µs | 482.0 ns |
| `Rank.CompareShuffledCohortsWithIndependentPairCounts` | 10.353 ms | 64.09 µs |
| `Rank.RejectAmbiguousAndMalformedEvidence` | 66.04 µs | 1.21 µs |

</details>

### resume

[Benchmark](../../../apps/review/benches/resume.cpp) · [Correctness tests](../../../apps/review/tests/resume.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ResumeReviewQueue/1024` | CPU | 17.39 µs | 376.7 ns | 17.39 µs | 58,869,629 |
| `ResumeReviewQueue/16384` | CPU | 374.64 µs | 75.15 µs | 374.64 µs | 43,732,861 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Resume.PinQueueAndSampleUntilHostCommits` | 30.70 µs | 2.09 µs |
| `Resume.StopAtUnknownOrOverBudgetWithoutOverflow` | 19.71 µs | 2.39 µs |

</details>

### rules

[Benchmark](../../../apps/review/benches/rules.cpp) · [Correctness tests](../../../apps/review/tests/rules.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `InferClassCorrections/1024` | CPU | 234.38 µs | 18.72 µs | 234.36 µs | 4,369,017 |
| `InferClassCorrections/16384` | CPU | 6.876 ms | 907.25 µs | 6.875 ms | 2,382,869 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Rules.OneExamplePerBurstAndNoFrozenImpact` | 72.72 µs | 2.98 µs |
| `Rules.ExcludeAuditAndNeverLearnFromOneCorrection` | 91.52 µs | 12.77 µs |
| `Rules.RespectCancellationAndOutputCaps` | 58.19 µs | 7.99 µs |

</details>

### scope

[Benchmark](../../../apps/review/benches/scope.cpp) · [Correctness tests](../../../apps/review/tests/scope.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `IndexReviewEligibility/4096` | CPU | 542.00 µs | 85.61 µs | 541.97 µs | 7,557,200 |
| `IndexReviewEligibility/65536` | CPU | 13.870 ms | 2.076 ms | 13.870 ms | 4,725,026 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Scope.EligibilityIsExplicit` | 27.80 µs | 1.61 µs |
| `Scope.ConfirmedBurstsRemainExpandable` | 19.09 µs | 280.0 ns |

</details>

### spatial

[Benchmark](../../../apps/review/benches/spatial.cpp) · [Correctness tests](../../../apps/review/tests/spatial.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `MeasureSensorResiduals/4096` | CPU | 452.16 µs | 50.56 µs | 452.12 µs | 9,058,756 |
| `MeasureSensorResiduals/65536` | CPU | 6.728 ms | 100.58 µs | 6.728 ms | 9,741,287 |
| `MeasureSensorResiduals/262144` | CPU | 27.168 ms | 966.35 µs | 27.167 ms | 9,649,153 |
| `MeasureSensorGaps/262144` | CPU | 17.733 ms | 2.024 ms | 17.734 ms | 14,782,502 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Spatial.ResidualsAndHumanOcclusionSurviveBlockBoundary` | 290.12 µs | 952.0 ns |
| `Spatial.BehindAndMissingDoNotCreateDepthEvidence` | 14.56 µs | 121.0 ns |
| `Spatial.DepthUsesMetricCameraFrameOnlyForVisiblePoints` | 505.03 µs | 29.53 µs |

</details>

### stats

[Benchmark](../../../apps/review/benches/stats.cpp) · [Correctness tests](../../../apps/review/tests/stats.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `SummarizeVisits/1024` | CPU | 7.98 µs | 1.24 µs | 7.98 µs | 128,280,908 |
| `SummarizeVisits/16384` | CPU | 328.29 µs | 126.67 µs | 328.26 µs | 49,907,310 |

<details>
<summary>Debug scenarios (5)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Stats.SeparateAuditAndIncludeCleanTime` | 73.91 µs | 230.0 ns |
| `Stats.CountRepeatedCategoriesAcrossUnorderedVisits` | 110.51 µs | 7.75 µs |
| `Stats.NoComparisonForPartialOrUnequalSpending` | 205.30 µs | 20.61 µs |
| `Stats.TimeOverflowIsReported` | 57.78 µs | 12.37 µs |
| `Stats.ExcludedCohortsMustReferToTheSameSamples` | 87.99 µs | 20.66 µs |

</details>

[All reports](../README.md) · [Reproduce locally](../../../benches/README.md)

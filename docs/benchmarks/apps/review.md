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
| `LookupReviewedRows/1024` | cpu | 2.545 µs | 281.076 ns | 2.545 µs | 402,304,530.6 |
| `LookupReviewedRows/16384` | cpu | 37.246 µs | 2.422 µs | 37.247 µs | 439,890,118.9 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Audit.TraceOriginalCellThroughCorrectionAndPreserveOmissions` | 53.782 µs | 10.028 µs |
| `Audit.RejectDuplicateOrForeignVisitsAndFindingIds` | 47.639 µs | 380.000 ns |
| `Audit.RejectModifiedEligibilityAndInflatedBudget` | 28.775 µs | 201.000 ns |

</details>

<details>
<summary>budget.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/review/benches/budget.cpp) · [Tests](../../../apps/review/tests/budget.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `EstimateFromHistory/4096` | cpu | 3.052 µs | 210.616 ns | 3.054 µs | 1,341,893,063.7 |
| `EstimateFromHistory/65536` | cpu | 49.649 µs | 499.144 ns | 49.643 µs | 1,319,982,405.6 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Budget.EstimateFromHistoryOrExplicitRate` | 3.065 µs | 10.000 ns |
| `Budget.FullWidthAndInvalidInputs` | 10.770 µs | 69.000 ns |

</details>

<details>
<summary>decision.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../apps/review/benches/decision.cpp) · [Tests](../../../apps/review/tests/decision.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `RecordCorrections/4096` | cpu | 521.069 µs | 33.898 µs | 521.079 µs | 7,860,769.4 |
| `RecordCorrections/65536` | cpu | 7.868 ms | 22.843 µs | 7.869 ms | 8,328,919.1 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Decision.CorrectionKeepsPriorApprovalInHistoryOnly` | 17.613 µs | 10.000 ns |
| `Decision.ModelAndAnchorAreEvidenceOnly` | 19.337 µs | 2.213 µs |
| `Decision.InvalidOverlapPolicyCannotBeRecorded` | 8.065 µs | 291.000 ns |

</details>

<details>
<summary>match.cpp · 4 kernels · 7 scenarios</summary>

[Benchmark](../../../apps/review/benches/match.cpp) · [Tests](../../../apps/review/tests/match.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `MatchReviewedBoxes/1024` | cpu | 236.957 µs | 4.900 µs | 236.937 µs | 4,321,464.2 |
| `MatchReviewedBoxes/8192` | cpu | 2.271 ms | 124.224 µs | 2.271 ms | 3,607,292.0 |
| `ReconcileRows/512` | cpu | 138.794 µs | 11.232 µs | 138.781 µs | 3,688,916.6 |
| `ReconcileRows/4096` | cpu | 1.221 ms | 26.371 µs | 1.222 ms | 3,355,227.1 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Match.SameBoxDifferentClassReachesReview` | 29.025 µs | 471.000 ns |
| `Match.ExactClassFirstAndResidualGeometryUsesSharedBudget` | 41.218 µs | 271.000 ns |
| `Match.UnpairedAndMalformedObjects` | 12.343 µs | 70.000 ns |
| `Match.StableIdentitiesResolveTiesAndRejectDuplicateRevisions` | 18.184 µs | 61.000 ns |
| `Match.OneSidedResidualsKeepScoreOrderAndUseOneInputBuffer` | 34.295 µs | 30.000 ns |
| `Match.VerticalClassDisagreementsKeepIdentitiesAndSharedPairLimit` | 1.568 ms | 1.382 µs |
| `Match.ProjectionCannotHideUnionOverflowOnDisjointBoxes` | 75.803 µs | 852.000 ns |

</details>

<details>
<summary>passes.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/review/benches/passes.cpp) · [Tests](../../../apps/review/tests/passes.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ResolveIndependentOpinions/4096` | cpu | 815.784 µs | 19.724 µs | 816.810 µs | 5,020,938.8 |
| `ResolveIndependentOpinions/65536` | cpu | 13.113 ms | 1.057 ms | 13.113 ms | 4,997,947.8 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Passes.PreserveMinorityEvenWhenMajorityDisagreesWithReference` | 28.364 µs | 220.000 ns |
| `Passes.AbsenceIsAVoteButDuplicateReviewersAreNot` | 9.588 µs | 100.000 ns |

</details>

<details>
<summary>queue.cpp · 4 kernels · 3 scenarios</summary>

[Benchmark](../../../apps/review/benches/queue.cpp) · [Tests](../../../apps/review/tests/queue.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `SampleQueue/64/0` | cpu | 3.288 µs | 119.390 ns | 3.289 µs | 19,467,073.9 |
| `SampleQueue/4096/0` | cpu | 151.748 µs | 8.504 µs | 153.500 µs | 26,992,053.7 |
| `SampleQueue/64/1` | cpu | 3.484 µs | 151.786 ns | 3.484 µs | 18,369,271.2 |
| `SampleQueue/4096/1` | cpu | 201.889 µs | 26.343 µs | 201.911 µs | 20,288,353.0 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Queue.SameAuditAcrossModesAndReorderedInputs` | 457.303 µs | 5.571 µs |
| `Queue.CorrelatedRowsWaitUntilDistinctGroupsAreUsed` | 35.427 µs | 581.000 ns |
| `Queue.BoundedDiversityAndMissingQuota` | 62.508 µs | 331.000 ns |

</details>

<details>
<summary>rank.cpp · 4 kernels · 4 scenarios</summary>

[Benchmark](../../../apps/review/benches/rank.cpp) · [Tests](../../../apps/review/tests/rank.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `RankFlaggedSamples/1024` | cpu | 29.238 µs | 2.671 µs | 29.235 µs | 35,023,054.7 |
| `RankFlaggedSamples/16384` | cpu | 993.154 µs | 159.157 µs | 993.089 µs | 16,496,930.2 |
| `RankCohorts/65536/0` | cpu | 22.392 ms | 837.334 µs | 22.405 ms | 2,926,791.4 |
| `RankCohorts/65536/1` | cpu | 21.399 ms | 2.012 ms | 21.399 ms | 3,062,511.3 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Rank.TiesMissingAndFrozenRows` | 21.681 µs | 481.000 ns |
| `Rank.ShuffledPartialEvidenceResumesCanonicalOrderAndChecksRevisions` | 37.501 µs | 50.000 ns |
| `Rank.CompareShuffledCohortsWithIndependentPairCounts` | 8.886 ms | 245.604 µs |
| `Rank.RejectAmbiguousAndMalformedEvidence` | 50.325 µs | 681.000 ns |

</details>

<details>
<summary>resume.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/review/benches/resume.cpp) · [Tests](../../../apps/review/tests/resume.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ResumeReviewQueue/1024` | cpu | 17.615 µs | 521.657 ns | 17.613 µs | 58,133,770.3 |
| `ResumeReviewQueue/16384` | cpu | 546.452 µs | 142.538 µs | 546.466 µs | 29,982,528.5 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Resume.PinQueueAndSampleUntilHostCommits` | 26.770 µs | 281.000 ns |
| `Resume.StopAtUnknownOrOverBudgetWithoutOverflow` | 16.291 µs | 541.000 ns |

</details>

<details>
<summary>rules.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../apps/review/benches/rules.cpp) · [Tests](../../../apps/review/tests/rules.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `InferClassCorrections/1024` | cpu | 250.222 µs | 37.256 µs | 250.239 µs | 4,092,362.1 |
| `InferClassCorrections/16384` | cpu | 6.239 ms | 45.271 µs | 6.239 ms | 2,626,091.8 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Rules.OneExamplePerBurstAndNoFrozenImpact` | 58.861 µs | 811.000 ns |
| `Rules.ExcludeAuditAndNeverLearnFromOneCorrection` | 98.777 µs | 20.700 µs |
| `Rules.RespectCancellationAndOutputCaps` | 50.616 µs | 39.000 ns |

</details>

<details>
<summary>scope.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/review/benches/scope.cpp) · [Tests](../../../apps/review/tests/scope.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `IndexReviewEligibility/4096` | cpu | 464.239 µs | 32.312 µs | 464.112 µs | 8,823,045.9 |
| `IndexReviewEligibility/65536` | cpu | 13.929 ms | 1.008 ms | 13.929 ms | 4,704,994.8 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Scope.EligibilityIsExplicit` | 23.605 µs | 410.000 ns |
| `Scope.ConfirmedBurstsRemainExpandable` | 15.629 µs | 90.000 ns |

</details>

<details>
<summary>spatial.cpp · 4 kernels · 3 scenarios</summary>

[Benchmark](../../../apps/review/benches/spatial.cpp) · [Tests](../../../apps/review/tests/spatial.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `MeasureSensorResiduals/4096` | cpu | 415.992 µs | 9.323 µs | 415.959 µs | 9,846,342.0 |
| `MeasureSensorResiduals/65536` | cpu | 6.913 ms | 261.124 µs | 6.913 ms | 9,479,698.1 |
| `MeasureSensorResiduals/262144` | cpu | 28.796 ms | 2.223 ms | 28.796 ms | 9,103,329.5 |
| `MeasureSensorGaps/262144` | cpu | 17.509 ms | 573.498 µs | 17.509 ms | 14,972,268.5 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Spatial.ResidualsAndHumanOcclusionSurviveBlockBoundary` | 238.891 µs | 841.000 ns |
| `Spatial.BehindAndMissingDoNotCreateDepthEvidence` | 11.652 µs | 200.000 ns |
| `Spatial.DepthUsesMetricCameraFrameOnlyForVisiblePoints` | 398.302 µs | 7.344 µs |

</details>

<details>
<summary>stats.cpp · 2 kernels · 5 scenarios</summary>

[Benchmark](../../../apps/review/benches/stats.cpp) · [Tests](../../../apps/review/tests/stats.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `SummarizeVisits/1024` | cpu | 6.665 µs | 236.028 ns | 6.664 µs | 153,644,580.4 |
| `SummarizeVisits/16384` | cpu | 239.820 µs | 41.167 µs | 239.824 µs | 68,317,810.1 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Stats.SeparateAuditAndIncludeCleanTime` | 63.079 µs | 481.000 ns |
| `Stats.CountRepeatedCategoriesAcrossUnorderedVisits` | 85.842 µs | 120.000 ns |
| `Stats.NoComparisonForPartialOrUnequalSpending` | 158.549 µs | 471.000 ns |
| `Stats.TimeOverflowIsReported` | 40.035 µs | 1.000 ns |
| `Stats.ExcludedCohortsMustReferToTheSameSamples` | 59.803 µs | 170.000 ns |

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

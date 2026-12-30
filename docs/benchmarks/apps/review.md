# review · workflows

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
| `LookupReviewedRows/1024` | CPU | 3.40 µs | 367.2 ns | 3.41 µs | 301,154,011 |
| `LookupReviewedRows/16384` | CPU | 49.48 µs | 1.41 µs | 49.48 µs | 331,154,171 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Audit.TraceOriginalCellThroughCorrectionAndPreserveOmissions` | 65.88 µs | 912.0 ns |
| `Audit.RejectDuplicateOrForeignVisitsAndFindingIds` | 64.64 µs | 4.46 µs |
| `Audit.RejectModifiedEligibilityAndInflatedBudget` | 36.10 µs | 862.0 ns |

</details>

### budget

[Benchmark](../../../apps/review/benches/budget.cpp) · [Correctness tests](../../../apps/review/tests/budget.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `EstimateFromHistory/4096` | CPU | 4.47 µs | 49.7 ns | 4.47 µs | 915,473,383 |
| `EstimateFromHistory/65536` | CPU | 72.54 µs | 1.80 µs | 72.54 µs | 903,401,551 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Budget.EstimateFromHistoryOrExplicitRate` | 4.11 µs | 110.0 ns |
| `Budget.FullWidthAndInvalidInputs` | 13.93 µs | 350.0 ns |

</details>

### decision

[Benchmark](../../../apps/review/benches/decision.cpp) · [Correctness tests](../../../apps/review/tests/decision.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `RecordCorrections/4096` | CPU | 681.31 µs | 23.64 µs | 681.24 µs | 6,011,980 |
| `RecordCorrections/65536` | CPU | 11.365 ms | 183.91 µs | 11.365 ms | 5,766,539 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Decision.CorrectionKeepsPriorApprovalInHistoryOnly` | 24.28 µs | 431.0 ns |
| `Decision.ModelAndAnchorAreEvidenceOnly` | 21.10 µs | 311.0 ns |
| `Decision.InvalidOverlapPolicyCannotBeRecorded` | 8.44 µs | 11.0 ns |

</details>

### match

[Benchmark](../../../apps/review/benches/match.cpp) · [Correctness tests](../../../apps/review/tests/match.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `MatchReviewedBoxes/1024` | CPU | 304.74 µs | 17.61 µs | 304.72 µs | 3,360,237 |
| `MatchReviewedBoxes/8192` | CPU | 2.859 ms | 401.72 µs | 2.859 ms | 2,865,523 |
| `ReconcileRows/512` | CPU | 174.32 µs | 8.75 µs | 174.30 µs | 2,937,169 |
| `ReconcileRows/4096` | CPU | 1.557 ms | 289.81 µs | 1.557 ms | 2,630,250 |
| `ReviewAtlas` | CPU | 1.006 s | 24.001 ms | 1.006 s | 36,121 |

<details>
<summary>Debug scenarios (7)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Match.SameBoxDifferentClassReachesReview` | 36.38 µs | 992.0 ns |
| `Match.ExactClassFirstAndResidualGeometryUsesSharedBudget` | 52.73 µs | 1.56 µs |
| `Match.UnpairedAndMalformedObjects` | 15.59 µs | 302.0 ns |
| `Match.StableIdentitiesResolveTiesAndRejectDuplicateRevisions` | 22.29 µs | 80.0 ns |
| `Match.OneSidedResidualsKeepScoreOrderAndUseOneInputBuffer` | 42.93 µs | 451.0 ns |
| `Match.VerticalClassDisagreementsKeepIdentitiesAndSharedPairLimit` | 2.205 ms | 37.02 µs |
| `Match.ProjectionCannotHideUnionOverflowOnDisjointBoxes` | 106.03 µs | 301.0 ns |

</details>

### passes

[Benchmark](../../../apps/review/benches/passes.cpp) · [Correctness tests](../../../apps/review/tests/passes.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ResolveIndependentOpinions/4096` | CPU | 1.174 ms | 43.81 µs | 1.174 ms | 3,489,342 |
| `ResolveIndependentOpinions/65536` | CPU | 18.271 ms | 604.43 µs | 18.271 ms | 3,586,822 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Passes.PreserveMinorityEvenWhenMajorityDisagreesWithReference` | 38.12 µs | 881.0 ns |
| `Passes.AbsenceIsAVoteButDuplicateReviewersAreNot` | 12.64 µs | 340.0 ns |

</details>

### queue

[Benchmark](../../../apps/review/benches/queue.cpp) · [Correctness tests](../../../apps/review/tests/queue.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `SampleQueue/64/0` | CPU | 4.15 µs | 378.4 ns | 4.15 µs | 15,423,737 |
| `SampleQueue/4096/0` | CPU | 169.09 µs | 1.21 µs | 169.10 µs | 24,223,073 |
| `SampleQueue/64/1` | CPU | 4.32 µs | 273.9 ns | 4.32 µs | 14,814,961 |
| `SampleQueue/4096/1` | CPU | 197.91 µs | 13.46 µs | 197.90 µs | 20,696,211 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Queue.SameAuditAcrossModesAndReorderedInputs` | 666.44 µs | 8.46 µs |
| `Queue.CorrelatedRowsWaitUntilDistinctGroupsAreUsed` | 44.91 µs | 751.0 ns |
| `Queue.BoundedDiversityAndMissingQuota` | 85.43 µs | 4.15 µs |

</details>

### rank

[Benchmark](../../../apps/review/benches/rank.cpp) · [Correctness tests](../../../apps/review/tests/rank.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `RankFlaggedSamples/1024` | CPU | 35.41 µs | 888.8 ns | 35.41 µs | 28,914,635 |
| `RankFlaggedSamples/16384` | CPU | 1.141 ms | 70.56 µs | 1.141 ms | 14,362,825 |
| `RankCohorts/65536/0` | CPU | 24.895 ms | 3.599 ms | 24.897 ms | 2,632,529 |
| `RankCohorts/65536/1` | CPU | 29.916 ms | 5.129 ms | 29.916 ms | 2,190,651 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Rank.TiesMissingAndFrozenRows` | 28.17 µs | 672.0 ns |
| `Rank.ShuffledPartialEvidenceResumesCanonicalOrderAndChecksRevisions` | 47.22 µs | 301.0 ns |
| `Rank.CompareShuffledCohortsWithIndependentPairCounts` | 11.456 ms | 26.59 µs |
| `Rank.RejectAmbiguousAndMalformedEvidence` | 60.82 µs | 3.76 µs |

</details>

### resume

[Benchmark](../../../apps/review/benches/resume.cpp) · [Correctness tests](../../../apps/review/tests/resume.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ResumeReviewQueue/1024` | CPU | 19.58 µs | 1.55 µs | 19.58 µs | 52,295,372 |
| `ResumeReviewQueue/16384` | CPU | 491.62 µs | 76.08 µs | 491.28 µs | 33,326,705 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Resume.PinQueueAndSampleUntilHostCommits` | 32.60 µs | 221.0 ns |
| `Resume.StopAtUnknownOrOverBudgetWithoutOverflow` | 19.92 µs | 321.0 ns |

</details>

### rules

[Benchmark](../../../apps/review/benches/rules.cpp) · [Correctness tests](../../../apps/review/tests/rules.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `InferClassCorrections/1024` | CPU | 286.52 µs | 19.46 µs | 286.50 µs | 3,573,970 |
| `InferClassCorrections/16384` | CPU | 10.006 ms | 1.080 ms | 10.006 ms | 1,637,404 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Rules.OneExamplePerBurstAndNoFrozenImpact` | 74.08 µs | 59.0 ns |
| `Rules.ExcludeAuditAndNeverLearnFromOneCorrection` | 99.10 µs | 361.0 ns |
| `Rules.RespectCancellationAndOutputCaps` | 63.21 µs | 110.0 ns |

</details>

### scope

[Benchmark](../../../apps/review/benches/scope.cpp) · [Correctness tests](../../../apps/review/tests/scope.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `IndexReviewEligibility/4096` | CPU | 658.12 µs | 43.30 µs | 658.59 µs | 6,223,822 |
| `IndexReviewEligibility/65536` | CPU | 15.269 ms | 705.09 µs | 15.270 ms | 4,292,048 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Scope.EligibilityIsExplicit` | 30.37 µs | 141.0 ns |
| `Scope.ConfirmedBurstsRemainExpandable` | 20.37 µs | 230.0 ns |

</details>

### spatial

[Benchmark](../../../apps/review/benches/spatial.cpp) · [Correctness tests](../../../apps/review/tests/spatial.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `MeasureSensorResiduals/4096` | CPU | 494.70 µs | 21.72 µs | 494.67 µs | 8,279,723 |
| `MeasureSensorResiduals/65536` | CPU | 7.670 ms | 201.08 µs | 7.670 ms | 8,544,153 |
| `MeasureSensorResiduals/262144` | CPU | 32.162 ms | 1.679 ms | 32.188 ms | 8,150,698 |
| `MeasureSensorGaps/262144` | CPU | 18.850 ms | 702.57 µs | 18.851 ms | 13,906,483 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Spatial.ResidualsAndHumanOcclusionSurviveBlockBoundary` | 319.98 µs | 13.62 µs |
| `Spatial.BehindAndMissingDoNotCreateDepthEvidence` | 17.19 µs | 39.0 ns |
| `Spatial.DepthUsesMetricCameraFrameOnlyForVisiblePoints` | 575.16 µs | 19.92 µs |

</details>

### stats

[Benchmark](../../../apps/review/benches/stats.cpp) · [Correctness tests](../../../apps/review/tests/stats.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `SummarizeVisits/1024` | CPU | 10.23 µs | 962.3 ns | 10.23 µs | 100,125,091 |
| `SummarizeVisits/16384` | CPU | 347.29 µs | 31.35 µs | 347.30 µs | 47,176,980 |

<details>
<summary>Debug scenarios (5)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Stats.SeparateAuditAndIncludeCleanTime` | 81.10 µs | 802.0 ns |
| `Stats.CountRepeatedCategoriesAcrossUnorderedVisits` | 114.36 µs | 662.0 ns |
| `Stats.NoComparisonForPartialOrUnequalSpending` | 205.79 µs | 2.91 µs |
| `Stats.TimeOverflowIsReported` | 50.37 µs | 340.0 ns |
| `Stats.ExcludedCohortsMustReferToTheSameSamples` | 76.45 µs | 672.0 ns |

</details>

[All reports](../README.md) · [Reproduce locally](../../../benches/README.md)

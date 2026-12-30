# splitter · workflows

[All reports](../README.md) · [Method](../README.md#method) · [Tutorial](../../tutor/workflows.md) · [Component](../../../apps/splitter)

**8 file pairs · 17 Release cases · 26 Debug scenarios**

Grouping, budgets, locks, balancing and reproducible allocation. Constraint density changes how much search is needed.

## Measurements

[allocate](#allocate) · [balance](#balance) · [groups](#groups) · [locks](#locks) · [random](#random) · [report](#report) · [targets](#targets) · [time](#time)

Median and MAD use the indicated clock. Wall is the median elapsed time.
Units/s counts the work units defined in each source. Open a scenario table
for full test times including fixtures and assertions.

### allocate

[Benchmark](../../../apps/splitter/benches/allocate.cpp) · [Correctness tests](../../../apps/splitter/tests/allocate.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `AllocateEqualPartitions/2048` | CPU | 3.217 ms | 245.15 µs | 3.226 ms | 636,581 |
| `AllocateEqualPartitions/32768` | CPU | 100.966 ms | 462.16 µs | 100.967 ms | 324,544 |

<details>
<summary>Debug scenarios (10)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `SplitterAllocate.SeededRandomIsStableAcrossInputOrders` | 65.965 ms | 458.87 µs |
| `SplitterAllocate.StratifyLabelsAndEnforcePerPartitionMinima` | 381.64 µs | 6.54 µs |
| `SplitterAllocate.NewSweepFollowsDriveAndDuplicateConflictPreservesHoldout` | 186.21 µs | 1.64 µs |
| `SplitterAllocate.ClosedHoldoutRejectsCropAndUnknownOriginsAreIncomplete` | 106.74 µs | 2.50 µs |
| `SplitterAllocate.TemporalSplitUsesRanksAndNeverInventsMissingTime` | 221.34 µs | 310.0 ns |
| `SplitterAllocate.ExcludedLeaderStillAllowsActiveMembersAndEmptySelections` | 151.73 µs | 2.08 µs |
| `SplitterAllocate.ASearchLimitIsNotProofOfAnImpossibleQuota` | 173.10 µs | 2.15 µs |
| `SplitterAllocate.ExhaustiveSmallProblemsAgreeWithIndependentOracle` | 32.096 ms | 500.28 µs |
| `SplitterAllocate.SoftStratificationBalancesRareLabelsWithoutQuotas` | 1.392 ms | 10.16 µs |
| `SplitterAllocate.BudgetAndCancellationApplyToTheWholeRequest` | 43.03 µs | 972.0 ns |

</details>

### balance

[Benchmark](../../../apps/splitter/benches/balance.cpp) · [Correctness tests](../../../apps/splitter/tests/balance.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ScoreClassBalance/2048` | CPU | 496.56 µs | 30.66 µs | 496.57 µs | 4,124,346 |
| `ScoreClassBalance/32768` | CPU | 10.284 ms | 891.53 µs | 10.285 ms | 3,186,303 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `SplitterBalance.CountWholeGroupsAndUndoEveryLabel` | 170.57 µs | 6.96 µs |
| `SplitterBalance.AbsentClassAndOverflowRemainVisible` | 48.07 µs | 2.58 µs |

</details>

### groups

[Benchmark](../../../apps/splitter/benches/groups.cpp) · [Correctness tests](../../../apps/splitter/tests/groups.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `GroupSimilarityEvidence/4096` | CPU | 206.28 µs | 6.93 µs | 206.46 µs | 19,856,717 |
| `GroupSimilarityEvidence/65536` | CPU | 6.685 ms | 571.65 µs | 6.685 ms | 9,803,410 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `SplitterGroups.ConfirmedSimilarityChainsThroughSynchronizedViews` | 56.54 µs | 522.0 ns |
| `SplitterGroups.RejectContradictionsBeforeApplyingTheThreshold` | 29.39 µs | 1.98 µs |

</details>

### locks

[Benchmark](../../../apps/splitter/benches/locks.cpp) · [Correctness tests](../../../apps/splitter/tests/locks.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `FreezeHoldoutAssignments/2048` | CPU | 690.10 µs | 52.17 µs | 689.98 µs | 2,967,685 |
| `FreezeHoldoutAssignments/32768` | CPU | 24.611 ms | 788.20 µs | 24.611 ms | 1,331,446 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `SplitterLocks.NewFrameInheritsTrainingButCannotEnterAClosedHoldout` | 75.12 µs | 1.44 µs |
| `SplitterLocks.RebalancingReleasesOnlyMovableRows` | 40.16 µs | 1.13 µs |

</details>

### random

[Benchmark](../../../apps/splitter/benches/random.cpp) · [Correctness tests](../../../apps/splitter/tests/random.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ShuffleAssignmentOrder/65536` | CPU | 1.693 ms | 139.86 µs | 1.693 ms | 38,699,403 |
| `ShuffleAssignmentOrder/1048576` | CPU | 71.821 ms | 4.445 ms | 71.899 ms | 14,599,858 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `SplitterRandom.FixedGeneratorSequenceAndEmptyInputs` | 24.79 µs | 120.0 ns |
| `SplitterRandom.EveryUnitOccursExactlyOnce` | 4.441 ms | 139.72 µs |

</details>

### report

[Benchmark](../../../apps/splitter/benches/report.cpp) · [Correctness tests](../../../apps/splitter/tests/report.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `SummarizeAllocation/2048` | CPU | 11.68 µs | 403.1 ns | 11.68 µs | 175,329,779 |
| `SummarizeAllocation/32768` | CPU | 422.55 µs | 60.66 µs | 422.57 µs | 77,547,366 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `SplitterReport.DistinguishCandidateOverlapFromConfirmedLeakage` | 225.03 µs | 732.0 ns |
| `SplitterReport.IncompleteHoldoutNeverLooksLikeFullCoverage` | 79.29 µs | 8.90 µs |
| `SplitterReport.ConflictingExclusionDoesNotRemoveLockedMembersEvenInPreview` | 38.08 µs | 2.62 µs |

</details>

### targets

[Benchmark](../../../apps/splitter/benches/targets.cpp) · [Correctness tests](../../../apps/splitter/tests/targets.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `Apportion/3` | CPU | 107.7 ns | 3.9 ns | 107.7 ns | 27,843,699 |
| `Apportion/64` | CPU | 1.09 µs | 32.3 ns | 1.09 µs | 58,717,550 |
| `Apportion/4096` | CPU | 52.03 µs | 492.5 ns | 52.02 µs | 78,730,533 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `SplitterTargets.FractionalSharesTieByIdAndConserveEverySample` | 15.89 µs | 1.60 µs |
| `SplitterTargets.FullWidthTotalsAndInvalidWeights` | 29.67 µs | 431.0 ns |
| `SplitterTargets.ApportionmentIsIndependentOfInputOrderAcrossRemainders` | 4.233 ms | 16.69 µs |

</details>

### time

[Benchmark](../../../apps/splitter/benches/time.cpp) · [Correctness tests](../../../apps/splitter/tests/time.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `PartitionTimeline/2048` | CPU | 258.45 µs | 4.84 µs | 258.43 µs | 7,924,271 |
| `PartitionTimeline/32768` | CPU | 6.191 ms | 503.95 µs | 6.191 ms | 5,292,891 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `SplitterTime.LinkedIntervalsBridgeIntermediateSweepsAndRespectExactGap` | 52.10 µs | 402.0 ns |
| `SplitterTime.ExtremeClockRangeAndMissingEvidence` | 56.13 µs | 501.0 ns |

</details>

[All reports](../README.md) · [Reproduce locally](../../../benches/README.md)

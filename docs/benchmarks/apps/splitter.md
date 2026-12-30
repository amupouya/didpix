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
| `AllocateEqualPartitions/2048` | CPU | 2.686 ms | 123.25 µs | 2.686 ms | 762,544 |
| `AllocateEqualPartitions/32768` | CPU | 90.002 ms | 5.648 ms | 90.003 ms | 364,079 |

<details>
<summary>Debug scenarios (10)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `SplitterAllocate.SeededRandomIsStableAcrossInputOrders` | 66.737 ms | 2.062 ms |
| `SplitterAllocate.StratifyLabelsAndEnforcePerPartitionMinima` | 354.24 µs | 30.10 µs |
| `SplitterAllocate.NewSweepFollowsDriveAndDuplicateConflictPreservesHoldout` | 174.54 µs | 23.64 µs |
| `SplitterAllocate.ClosedHoldoutRejectsCropAndUnknownOriginsAreIncomplete` | 99.96 µs | 13.30 µs |
| `SplitterAllocate.TemporalSplitUsesRanksAndNeverInventsMissingTime` | 191.44 µs | 28.38 µs |
| `SplitterAllocate.ExcludedLeaderStillAllowsActiveMembersAndEmptySelections` | 152.44 µs | 30.00 µs |
| `SplitterAllocate.ASearchLimitIsNotProofOfAnImpossibleQuota` | 168.80 µs | 17.09 µs |
| `SplitterAllocate.ExhaustiveSmallProblemsAgreeWithIndependentOracle` | 31.496 ms | 2.961 ms |
| `SplitterAllocate.SoftStratificationBalancesRareLabelsWithoutQuotas` | 1.287 ms | 7.08 µs |
| `SplitterAllocate.BudgetAndCancellationApplyToTheWholeRequest` | 63.47 µs | 19.64 µs |

</details>

### balance

[Benchmark](../../../apps/splitter/benches/balance.cpp) · [Correctness tests](../../../apps/splitter/tests/balance.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ScoreClassBalance/2048` | CPU | 405.66 µs | 23.45 µs | 406.01 µs | 5,048,533 |
| `ScoreClassBalance/32768` | CPU | 8.161 ms | 269.02 µs | 8.160 ms | 4,015,439 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `SplitterBalance.CountWholeGroupsAndUndoEveryLabel` | 111.97 µs | 4.73 µs |
| `SplitterBalance.AbsentClassAndOverflowRemainVisible` | 47.01 µs | 5.05 µs |

</details>

### groups

[Benchmark](../../../apps/splitter/benches/groups.cpp) · [Correctness tests](../../../apps/splitter/tests/groups.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `GroupSimilarityEvidence/4096` | CPU | 163.93 µs | 7.23 µs | 163.91 µs | 24,986,610 |
| `GroupSimilarityEvidence/65536` | CPU | 5.623 ms | 62.78 µs | 5.623 ms | 11,654,744 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `SplitterGroups.ConfirmedSimilarityChainsThroughSynchronizedViews` | 50.02 µs | 7.56 µs |
| `SplitterGroups.RejectContradictionsBeforeApplyingTheThreshold` | 25.27 µs | 3.78 µs |

</details>

### locks

[Benchmark](../../../apps/splitter/benches/locks.cpp) · [Correctness tests](../../../apps/splitter/tests/locks.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `FreezeHoldoutAssignments/2048` | CPU | 541.76 µs | 21.11 µs | 541.71 µs | 3,780,247 |
| `FreezeHoldoutAssignments/32768` | CPU | 22.411 ms | 2.107 ms | 22.412 ms | 1,462,108 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `SplitterLocks.NewFrameInheritsTrainingButCannotEnterAClosedHoldout` | 68.75 µs | 4.98 µs |
| `SplitterLocks.RebalancingReleasesOnlyMovableRows` | 34.41 µs | 2.52 µs |

</details>

### random

[Benchmark](../../../apps/splitter/benches/random.cpp) · [Correctness tests](../../../apps/splitter/tests/random.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ShuffleAssignmentOrder/65536` | CPU | 1.942 ms | 377.16 µs | 1.942 ms | 33,750,449 |
| `ShuffleAssignmentOrder/1048576` | CPU | 65.422 ms | 6.734 ms | 68.024 ms | 16,027,784 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `SplitterRandom.FixedGeneratorSequenceAndEmptyInputs` | 22.65 µs | 771.0 ns |
| `SplitterRandom.EveryUnitOccursExactlyOnce` | 4.138 ms | 272.67 µs |

</details>

### report

[Benchmark](../../../apps/splitter/benches/report.cpp) · [Correctness tests](../../../apps/splitter/tests/report.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `SummarizeAllocation/2048` | CPU | 9.39 µs | 746.5 ns | 9.39 µs | 218,146,921 |
| `SummarizeAllocation/32768` | CPU | 443.01 µs | 48.13 µs | 445.36 µs | 73,966,670 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `SplitterReport.DistinguishCandidateOverlapFromConfirmedLeakage` | 214.51 µs | 16.29 µs |
| `SplitterReport.IncompleteHoldoutNeverLooksLikeFullCoverage` | 68.38 µs | 3.57 µs |
| `SplitterReport.ConflictingExclusionDoesNotRemoveLockedMembersEvenInPreview` | 35.05 µs | 701.0 ns |

</details>

### targets

[Benchmark](../../../apps/splitter/benches/targets.cpp) · [Correctness tests](../../../apps/splitter/tests/targets.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `Apportion/3` | CPU | 89.5 ns | 11.4 ns | 89.5 ns | 33,514,669 |
| `Apportion/64` | CPU | 917.4 ns | 41.4 ns | 917.3 ns | 69,764,281 |
| `Apportion/4096` | CPU | 45.58 µs | 1.23 µs | 45.58 µs | 89,860,956 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `SplitterTargets.FractionalSharesTieByIdAndConserveEverySample` | 15.09 µs | 2.10 µs |
| `SplitterTargets.FullWidthTotalsAndInvalidWeights` | 24.90 µs | 2.05 µs |
| `SplitterTargets.ApportionmentIsIndependentOfInputOrderAcrossRemainders` | 3.834 ms | 142.65 µs |

</details>

### time

[Benchmark](../../../apps/splitter/benches/time.cpp) · [Correctness tests](../../../apps/splitter/tests/time.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `PartitionTimeline/2048` | CPU | 212.47 µs | 15.56 µs | 212.47 µs | 9,639,168 |
| `PartitionTimeline/32768` | CPU | 5.154 ms | 387.89 µs | 5.154 ms | 6,357,599 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `SplitterTime.LinkedIntervalsBridgeIntermediateSweepsAndRespectExactGap` | 44.96 µs | 1.47 µs |
| `SplitterTime.ExtremeClockRangeAndMissingEvidence` | 49.97 µs | 270.0 ns |

</details>

[All reports](../README.md) · [Reproduce locally](../../../benches/README.md)

# splitter · workflows

<!-- current:start -->
[Current suite](../README.md#current-suite) · [Measurement method](../README.md#current-method)

## Current run

**8 file pairs · 17 kernel cases · 26 scenarios**. Open a file to see its results. CUDA marks cases taken from the GPU-enabled build.

<details>
<summary>allocate.cpp · 2 kernels · 10 scenarios</summary>

[Benchmark](../../../apps/splitter/benches/allocate.cpp) · [Tests](../../../apps/splitter/tests/allocate.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `AllocateEqualPartitions/2048` | cpu | 3.650 ms | 411.782 µs | 3.650 ms | 561,044.4 |
| `AllocateEqualPartitions/32768` | cpu | 93.830 ms | 533.975 µs | 94.938 ms | 349,226.0 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `SplitterAllocate.SeededRandomIsStableAcrossInputOrders` | 61.897 ms | 2.074 ms |
| `SplitterAllocate.StratifyLabelsAndEnforcePerPartitionMinima` | 372.503 µs | 22.282 µs |
| `SplitterAllocate.NewSweepFollowsDriveAndDuplicateConflictPreservesHoldout` | 183.967 µs | 6.633 µs |
| `SplitterAllocate.ClosedHoldoutRejectsCropAndUnknownOriginsAreIncomplete` | 93.777 µs | 772.000 ns |
| `SplitterAllocate.TemporalSplitUsesRanksAndNeverInventsMissingTime` | 192.293 µs | 7.975 µs |
| `SplitterAllocate.ExcludedLeaderStillAllowsActiveMembersAndEmptySelections` | 132.691 µs | 2.175 µs |
| `SplitterAllocate.ASearchLimitIsNotProofOfAnImpossibleQuota` | 170.552 µs | 12.924 µs |
| `SplitterAllocate.ExhaustiveSmallProblemsAgreeWithIndependentOracle` | 29.919 ms | 1.699 ms |
| `SplitterAllocate.SoftStratificationBalancesRareLabelsWithoutQuotas` | 1.274 ms | 31.740 µs |
| `SplitterAllocate.BudgetAndCancellationApplyToTheWholeRequest` | 40.847 µs | 741.000 ns |

</details>

<details>
<summary>balance.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/splitter/benches/balance.cpp) · [Tests](../../../apps/splitter/tests/balance.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ScoreClassBalance/2048` | cpu | 424.448 µs | 56.023 µs | 429.384 µs | 4,825,093.8 |
| `ScoreClassBalance/32768` | cpu | 9.777 ms | 1.308 ms | 9.936 ms | 3,351,571.7 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `SplitterBalance.CountWholeGroupsAndUndoEveryLabel` | 102.834 µs | 2.695 µs |
| `SplitterBalance.AbsentClassAndOverflowRemainVisible` | 40.867 µs | 1.343 µs |

</details>

<details>
<summary>groups.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/splitter/benches/groups.cpp) · [Tests](../../../apps/splitter/tests/groups.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `GroupSimilarityEvidence/4096` | cpu | 188.764 µs | 34.112 µs | 190.314 µs | 21,699,036.7 |
| `GroupSimilarityEvidence/65536` | cpu | 8.477 ms | 1.167 ms | 8.936 ms | 7,730,724.6 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `SplitterGroups.ConfirmedSimilarityChainsThroughSynchronizedViews` | 59.292 µs | 4.738 µs |
| `SplitterGroups.RejectContradictionsBeforeApplyingTheThreshold` | 27.542 µs | 1.943 µs |

</details>

<details>
<summary>locks.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/splitter/benches/locks.cpp) · [Tests](../../../apps/splitter/tests/locks.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `FreezeHoldoutAssignments/2048` | cpu | 583.127 µs | 83.879 µs | 583.087 µs | 3,512,102.1 |
| `FreezeHoldoutAssignments/32768` | cpu | 27.419 ms | 1.430 ms | 27.417 ms | 1,195,102.1 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `SplitterLocks.NewFrameInheritsTrainingButCannotEnterAClosedHoldout` | 79.981 µs | 3.126 µs |
| `SplitterLocks.RebalancingReleasesOnlyMovableRows` | 37.802 µs | 582.000 ns |

</details>

<details>
<summary>random.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/splitter/benches/random.cpp) · [Tests](../../../apps/splitter/tests/random.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ShuffleAssignmentOrder/65536` | cpu | 1.721 ms | 180.186 µs | 1.741 ms | 38,083,043.0 |
| `ShuffleAssignmentOrder/1048576` | cpu | 56.004 ms | 7.796 ms | 56.481 ms | 18,723,201.3 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `SplitterRandom.FixedGeneratorSequenceAndEmptyInputs` | 23.995 µs | 290.000 ns |
| `SplitterRandom.EveryUnitOccursExactlyOnce` | 4.270 ms | 252.387 µs |

</details>

<details>
<summary>report.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../apps/splitter/benches/report.cpp) · [Tests](../../../apps/splitter/tests/report.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `SummarizeAllocation/2048` | cpu | 8.555 µs | 632.068 ns | 8.555 µs | 239,387,604.7 |
| `SummarizeAllocation/32768` | cpu | 470.362 µs | 20.528 µs | 470.371 µs | 69,665,438.8 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `SplitterReport.DistinguishCandidateOverlapFromConfirmedLeakage` | 223.973 µs | 451.000 ns |
| `SplitterReport.IncompleteHoldoutNeverLooksLikeFullCoverage` | 66.265 µs | 491.000 ns |
| `SplitterReport.ConflictingExclusionDoesNotRemoveLockedMembersEvenInPreview` | 33.894 µs | 872.000 ns |

</details>

<details>
<summary>targets.cpp · 3 kernels · 3 scenarios</summary>

[Benchmark](../../../apps/splitter/benches/targets.cpp) · [Tests](../../../apps/splitter/tests/targets.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `Apportion/3` | cpu | 91.961 ns | 4.281 ns | 91.953 ns | 32,622,460.8 |
| `Apportion/64` | cpu | 1.020 µs | 36.146 ns | 1.020 µs | 62,748,898.0 |
| `Apportion/4096` | cpu | 50.824 µs | 3.365 µs | 50.819 µs | 80,592,146.8 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `SplitterTargets.FractionalSharesTieByIdAndConserveEverySample` | 13.976 µs | 241.000 ns |
| `SplitterTargets.FullWidthTotalsAndInvalidWeights` | 24.637 µs | 81.000 ns |
| `SplitterTargets.ApportionmentIsIndependentOfInputOrderAcrossRemainders` | 4.034 ms | 179.139 µs |

</details>

<details>
<summary>time.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/splitter/benches/time.cpp) · [Tests](../../../apps/splitter/tests/time.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `PartitionTimeline/2048` | cpu | 205.303 µs | 13.899 µs | 205.563 µs | 9,975,499.1 |
| `PartitionTimeline/32768` | cpu | 5.462 ms | 531.259 µs | 5.462 ms | 5,999,269.1 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `SplitterTime.LinkedIntervalsBridgeIntermediateSweepsAndRespectExactGap` | 45.656 µs | 131.000 ns |
| `SplitterTime.ExtremeClockRangeAndMissingEvidence` | 53.341 µs | 882.000 ns |

</details>

## Earlier measurements
<!-- current:end -->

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

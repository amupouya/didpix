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
| `AllocateEqualPartitions/2048` | cpu | 2.639 ms | 103.024 µs | 2.639 ms | 775,974.0 |
| `AllocateEqualPartitions/32768` | cpu | 87.279 ms | 7.202 ms | 87.278 ms | 375,441.6 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `SplitterAllocate.SeededRandomIsStableAcrossInputOrders` | 49.652 ms | 347.836 µs |
| `SplitterAllocate.StratifyLabelsAndEnforcePerPartitionMinima` | 294.306 µs | 551.000 ns |
| `SplitterAllocate.NewSweepFollowsDriveAndDuplicateConflictPreservesHoldout` | 149.672 µs | 481.000 ns |
| `SplitterAllocate.ClosedHoldoutRejectsCropAndUnknownOriginsAreIncomplete` | 86.874 µs | 561.000 ns |
| `SplitterAllocate.TemporalSplitUsesRanksAndNeverInventsMissingTime` | 175.141 µs | 741.000 ns |
| `SplitterAllocate.ExcludedLeaderStillAllowsActiveMembersAndEmptySelections` | 124.996 µs | 1.543 µs |
| `SplitterAllocate.ASearchLimitIsNotProofOfAnImpossibleQuota` | 140.064 µs | 1.412 µs |
| `SplitterAllocate.ExhaustiveSmallProblemsAgreeWithIndependentOracle` | 25.371 ms | 217.902 µs |
| `SplitterAllocate.SoftStratificationBalancesRareLabelsWithoutQuotas` | 1.000 ms | 3.377 µs |
| `SplitterAllocate.BudgetAndCancellationApplyToTheWholeRequest` | 33.734 µs | 270.000 ns |

</details>

<details>
<summary>balance.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/splitter/benches/balance.cpp) · [Tests](../../../apps/splitter/tests/balance.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ScoreClassBalance/2048` | cpu | 390.546 µs | 26.748 µs | 390.534 µs | 5,243,936.2 |
| `ScoreClassBalance/32768` | cpu | 8.003 ms | 616.399 µs | 8.009 ms | 4,094,676.9 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `SplitterBalance.CountWholeGroupsAndUndoEveryLabel` | 88.417 µs | 4.328 µs |
| `SplitterBalance.AbsentClassAndOverflowRemainVisible` | 35.627 µs | 120.000 ns |

</details>

<details>
<summary>groups.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/splitter/benches/groups.cpp) · [Tests](../../../apps/splitter/tests/groups.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `GroupSimilarityEvidence/4096` | cpu | 158.985 µs | 9.380 µs | 159.171 µs | 25,763,403.9 |
| `GroupSimilarityEvidence/65536` | cpu | 6.107 ms | 581.919 µs | 6.107 ms | 10,730,850.0 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `SplitterGroups.ConfirmedSimilarityChainsThroughSynchronizedViews` | 30.117 µs | 411.000 ns |
| `SplitterGroups.RejectContradictionsBeforeApplyingTheThreshold` | 16.251 µs | 311.000 ns |

</details>

<details>
<summary>locks.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/splitter/benches/locks.cpp) · [Tests](../../../apps/splitter/tests/locks.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `FreezeHoldoutAssignments/2048` | cpu | 459.381 µs | 15.929 µs | 459.377 µs | 4,458,177.9 |
| `FreezeHoldoutAssignments/32768` | cpu | 21.743 ms | 857.382 µs | 21.743 ms | 1,507,069.0 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `SplitterLocks.NewFrameInheritsTrainingButCannotEnterAClosedHoldout` | 47.620 µs | 100.000 ns |
| `SplitterLocks.RebalancingReleasesOnlyMovableRows` | 29.676 µs | 141.000 ns |

</details>

<details>
<summary>random.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/splitter/benches/random.cpp) · [Tests](../../../apps/splitter/tests/random.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ShuffleAssignmentOrder/65536` | cpu | 1.620 ms | 124.766 µs | 1.620 ms | 40,456,021.4 |
| `ShuffleAssignmentOrder/1048576` | cpu | 53.966 ms | 3.588 ms | 53.966 ms | 19,430,381.8 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `SplitterRandom.FixedGeneratorSequenceAndEmptyInputs` | 21.561 µs | 20.000 ns |
| `SplitterRandom.EveryUnitOccursExactlyOnce` | 3.190 ms | 16.700 µs |

</details>

<details>
<summary>report.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../apps/splitter/benches/report.cpp) · [Tests](../../../apps/splitter/tests/report.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `SummarizeAllocation/2048` | cpu | 7.922 µs | 357.951 ns | 7.922 µs | 258,532,390.6 |
| `SummarizeAllocation/32768` | cpu | 332.669 µs | 12.207 µs | 332.668 µs | 98,500,459.2 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `SplitterReport.DistinguishCandidateOverlapFromConfirmedLeakage` | 180.060 µs | 4.389 µs |
| `SplitterReport.IncompleteHoldoutNeverLooksLikeFullCoverage` | 58.300 µs | 771.000 ns |
| `SplitterReport.ConflictingExclusionDoesNotRemoveLockedMembersEvenInPreview` | 29.817 µs | 121.000 ns |

</details>

<details>
<summary>targets.cpp · 3 kernels · 3 scenarios</summary>

[Benchmark](../../../apps/splitter/benches/targets.cpp) · [Tests](../../../apps/splitter/tests/targets.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `Apportion/3` | cpu | 80.299 ns | 2.788 ns | 80.295 ns | 37,360,144.7 |
| `Apportion/64` | cpu | 891.390 ns | 22.494 ns | 891.318 ns | 71,797,997.6 |
| `Apportion/4096` | cpu | 45.755 µs | 1.490 µs | 45.770 µs | 89,519,984.3 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `SplitterTargets.FractionalSharesTieByIdAndConserveEverySample` | 11.592 µs | 431.000 ns |
| `SplitterTargets.FullWidthTotalsAndInvalidWeights` | 22.373 µs | 109.000 ns |
| `SplitterTargets.ApportionmentIsIndependentOfInputOrderAcrossRemainders` | 3.156 ms | 28.193 µs |

</details>

<details>
<summary>time.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/splitter/benches/time.cpp) · [Tests](../../../apps/splitter/tests/time.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `PartitionTimeline/2048` | cpu | 194.329 µs | 16.062 µs | 194.345 µs | 10,538,830.5 |
| `PartitionTimeline/32768` | cpu | 4.376 ms | 172.282 µs | 4.376 ms | 7,488,323.6 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `SplitterTime.LinkedIntervalsBridgeIntermediateSweepsAndRespectExactGap` | 37.731 µs | 240.000 ns |
| `SplitterTime.ExtremeClockRangeAndMissingEvidence` | 45.857 µs | 412.000 ns |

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

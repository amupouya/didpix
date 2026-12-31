# buf · modules

<!-- current:start -->
[Current suite](../README.md#current-suite) · [Measurement method](../README.md#current-method)

## Current run

**4 file pairs · 8 kernel cases · 27 scenarios**. Open a file to see its results. CUDA marks cases taken from the GPU-enabled build.

<details>
<summary>access.cpp · 2 kernels · 6 scenarios</summary>

[Benchmark](../../../modules/buf/benches/access.cpp) · [Tests](../../../modules/buf/tests/access.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `CheckDisjointRanges/64` | cpu | 72.783 ns | 5.550 ns | 72.776 ns | 1,758,658,350.6 |
| `CheckDisjointRanges/4096` | cpu | 3.482 µs | 150.643 ns | 3.482 µs | 2,352,625,530.2 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Alias.MatchesAnIndependentByteMembershipTableForAllSubranges` | 983.336 µs | 4.639 µs |
| `Alias.CrossTypeContactDetectsASingleSharedByte` | 10.019 µs | 30.000 ns |
| `Alias.IndependentAllocationsDoNotOverlap` | 53.060 µs | 582.000 ns |
| `Alias.FootprintIncludesGapsAndExcludesTheUnusedTail` | 4.168 µs | 9.000 ns |
| `Output.RestrictsWritableCapacityWithoutTouchingTheTail` | 7.103 µs | 89.000 ns |
| `Output.ExactBatchRejectsMismatchedAndAliasedDestinations` | 12.493 µs | 230.000 ns |

</details>

<details>
<summary>batch.cpp · 2 kernels · 6 scenarios</summary>

[Benchmark](../../../modules/buf/benches/batch.cpp) · [Tests](../../../modules/buf/tests/batch.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `PlanBatches/1024` | cpu | 5.818 ns | 0.154 ns | 5.857 ns | 175,991,951,364.1 |
| `PlanBatches/1048576` | cpu | 6.101 µs | 265.861 ns | 6.135 µs | 171,871,155,041.2 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Batch.AppliesBothLimitsAndFixedOverhead` | 11.582 µs | 290.000 ns |
| `Batch.LargeCountsDoNotRequireAFullSizeProduct` | 5.170 µs | 10.000 ns |
| `Batch.MatchesAnIncrementalBudgetOracle` | 1.669 ms | 28.394 µs |
| `Batch.ProcessesAnUnevenDatasetWithinCallerStorage` | 10.105 ms | 131.128 µs |
| `Workspace.VerifiesExactWorstCaseAndOverflow` | 36.689 µs | 1.564 µs |
| `Workspace.EveryStartingOffsetFitsWithWorstCaseSlack` | 24.667 µs | 150.000 ns |

</details>

<details>
<summary>size.cpp · 2 kernels · 5 scenarios</summary>

[Benchmark](../../../modules/buf/benches/size.cpp) · [Tests](../../../modules/buf/tests/size.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `CheckedShapes/64` | cpu | 375.055 ns | 42.442 ns | 375.324 ns | 170,641,839.3 |
| `CheckedShapes/4096` | cpu | 22.118 µs | 965.618 ns | 22.116 µs | 185,184,519.7 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Size.ExactArithmeticAtTheLimit` | 11.712 µs | 240.000 ns |
| `Size.ScalarEmptyAndOverflowingShapes` | 6.372 µs | 200.000 ns |
| `Size.RoundingHandlesAnAlignedMaximumWithoutAddingPadding` | 11.813 µs | 41.000 ns |
| `Range.SliceAliasesOnlyTheRequestedElements` | 3.376 µs | 50.000 ns |
| `Range.ChecksBoundsBeforeAddingOffsets` | 10.930 µs | 681.000 ns |

</details>

<details>
<summary>view.cpp · 2 kernels · 10 scenarios</summary>

[Benchmark](../../../modules/buf/benches/view.cpp) · [Tests](../../../modules/buf/tests/view.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ViewStrided/64` | cpu | 42.614 ns | 0.675 ns | 42.610 ns | 1,501,837,288.4 |
| `ViewStrided/4096` | cpu | 2.231 µs | 51.627 ns | 2.232 µs | 1,836,202,120.9 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Storage.VerifiesByteCapacityAndAddressBeforeTypedAccess` | 12.063 µs | 131.000 ns |
| `View.CompactLayoutIsBorrowedAndMetadataIsCopied` | 10.820 µs | 250.000 ns |
| `View.ReadOnlyAccessCannotEscalateOrBorrowATemporaryContainer` | 6.863 µs | 61.000 ns |
| `View.OwnerRetainedAcrossDeferredUse` | 5.470 µs | 351.000 ns |
| `View.PaddedReversedRowsKeepSentinels` | 6.833 µs | 70.000 ns |
| `View.ScalarEmptyAndSingletonAxes` | 16.221 µs | 650.000 ns |
| `View.RejectsOverrunOverflowAndWritableAlias` | 35.336 µs | 6.411 µs |
| `View.RejectsOversizedLogicalCountsEvenWithRepeatedAddresses` | 10.159 µs | 821.000 ns |
| `View.PermutedVolumeAgreesWithEnumeratedSourceIndices` | 6.372 µs | 361.000 ns |
| `View.EveryAcceptedSmallWritableLayoutHasDistinctAddresses` | 646.270 µs | 22.572 µs |

</details>

## Earlier measurements
<!-- current:end -->

[All reports](../README.md) · [Method](../README.md#method) · [Tutorial](../../tutor/storage.md) · [Component](../../../modules/buf)

**4 file pairs · 8 Release cases · 27 Debug scenarios**

Checked shapes, borrowed memory, strides and batch limits. Planning work does not include allocation of the described payload.

## Measurements

[access](#access) · [batch](#batch) · [size](#size) · [view](#view)

Median and MAD use the indicated clock. Wall is the median elapsed time.
Units/s counts the work units defined in each source. Open a scenario table
for full test times including fixtures and assertions.

### access

[Benchmark](../../../modules/buf/benches/access.cpp) · [Correctness tests](../../../modules/buf/tests/access.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `CheckDisjointRanges/64` | CPU | 73.3 ns | 9.4 ns | 73.3 ns | 1,746,012,399 |
| `CheckDisjointRanges/4096` | CPU | 3.93 µs | 706.6 ns | 3.93 µs | 2,083,400,878 |

<details>
<summary>Debug scenarios (6)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Alias.MatchesAnIndependentByteMembershipTableForAllSubranges` | 1.247 ms | 21.41 µs |
| `Alias.CrossTypeContactDetectsASingleSharedByte` | 14.36 µs | 3.68 µs |
| `Alias.IndependentAllocationsDoNotOverlap` | 47.98 µs | 2.38 µs |
| `Alias.FootprintIncludesGapsAndExcludesTheUnusedTail` | 5.03 µs | 612.0 ns |
| `Output.RestrictsWritableCapacityWithoutTouchingTheTail` | 8.27 µs | 1.33 µs |
| `Output.ExactBatchRejectsMismatchedAndAliasedDestinations` | 12.78 µs | 321.0 ns |

</details>

### batch

[Benchmark](../../../modules/buf/benches/batch.cpp) · [Correctness tests](../../../modules/buf/tests/batch.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `PlanBatches/1024` | CPU | 6.2 ns | 0.9 ns | 6.2 ns | 165,081,169,837 |
| `PlanBatches/1048576` | CPU | 6.34 µs | 878.1 ns | 6.34 µs | 165,418,756,841 |

<details>
<summary>Debug scenarios (6)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Batch.AppliesBothLimitsAndFixedOverhead` | 12.44 µs | 751.0 ns |
| `Batch.LargeCountsDoNotRequireAFullSizeProduct` | 5.93 µs | 551.0 ns |
| `Batch.MatchesAnIncrementalBudgetOracle` | 2.562 ms | 548.91 µs |
| `Batch.ProcessesAnUnevenDatasetWithinCallerStorage` | 12.825 ms | 14.26 µs |
| `Workspace.VerifiesExactWorstCaseAndOverflow` | 41.91 µs | 3.93 µs |
| `Workspace.EveryStartingOffsetFitsWithWorstCaseSlack` | 36.60 µs | 1.08 µs |

</details>

### size

[Benchmark](../../../modules/buf/benches/size.cpp) · [Correctness tests](../../../modules/buf/tests/size.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `CheckedShapes/64` | CPU | 382.4 ns | 12.2 ns | 382.6 ns | 167,361,677 |
| `CheckedShapes/4096` | CPU | 23.37 µs | 1.36 µs | 23.37 µs | 175,250,301 |

<details>
<summary>Debug scenarios (5)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Size.ExactArithmeticAtTheLimit` | 15.94 µs | 2.97 µs |
| `Size.ScalarEmptyAndOverflowingShapes` | 8.47 µs | 1.23 µs |
| `Size.RoundingHandlesAnAlignedMaximumWithoutAddingPadding` | 15.82 µs | 1.83 µs |
| `Range.SliceAliasesOnlyTheRequestedElements` | 4.60 µs | 991.0 ns |
| `Range.ChecksBoundsBeforeAddingOffsets` | 16.45 µs | 1.34 µs |

</details>

### view

[Benchmark](../../../modules/buf/benches/view.cpp) · [Correctness tests](../../../modules/buf/tests/view.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ViewStrided/64` | CPU | 47.0 ns | 3.1 ns | 47.0 ns | 1,360,586,581 |
| `ViewStrided/4096` | CPU | 2.42 µs | 330.6 ns | 2.42 µs | 1,694,614,279 |

<details>
<summary>Debug scenarios (10)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Storage.VerifiesByteCapacityAndAddressBeforeTypedAccess` | 15.65 µs | 2.72 µs |
| `View.CompactLayoutIsBorrowedAndMetadataIsCopied` | 14.22 µs | 2.27 µs |
| `View.ReadOnlyAccessCannotEscalateOrBorrowATemporaryContainer` | 8.29 µs | 1.63 µs |
| `View.OwnerRetainedAcrossDeferredUse` | 6.46 µs | 761.0 ns |
| `View.PaddedReversedRowsKeepSentinels` | 10.92 µs | 1.69 µs |
| `View.ScalarEmptyAndSingletonAxes` | 17.26 µs | 3.21 µs |
| `View.RejectsOverrunOverflowAndWritableAlias` | 37.01 µs | 8.16 µs |
| `View.RejectsOversizedLogicalCountsEvenWithRepeatedAddresses` | 12.62 µs | 2.54 µs |
| `View.PermutedVolumeAgreesWithEnumeratedSourceIndices` | 8.85 µs | 1.57 µs |
| `View.EveryAcceptedSmallWritableLayoutHasDistinctAddresses` | 868.90 µs | 72.09 µs |

</details>

[All reports](../README.md) · [Reproduce locally](../../../benches/README.md)

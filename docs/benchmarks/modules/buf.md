# buf · modules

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

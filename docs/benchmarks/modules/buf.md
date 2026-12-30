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
| `CheckDisjointRanges/64` | CPU | 92.1 ns | 1.3 ns | 92.2 ns | 1,390,246,127 |
| `CheckDisjointRanges/4096` | CPU | 4.81 µs | 111.4 ns | 4.80 µs | 1,704,815,859 |

<details>
<summary>Debug scenarios (6)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Alias.MatchesAnIndependentByteMembershipTableForAllSubranges` | 1.190 ms | 3.63 µs |
| `Alias.CrossTypeContactDetectsASingleSharedByte` | 12.81 µs | 1.88 µs |
| `Alias.IndependentAllocationsDoNotOverlap` | 40.02 µs | 421.0 ns |
| `Alias.FootprintIncludesGapsAndExcludesTheUnusedTail` | 4.78 µs | 321.0 ns |
| `Output.RestrictsWritableCapacityWithoutTouchingTheTail` | 8.47 µs | 301.0 ns |
| `Output.ExactBatchRejectsMismatchedAndAliasedDestinations` | 16.53 µs | 209.0 ns |

</details>

### batch

[Benchmark](../../../modules/buf/benches/batch.cpp) · [Correctness tests](../../../modules/buf/tests/batch.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `PlanBatches/1024` | CPU | 5.8 ns | 0.1 ns | 5.8 ns | 177,783,490,912 |
| `PlanBatches/1048576` | CPU | 6.16 µs | 374.0 ns | 6.17 µs | 170,188,978,748 |

<details>
<summary>Debug scenarios (6)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Batch.AppliesBothLimitsAndFixedOverhead` | 15.40 µs | 61.0 ns |
| `Batch.LargeCountsDoNotRequireAFullSizeProduct` | 6.70 µs | 39.0 ns |
| `Batch.MatchesAnIncrementalBudgetOracle` | 2.207 ms | 11.44 µs |
| `Batch.ProcessesAnUnevenDatasetWithinCallerStorage` | 11.577 ms | 262.93 µs |
| `Workspace.VerifiesExactWorstCaseAndOverflow` | 42.25 µs | 741.0 ns |
| `Workspace.EveryStartingOffsetFitsWithWorstCaseSlack` | 31.99 µs | 20.0 ns |

</details>

### size

[Benchmark](../../../modules/buf/benches/size.cpp) · [Correctness tests](../../../modules/buf/tests/size.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `CheckedShapes/64` | CPU | 458.5 ns | 33.7 ns | 458.5 ns | 139,575,913 |
| `CheckedShapes/4096` | CPU | 28.18 µs | 1.35 µs | 28.18 µs | 145,351,942 |

<details>
<summary>Debug scenarios (5)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Size.ExactArithmeticAtTheLimit` | 15.63 µs | 21.0 ns |
| `Size.ScalarEmptyAndOverflowingShapes` | 7.89 µs | 240.0 ns |
| `Size.RoundingHandlesAnAlignedMaximumWithoutAddingPadding` | 15.79 µs | 69.0 ns |
| `Range.SliceAliasesOnlyTheRequestedElements` | 4.38 µs | 141.0 ns |
| `Range.ChecksBoundsBeforeAddingOffsets` | 14.10 µs | 200.0 ns |

</details>

### view

[Benchmark](../../../modules/buf/benches/view.cpp) · [Correctness tests](../../../modules/buf/tests/view.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ViewStrided/64` | CPU | 57.1 ns | 1.6 ns | 57.1 ns | 1,121,127,699 |
| `ViewStrided/4096` | CPU | 2.71 µs | 30.2 ns | 2.71 µs | 1,511,227,083 |

<details>
<summary>Debug scenarios (10)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Storage.VerifiesByteCapacityAndAddressBeforeTypedAccess` | 15.89 µs | 461.0 ns |
| `View.CompactLayoutIsBorrowedAndMetadataIsCopied` | 14.15 µs | 99.0 ns |
| `View.ReadOnlyAccessCannotEscalateOrBorrowATemporaryContainer` | 11.77 µs | 3.90 µs |
| `View.OwnerRetainedAcrossDeferredUse` | 5.89 µs | 110.0 ns |
| `View.PaddedReversedRowsKeepSentinels` | 8.52 µs | 80.0 ns |
| `View.ScalarEmptyAndSingletonAxes` | 16.52 µs | 49.0 ns |
| `View.RejectsOverrunOverflowAndWritableAlias` | 38.38 µs | 1.42 µs |
| `View.RejectsOversizedLogicalCountsEvenWithRepeatedAddresses` | 12.60 µs | 251.0 ns |
| `View.PermutedVolumeAgreesWithEnumeratedSourceIndices` | 8.16 µs | 190.0 ns |
| `View.EveryAcceptedSmallWritableLayoutHasDistinctAddresses` | 791.51 µs | 120.0 ns |

</details>

[All reports](../README.md) · [Reproduce locally](../../../benches/README.md)

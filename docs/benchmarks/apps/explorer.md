# explorer · workflows

[All reports](../README.md) · [Method](../README.md#method) · [Tutorial](../../tutor/workflows.md) · [Component](../../../apps/explorer)

**6 file pairs · 14 Release cases · 22 Debug scenarios**

Dataset navigation, gallery indexing, filtering and preview selection. The results exclude rendering a user interface.

## Measurements

[cloud](#cloud) · [handoff](#handoff) · [inventory](#inventory) · [page](#page) · [preview](#preview) · [search](#search)

Median and MAD use the indicated clock. Wall is the median elapsed time.
Units/s counts the work units defined in each source. Open a scenario table
for full test times including fixtures and assertions.

### cloud

[Benchmark](../../../apps/explorer/benches/cloud.cpp) · [Correctness tests](../../../apps/explorer/tests/cloud.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `PickVisibleVoxels/1024` | CPU | 13.66 µs | 515.5 ns | 13.73 µs | 74,948,698 |
| `PickVisibleVoxels/16384` | CPU | 292.86 µs | 21.03 µs | 292.85 µs | 55,945,554 |

<details>
<summary>Debug scenarios (1)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Cloud.VisibleVoxelRetainsOriginalPointAndAllContributorIdentities` | 67.18 µs | 8.01 µs |

</details>

### handoff

[Benchmark](../../../apps/explorer/benches/handoff.cpp) · [Correctness tests](../../../apps/explorer/tests/handoff.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `CollectSnapshot/1024` | CPU | 71.55 µs | 4.46 µs | 71.54 µs | 14,311,694 |
| `CollectSnapshot/16384` | CPU | 1.533 ms | 170.66 µs | 1.533 ms | 10,687,247 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Handoff.ExplicitScanRejectsPartialMembershipAndInsufficientBudgets` | 107.22 µs | 5.32 µs |
| `Handoff.NoSilentReplacementsOrPartialQueue` | 45.72 µs | 89.0 ns |
| `Handoff.ObjectAmbiguityAndIndependentParentRevisions` | 31.75 µs | 291.0 ns |

</details>

### inventory

[Benchmark](../../../apps/explorer/benches/inventory.cpp) · [Correctness tests](../../../apps/explorer/tests/inventory.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `PairInventory/1024` | CPU | 351.47 µs | 18.12 µs | 351.44 µs | 2,913,482 |
| `PairInventory/16384` | CPU | 9.052 ms | 308.06 µs | 9.052 ms | 1,810,013 |

<details>
<summary>Debug scenarios (6)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Inventory.CompetingFolderConventionsStayVisible` | 53.82 µs | 370.0 ns |
| `Inventory.MixedPatchReportsRemovalAndAddition` | 24.05 µs | 480.0 ns |
| `Inventory.ResolveOnlyWithCompleteStructuralEvidence` | 138.71 µs | 15.44 µs |
| `Inventory.SameStemNeverPicksTheFirstImage` | 36.48 µs | 611.0 ns |
| `Inventory.RefreshSharesOtherBlocksAndPreservesOriginal` | 49.38 µs | 872.0 ns |
| `Inventory.CompetingExtensionsAndOrphanCountEveryResource` | 31.22 µs | 6.25 µs |

</details>

### page

[Benchmark](../../../apps/explorer/benches/page.cpp) · [Correctness tests](../../../apps/explorer/tests/page.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ReadSnapshotPage/1024` | CPU | 43.23 µs | 3.82 µs | 43.22 µs | 23,689,989 |
| `ReadSnapshotPage/16384` | CPU | 1.020 ms | 127.33 µs | 1.020 ms | 16,059,021 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Page.SparseKeysRetainDatasetAndOwningSnapshot` | 53.88 µs | 491.0 ns |
| `Page.EmptyWindowAdvancesAndRejectsChangedInputs` | 73.15 µs | 9.38 µs |
| `Page.MissingFileAndUnknownCoverageRemainDistinct` | 22.88 µs | 561.0 ns |
| `Page.BoundedInvalidAndCancelledRequests` | 34.52 µs | 381.0 ns |

</details>

### preview

[Benchmark](../../../apps/explorer/benches/preview.cpp) · [Correctness tests](../../../apps/explorer/tests/preview.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `PreviewPng/32/0` | CPU | 6.41 µs | 572.1 ns | 6.41 µs | 159,680,465 |
| `PreviewPng/512/0` | CPU | 896.98 µs | 44.19 µs | 899.83 µs | 292,250,904 |
| `PreviewPng/32/1` | CPU | 8.12 µs | 647.1 ns | 8.12 µs | 126,063,500 |
| `PreviewPng/512/1` | CPU | 907.08 µs | 83.10 µs | 907.09 µs | 288,998,317 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Preview.JPEGMetadataDrivesRotatedThumbnail` | 180.48 µs | 18.73 µs |
| `Preview.DecodeOnlyVisibleAssetAndOrientOnce` | 294.13 µs | 11.31 µs |
| `Preview.TileReadsUseSourceCoordinatesAndBoundScratch` | 219.94 µs | 13.03 µs |
| `Preview.LinkedViewsPreserveMissingSensorsAndOriginalPoint` | 51.73 µs | 5.09 µs |

</details>

### search

[Benchmark](../../../apps/explorer/benches/search.cpp) · [Correctness tests](../../../apps/explorer/tests/search.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `IndexMultilabelGallery/1024` | CPU | 958.73 µs | 36.26 µs | 958.72 µs | 1,068,082 |
| `IndexMultilabelGallery/16384` | CPU | 25.003 ms | 2.626 ms | 25.004 ms | 655,276 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Search.ClassCountsDoNotDuplicateMultilabelObjects` | 106.92 µs | 3.33 µs |
| `Search.InvalidateOnlyChangedViewsAcrossRevisions` | 48.09 µs | 2.06 µs |
| `Search.StableBoundedRankingAgreesWithFullSort` | 1.974 ms | 53.48 µs |
| `Search.ConstantGrayImageHasZeroPerceptualHash` | 59.38 µs | 1.33 µs |

</details>

[All reports](../README.md) · [Reproduce locally](../../../benches/README.md)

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
| `PickVisibleVoxels/1024` | CPU | 17.56 µs | 989.7 ns | 17.58 µs | 58,322,302 |
| `PickVisibleVoxels/16384` | CPU | 341.77 µs | 15.42 µs | 341.73 µs | 47,939,115 |

<details>
<summary>Debug scenarios (1)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Cloud.VisibleVoxelRetainsOriginalPointAndAllContributorIdentities` | 63.59 µs | 731.0 ns |

</details>

### handoff

[Benchmark](../../../apps/explorer/benches/handoff.cpp) · [Correctness tests](../../../apps/explorer/tests/handoff.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `CollectSnapshot/1024` | CPU | 98.36 µs | 6.38 µs | 98.35 µs | 10,410,508 |
| `CollectSnapshot/16384` | CPU | 2.045 ms | 86.36 µs | 2.045 ms | 8,010,885 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Handoff.ExplicitScanRejectsPartialMembershipAndInsufficientBudgets` | 123.67 µs | 352.0 ns |
| `Handoff.NoSilentReplacementsOrPartialQueue` | 55.73 µs | 40.0 ns |
| `Handoff.ObjectAmbiguityAndIndependentParentRevisions` | 38.62 µs | 2.65 µs |

</details>

### inventory

[Benchmark](../../../apps/explorer/benches/inventory.cpp) · [Correctness tests](../../../apps/explorer/tests/inventory.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `PairInventory/1024` | CPU | 461.01 µs | 25.27 µs | 461.00 µs | 2,221,189 |
| `PairInventory/16384` | CPU | 12.156 ms | 690.66 µs | 12.156 ms | 1,347,819 |

<details>
<summary>Debug scenarios (6)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Inventory.CompetingFolderConventionsStayVisible` | 66.68 µs | 1.43 µs |
| `Inventory.MixedPatchReportsRemovalAndAddition` | 29.50 µs | 140.0 ns |
| `Inventory.ResolveOnlyWithCompleteStructuralEvidence` | 156.82 µs | 1.85 µs |
| `Inventory.SameStemNeverPicksTheFirstImage` | 45.60 µs | 601.0 ns |
| `Inventory.RefreshSharesOtherBlocksAndPreservesOriginal` | 58.41 µs | 260.0 ns |
| `Inventory.CompetingExtensionsAndOrphanCountEveryResource` | 31.17 µs | 702.0 ns |

</details>

### page

[Benchmark](../../../apps/explorer/benches/page.cpp) · [Correctness tests](../../../apps/explorer/tests/page.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ReadSnapshotPage/1024` | CPU | 69.50 µs | 6.57 µs | 69.49 µs | 14,732,956 |
| `ReadSnapshotPage/16384` | CPU | 1.334 ms | 116.36 µs | 1.334 ms | 12,283,958 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Page.SparseKeysRetainDatasetAndOwningSnapshot` | 65.48 µs | 220.0 ns |
| `Page.EmptyWindowAdvancesAndRejectsChangedInputs` | 81.57 µs | 591.0 ns |
| `Page.MissingFileAndUnknownCoverageRemainDistinct` | 27.59 µs | 652.0 ns |
| `Page.BoundedInvalidAndCancelledRequests` | 42.82 µs | 71.0 ns |

</details>

### preview

[Benchmark](../../../apps/explorer/benches/preview.cpp) · [Correctness tests](../../../apps/explorer/tests/preview.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `PreviewPng/32/0` | CPU | 8.82 µs | 552.5 ns | 9.00 µs | 116,104,553 |
| `PreviewPng/512/0` | CPU | 1.142 ms | 74.71 µs | 1.142 ms | 229,586,473 |
| `PreviewPng/32/1` | CPU | 12.21 µs | 936.1 ns | 12.21 µs | 83,862,001 |
| `PreviewPng/512/1` | CPU | 1.286 ms | 125.68 µs | 1.286 ms | 203,852,468 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Preview.JPEGMetadataDrivesRotatedThumbnail` | 174.47 µs | 1.66 µs |
| `Preview.DecodeOnlyVisibleAssetAndOrientOnce` | 308.59 µs | 39.74 µs |
| `Preview.TileReadsUseSourceCoordinatesAndBoundScratch` | 208.07 µs | 5.16 µs |
| `Preview.LinkedViewsPreserveMissingSensorsAndOriginalPoint` | 49.65 µs | 31.0 ns |

</details>

### search

[Benchmark](../../../apps/explorer/benches/search.cpp) · [Correctness tests](../../../apps/explorer/tests/search.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `IndexMultilabelGallery/1024` | CPU | 1.375 ms | 164.00 µs | 1.376 ms | 744,591 |
| `IndexMultilabelGallery/16384` | CPU | 34.305 ms | 3.350 ms | 34.306 ms | 477,596 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Search.ClassCountsDoNotDuplicateMultilabelObjects` | 93.41 µs | 641.0 ns |
| `Search.InvalidateOnlyChangedViewsAcrossRevisions` | 48.71 µs | 802.0 ns |
| `Search.StableBoundedRankingAgreesWithFullSort` | 2.233 ms | 29.02 µs |
| `Search.ConstantGrayImageHasZeroPerceptualHash` | 63.89 µs | 511.0 ns |

</details>

[All reports](../README.md) · [Reproduce locally](../../../benches/README.md)

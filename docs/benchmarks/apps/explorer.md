# explorer · workflows

<!-- current:start -->
[Current suite](../README.md#current-suite) · [Measurement method](../README.md#current-method)

## Current run

**6 file pairs · 14 kernel cases · 22 scenarios**. Open a file to see its results. CUDA marks cases taken from the GPU-enabled build.

<details>
<summary>cloud.cpp · 2 kernels · 1 scenarios</summary>

[Benchmark](../../../apps/explorer/benches/cloud.cpp) · [Tests](../../../apps/explorer/tests/cloud.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `PickVisibleVoxels/1024` | cpu | 16.546 µs | 1.835 µs | 17.613 µs | 61,889,609.5 |
| `PickVisibleVoxels/16384` | cpu | 329.774 µs | 14.807 µs | 329.791 µs | 49,682,442.2 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Cloud.VisibleVoxelRetainsOriginalPointAndAllContributorIdentities` | 81.714 µs | 8.295 µs |

</details>

<details>
<summary>handoff.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../apps/explorer/benches/handoff.cpp) · [Tests](../../../apps/explorer/tests/handoff.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `CollectSnapshot/1024` | cpu | 85.050 µs | 1.903 µs | 85.161 µs | 12,039,940.9 |
| `CollectSnapshot/16384` | cpu | 1.902 ms | 118.978 µs | 1.901 ms | 8,616,161.1 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Handoff.ExplicitScanRejectsPartialMembershipAndInsufficientBudgets` | 139.984 µs | 2.505 µs |
| `Handoff.NoSilentReplacementsOrPartialQueue` | 64.422 µs | 4.169 µs |
| `Handoff.ObjectAmbiguityAndIndependentParentRevisions` | 42.751 µs | 170.000 ns |

</details>

<details>
<summary>inventory.cpp · 2 kernels · 6 scenarios</summary>

[Benchmark](../../../apps/explorer/benches/inventory.cpp) · [Tests](../../../apps/explorer/tests/inventory.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `PairInventory/1024` | cpu | 389.657 µs | 25.437 µs | 389.888 µs | 2,627,951.7 |
| `PairInventory/16384` | cpu | 12.642 ms | 1.814 ms | 12.996 ms | 1,296,011.1 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Inventory.CompetingFolderConventionsStayVisible` | 68.990 µs | 50.000 ns |
| `Inventory.MixedPatchReportsRemovalAndAddition` | 34.986 µs | 3.607 µs |
| `Inventory.ResolveOnlyWithCompleteStructuralEvidence` | 165.202 µs | 1.373 µs |
| `Inventory.SameStemNeverPicksTheFirstImage` | 54.302 µs | 481.000 ns |
| `Inventory.RefreshSharesOtherBlocksAndPreservesOriginal` | 68.219 µs | 2.505 µs |
| `Inventory.CompetingExtensionsAndOrphanCountEveryResource` | 33.844 µs | 1.082 µs |

</details>

<details>
<summary>page.cpp · 2 kernels · 4 scenarios</summary>

[Benchmark](../../../apps/explorer/benches/page.cpp) · [Tests](../../../apps/explorer/tests/page.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ReadSnapshotPage/1024` | cpu | 66.906 µs | 9.875 µs | 66.898 µs | 15,305,167.6 |
| `ReadSnapshotPage/16384` | cpu | 1.263 ms | 121.886 µs | 1.263 ms | 12,971,332.3 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Page.SparseKeysRetainDatasetAndOwningSnapshot` | 75.743 µs | 5.631 µs |
| `Page.EmptyWindowAdvancesAndRejectsChangedInputs` | 93.968 µs | 10.862 µs |
| `Page.MissingFileAndUnknownCoverageRemainDistinct` | 31.790 µs | 1.362 µs |
| `Page.BoundedInvalidAndCancelledRequests` | 45.586 µs | 1.212 µs |

</details>

<details>
<summary>preview.cpp · 4 kernels · 4 scenarios</summary>

[Benchmark](../../../apps/explorer/benches/preview.cpp) · [Tests](../../../apps/explorer/tests/preview.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `PreviewPng/32/0` | cpu | 7.656 µs | 1.188 µs | 7.800 µs | 133,753,939.3 |
| `PreviewPng/512/0` | cpu | 1.034 ms | 63.785 µs | 1.034 ms | 253,595,345.7 |
| `PreviewPng/32/1` | cpu | 11.956 µs | 3.018 µs | 12.007 µs | 85,646,440.8 |
| `PreviewPng/512/1` | cpu | 1.083 ms | 140.626 µs | 1.081 ms | 242,037,463.8 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Preview.JPEGMetadataDrivesRotatedThumbnail` | 203.805 µs | 17.313 µs |
| `Preview.DecodeOnlyVisibleAssetAndOrientOnce` | 352.916 µs | 9.789 µs |
| `Preview.TileReadsUseSourceCoordinatesAndBoundScratch` | 246.085 µs | 17.273 µs |
| `Preview.LinkedViewsPreserveMissingSensorsAndOriginalPoint` | 58.400 µs | 3.496 µs |

</details>

<details>
<summary>search.cpp · 2 kernels · 4 scenarios</summary>

[Benchmark](../../../apps/explorer/benches/search.cpp) · [Tests](../../../apps/explorer/tests/search.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `IndexMultilabelGallery/1024` | cpu | 1.037 ms | 92.661 µs | 1.037 ms | 987,766.5 |
| `IndexMultilabelGallery/16384` | cpu | 28.074 ms | 396.917 µs | 28.458 ms | 583,590.7 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Search.ClassCountsDoNotDuplicateMultilabelObjects` | 124.876 µs | 13.796 µs |
| `Search.InvalidateOnlyChangedViewsAcrossRevisions` | 61.927 µs | 240.000 ns |
| `Search.StableBoundedRankingAgreesWithFullSort` | 2.560 ms | 56.398 µs |
| `Search.ConstantGrayImageHasZeroPerceptualHash` | 69.300 µs | 5.211 µs |

</details>

## Earlier measurements
<!-- current:end -->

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

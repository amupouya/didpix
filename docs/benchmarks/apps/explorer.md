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
| `PickVisibleVoxels/1024` | cpu | 14.576 µs | 1.912 µs | 14.574 µs | 70,254,349.4 |
| `PickVisibleVoxels/16384` | cpu | 263.036 µs | 43.024 µs | 263.034 µs | 62,288,003.7 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Cloud.VisibleVoxelRetainsOriginalPointAndAllContributorIdentities` | 53.060 µs | 5.290 µs |

</details>

<details>
<summary>handoff.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../apps/explorer/benches/handoff.cpp) · [Tests](../../../apps/explorer/tests/handoff.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `CollectSnapshot/1024` | cpu | 83.300 µs | 20.475 µs | 85.565 µs | 12,292,859.9 |
| `CollectSnapshot/16384` | cpu | 1.708 ms | 337.202 µs | 1.708 ms | 9,590,249.9 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Handoff.ExplicitScanRejectsPartialMembershipAndInsufficientBudgets` | 100.710 µs | 12.343 µs |
| `Handoff.NoSilentReplacementsOrPartialQueue` | 45.195 µs | 2.444 µs |
| `Handoff.ObjectAmbiguityAndIndependentParentRevisions` | 30.257 µs | 431.000 ns |

</details>

<details>
<summary>inventory.cpp · 2 kernels · 6 scenarios</summary>

[Benchmark](../../../apps/explorer/benches/inventory.cpp) · [Tests](../../../apps/explorer/tests/inventory.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `PairInventory/1024` | cpu | 373.364 µs | 53.466 µs | 373.345 µs | 2,742,631.9 |
| `PairInventory/16384` | cpu | 9.987 ms | 484.701 µs | 9.987 ms | 1,640,516.2 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Inventory.CompetingFolderConventionsStayVisible` | 52.799 µs | 431.000 ns |
| `Inventory.MixedPatchReportsRemovalAndAddition` | 23.454 µs | 70.000 ns |
| `Inventory.ResolveOnlyWithCompleteStructuralEvidence` | 120.758 µs | 3.296 µs |
| `Inventory.SameStemNeverPicksTheFirstImage` | 35.407 µs | 871.000 ns |
| `Inventory.RefreshSharesOtherBlocksAndPreservesOriginal` | 46.838 µs | 1.502 µs |
| `Inventory.CompetingExtensionsAndOrphanCountEveryResource` | 24.025 µs | 40.000 ns |

</details>

<details>
<summary>page.cpp · 2 kernels · 4 scenarios</summary>

[Benchmark](../../../apps/explorer/benches/page.cpp) · [Tests](../../../apps/explorer/tests/page.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ReadSnapshotPage/1024` | cpu | 57.094 µs | 2.387 µs | 57.127 µs | 17,935,428.9 |
| `ReadSnapshotPage/16384` | cpu | 1.004 ms | 58.881 µs | 1.004 ms | 16,322,904.3 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Page.SparseKeysRetainDatasetAndOwningSnapshot` | 53.882 µs | 4.188 µs |
| `Page.EmptyWindowAdvancesAndRejectsChangedInputs` | 63.390 µs | 1.222 µs |
| `Page.MissingFileAndUnknownCoverageRemainDistinct` | 22.673 µs | 151.000 ns |
| `Page.BoundedInvalidAndCancelledRequests` | 33.934 µs | 160.000 ns |

</details>

<details>
<summary>preview.cpp · 4 kernels · 4 scenarios</summary>

[Benchmark](../../../apps/explorer/benches/preview.cpp) · [Tests](../../../apps/explorer/tests/preview.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `PreviewPng/32/0` | cpu | 6.672 µs | 239.141 ns | 6.672 µs | 153,466,483.5 |
| `PreviewPng/512/0` | cpu | 855.338 µs | 64.450 µs | 855.328 µs | 306,480,190.6 |
| `PreviewPng/32/1` | cpu | 8.029 µs | 148.269 ns | 8.028 µs | 127,544,311.6 |
| `PreviewPng/512/1` | cpu | 889.769 µs | 17.308 µs | 889.914 µs | 294,620,206.3 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Preview.JPEGMetadataDrivesRotatedThumbnail` | 140.344 µs | 4.870 µs |
| `Preview.DecodeOnlyVisibleAssetAndOrientOnce` | 233.069 µs | 4.630 µs |
| `Preview.TileReadsUseSourceCoordinatesAndBoundScratch` | 156.195 µs | 3.126 µs |
| `Preview.LinkedViewsPreserveMissingSensorsAndOriginalPoint` | 40.697 µs | 521.000 ns |

</details>

<details>
<summary>search.cpp · 2 kernels · 4 scenarios</summary>

[Benchmark](../../../apps/explorer/benches/search.cpp) · [Tests](../../../apps/explorer/tests/search.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `IndexMultilabelGallery/1024` | cpu | 953.842 µs | 53.992 µs | 953.793 µs | 1,073,552.8 |
| `IndexMultilabelGallery/16384` | cpu | 23.624 ms | 761.170 µs | 23.625 ms | 693,543.7 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Search.ClassCountsDoNotDuplicateMultilabelObjects` | 69.882 µs | 2.815 µs |
| `Search.InvalidateOnlyChangedViewsAcrossRevisions` | 40.967 µs | 2.585 µs |
| `Search.StableBoundedRankingAgreesWithFullSort` | 1.521 ms | 107.754 µs |
| `Search.ConstantGrayImageHasZeroPerceptualHash` | 44.504 µs | 9.708 µs |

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

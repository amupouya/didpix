# mask · modules

<!-- current:start -->
[Current suite](../README.md#current-suite) · [Measurement method](../README.md#current-method)

## Current run

**10 file pairs · 30 kernel cases · 44 scenarios**. Open a file to see its results. CUDA marks cases taken from the GPU-enabled build.

<details>
<summary>components.cpp · 2 kernels · 4 scenarios</summary>

[Benchmark](../../../modules/mask/benches/components.cpp) · [Tests](../../../modules/mask/tests/components.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `LabelVolume/8` | cpu | 2.141 ms | 168.750 µs | 2.140 ms | 15,307,764.6 |
| `LabelVolume/64` | cpu | 18.843 ms | 2.654 ms | 18.868 ms | 13,911,799.3 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Components.IndependentCellOracleAcrossSeams` | 52.407 ms | 555.729 µs |
| `Components.LaterBridgeAndFirstEncounterIds` | 75.122 µs | 10.911 µs |
| `Components.CheckerboardBudgetAndConnectivity` | 215.846 ms | 7.080 ms |
| `Components.ExtremeSparseAndStridedExpansion` | 42.951 µs | 942.000 ns |

</details>

<details>
<summary>dense.cpp · 3 kernels · 4 scenarios</summary>

[Benchmark](../../../modules/mask/benches/dense.cpp) · [Tests](../../../modules/mask/tests/dense.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ScanAlternatingRows/1024` | cpu | 1.384 ms | 86.243 µs | 1.384 ms | 757,777,709.4 |
| `ScanAlternatingRows/4096` | cpu | 21.398 ms | 1.985 ms | 21.397 ms | 784,063,833.2 |
| `ScanAlternatingRows/8192` | cpu | 99.332 ms | 19.775 ms | 99.332 ms | 675,600,264.8 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Domain.EmptyAndWideVolumes` | 31.159 µs | 2.214 µs |
| `Dense.SignedStridesBroadcastAndPadding` | 12.093 µs | 1.162 µs |
| `Dense.WindowScopeAndFailures` | 26.730 µs | 1.122 µs |
| `Dense.CheckerboardStreamsWithoutMaterializingRuns` | 218.539 ms | 7.081 ms |

</details>

<details>
<summary>edit_brush.cpp · 3 kernels · 4 scenarios</summary>

[Benchmark](../../../modules/mask/benches/edit_brush.cpp) · [Tests](../../../modules/mask/tests/edit_brush.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `DrawDisjointDisks/4096` | cpu | 821.402 µs | 79.996 µs | 821.420 µs | 4,986,598.8 |
| `DrawDisjointDisks/65536` | cpu | 14.498 ms | 1.367 ms | 14.509 ms | 4,520,319.1 |
| `DrawRevisitedDisks/32768` | cpu | 25.634 ms | 699.345 µs | 25.633 ms | 2,556,572.3 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Brush.DiskSphereAndClippedStampMatchSquaredDistance` | 1.864 ms | 278.034 µs |
| `Brush.HugeRadiusAndBinaryErase` | 23.224 µs | 1.884 µs |
| `Brush.UnorderedOverlappingSlicesMatchIndependentCellRaster` | 28.919 ms | 997.724 µs |
| `Brush.SparseVolumeAndCancellation` | 29.085 µs | 2.785 µs |

</details>

<details>
<summary>edit_patch.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../modules/mask/benches/edit_patch.cpp) · [Tests](../../../modules/mask/tests/edit_patch.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `PreviewFullCanvas/1024` | cpu | 774.458 µs | 133.840 µs | 774.380 µs | 330,553.9 |
| `PreviewFullCanvas/4096` | cpu | 14.200 ms | 283.111 µs | 14.200 ms | 288,455.5 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Patch.SeamUndoPreservesOriginalInkAndOtherEdits` | 255.121 µs | 18.644 µs |
| `Patch.LateConflictAndCancellationNeverPublishPartialState` | 74.932 µs | 631.000 ns |

</details>

<details>
<summary>measure.cpp · 3 kernels · 5 scenarios</summary>

[Benchmark](../../../modules/mask/benches/measure.cpp) · [Tests](../../../modules/mask/tests/measure.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `MeasureCheckerboard/1024` | cpu | 519.539 µs | 40.593 µs | 519.522 µs | 2,018,280,496.3 |
| `MeasureCheckerboard/4096` | cpu | 9.577 ms | 1.627 ms | 9.578 ms | 1,751,743,171.9 |
| `MeasureCheckerboard/8192` | cpu | 35.456 ms | 2.662 ms | 35.456 ms | 1,892,720,554.2 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Measure.EmptyAndWideCounts` | 12.604 µs | 1.793 µs |
| `Measure.AbsoluteWindowCoordinatesAcrossTiles` | 63.980 µs | 4.868 µs |
| `Measure.PaddedReverseAndBadData` | 15.048 µs | 932.000 ns |
| `Measure.EveryBinaryWordAtAnOffsetWithEveryTailLength` | 1.989 ms | 143.329 µs |
| `Measure.PaddedPlanesAndNonbinaryBytes` | 79.030 µs | 6.191 µs |

</details>

<details>
<summary>ops.cpp · 3 kernels · 4 scenarios</summary>

[Benchmark](../../../modules/mask/benches/ops.cpp) · [Tests](../../../modules/mask/tests/ops.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `TallyShiftedStripes/4096` | cpu | 20.220 µs | 2.866 µs | 20.218 µs | 202,575,972.5 |
| `TallyShiftedStripes/131072` | cpu | 615.543 µs | 3.647 µs | 615.489 µs | 212,937,240.4 |
| `TallyShiftedStripes/524288` | cpu | 2.499 ms | 417.633 µs | 2.501 ms | 209,787,139.0 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Ops.SparseEndpointsAndOutputCap` | 45.856 µs | 12.793 µs |
| `Ops.DenseAndSparseAgainstBooleanOracle` | 5.357 ms | 104.949 µs |
| `Ops.StridedAndInvalidOperands` | 55.224 µs | 6.753 µs |
| `Ops.TallyNestedRunsWithSharedEndpointsAndDisjointPlanes` | 27.261 µs | 6.262 µs |

</details>

<details>
<summary>overlap.cpp · 4 kernels · 5 scenarios</summary>

[Benchmark](../../../modules/mask/benches/overlap.cpp) · [Tests](../../../modules/mask/tests/overlap.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `PairwiseIntersection/64` | cpu | 744.922 µs | 26.441 µs | 744.916 µs | 5,498,562.0 |
| `PairwiseIntersection/256` | cpu | 12.555 ms | 3.372 ms | 12.554 ms | 5,219,736.1 |
| `FragmentedMasks/16` | cpu | 1.019 ms | 39.477 µs | 1.019 ms | 251,211.5 |
| `FragmentedMasks/64` | cpu | 16.518 ms | 205.737 µs | 16.519 ms | 247,966.0 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Overlap.UndefinedOnlyForTwoEmptySets` | 15.990 µs | 1.112 µs |
| `Overlap.IndependentVoxelCountsAcrossDifferentTileLayouts` | 5.779 ms | 132.821 µs |
| `Overlap.SparseTilesMissingFromEitherSide` | 101.411 µs | 7.535 µs |
| `Overlap.SelectedPairsDuplicatesAndBoundedBlocks` | 27.152 µs | 270.000 ns |
| `Overlap.SelfBlockMirrorsDirectionalCountsAndHandlesPartialAliases` | 17.694 µs | 701.000 ns |

</details>

<details>
<summary>regions.cpp · 3 kernels · 5 scenarios</summary>

[Benchmark](../../../modules/mask/benches/regions.cpp) · [Tests](../../../modules/mask/tests/regions.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ExtractAcrossTiles/1024` | cpu | 167.225 µs | 24.550 µs | 167.218 µs | 48,892,246.2 |
| `ExtractAcrossTiles/4096` | cpu | 3.183 ms | 250.233 µs | 3.183 ms | 41,159,250.2 |
| `ExtractAcrossTiles/8192` | cpu | 12.052 ms | 1.140 ms | 12.824 ms | 43,490,569.6 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Regions.CropMergesTileSeamsBeforeChargingOutput` | 67.147 µs | 3.116 µs |
| `Regions.HoleAndDisconnectedRowsRemainSeparate` | 78.669 µs | 221.000 ns |
| `Regions.RandomThreeDimensionalWindowsMatchOriginalCells` | 32.973 ms | 966.514 µs |
| `Regions.CancellationIsNotEndOfStream` | 27.041 µs | 431.000 ns |
| `Regions.UnevenTileHeadsKeepSparseRowsAndSeamsInOrder` | 28.118 ms | 805.210 µs |

</details>

<details>
<summary>runs.cpp · 3 kernels · 6 scenarios</summary>

[Benchmark](../../../modules/mask/benches/runs.cpp) · [Tests](../../../modules/mask/tests/runs.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ScanOccupancy/64` | cpu | 1.881 µs | 263.071 ns | 1.945 µs | 34,016,309.4 |
| `ScanOccupancy/4096` | cpu | 318.322 µs | 10.906 µs | 329.440 µs | 12,867,457.9 |
| `ScanOccupancy/262144` | cpu | 24.354 ms | 2.573 ms | 24.354 ms | 10,764,051.6 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Runs.RejectInvalidOrderBoundsAndNeighbors` | 46.748 µs | 921.000 ns |
| `Runs.BoundedBuilderAndLookup` | 8.186 µs | 352.000 ns |
| `Runs.OwnedSnapshotScanOrderAndDecode` | 20.940 µs | 40.000 ns |
| `Runs.WindowSkipsEmptyPlanesAndSuffixes` | 6.663 µs | 70.000 ns |
| `Runs.RandomCropsMatchDirectVoxelIndexing` | 7.970 ms | 238.801 µs |
| `Runs.ReverseDecodeCrossesChunkBoundary` | 704.189 µs | 38.794 µs |

</details>

<details>
<summary>tiles.cpp · 4 kernels · 5 scenarios</summary>

[Benchmark](../../../modules/mask/benches/tiles.cpp) · [Tests](../../../modules/mask/tests/tiles.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `PartitionSquare/1024` | cpu | 140.008 µs | 13.479 µs | 139.995 µs | 58,510,927.0 |
| `PartitionSquare/4096` | cpu | 2.945 ms | 100.581 µs | 2.948 ms | 44,509,731.8 |
| `PartitionSquare/8192` | cpu | 12.887 ms | 1.721 ms | 12.887 ms | 40,684,120.3 |
| `PartitionVolume` | cpu | 10.112 ms | 446.114 µs | 10.112 ms | 52,841,035.3 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Tiles.ClipsOwnershipAtEveryEdge` | 156.766 µs | 6.172 µs |
| `Tiles.AtomicReplacementAndRemoval` | 36.799 µs | 771.000 ns |
| `Tiles.SparseLookupNearUnsignedLimit` | 12.814 µs | 130.000 ns |
| `Tiles.RangeVisitsSkipMissingRowsAndPlanes` | 697.045 µs | 43.232 µs |
| `Tiles.RevisitedColumnsAndSlicesPreserveEveryFragment` | 145.210 ms | 701.815 µs |

</details>

## Earlier measurements
<!-- current:end -->

[All reports](../README.md) · [Method](../README.md#method) · [Tutorial](../../tutor/masks.md) · [Component](../../../modules/mask)

**10 file pairs · 31 Release cases · 44 Debug scenarios**

Sparse spans, raster windows, tile grids and brush updates. Span counts and fragmentation affect the work even at the same image dimensions.

### Dense COCO masks

The [comparison](../../../modules/mask/benches/coco) covers all 36,781
val2017 instance masks, including crowds, totaling 10,114,604,188 pixels per
pass. It measures area, tight bounds and pixel-center centroid on decoded
batches of at most 32. The two implementations alternate order. NumPy
reference checks and decompression are outside the timer. OpenCV computes
additional moments. The comparison applies to these specific calls.

```text
DidPix               ██████                       2.783 s
OpenCV               ████████████████████████    11.384 s
```

| Pass | DidPix | OpenCV |
|:---|---:|---:|
| 1 | 2.877 s | 12.036 s |
| 2 | 2.690 s | 10.733 s |

Separately, `PartitionCoco` partitions 5,000 prepared image masks into tiles.
It starts with sparse intervals in memory and includes destruction of the grids.

## Measurements

[components](#components) · [dense](#dense) · [edit_brush](#edit_brush) · [edit_patch](#edit_patch) · [measure](#measure) · [ops](#ops) · [overlap](#overlap) · [regions](#regions) · [runs](#runs) · [tiles](#tiles)

Median and MAD use the indicated clock. Wall is the median elapsed time.
Units/s counts the work units defined in each source. Open a scenario table
for full test times including fixtures and assertions.

### components

[Benchmark](../../../modules/mask/benches/components.cpp) · [Correctness tests](../../../modules/mask/tests/components.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `LabelVolume/8` | CPU | 1.338 ms | 83.24 µs | 1.343 ms | 24,499,075 |
| `LabelVolume/64` | CPU | 14.073 ms | 755.79 µs | 14.095 ms | 18,628,003 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Components.IndependentCellOracleAcrossSeams` | 36.444 ms | 2.417 ms |
| `Components.LaterBridgeAndFirstEncounterIds` | 52.80 µs | 30.0 ns |
| `Components.CheckerboardBudgetAndConnectivity` | 183.042 ms | 13.316 ms |
| `Components.ExtremeSparseAndStridedExpansion` | 38.46 µs | 1.68 µs |

</details>

### dense

[Benchmark](../../../modules/mask/benches/dense.cpp) · [Correctness tests](../../../modules/mask/tests/dense.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ScanAlternatingRows/1024` | CPU | 1.185 ms | 198.13 µs | 1.185 ms | 884,679,302 |
| `ScanAlternatingRows/4096` | CPU | 19.416 ms | 2.658 ms | 19.416 ms | 864,108,717 |
| `ScanAlternatingRows/8192` | CPU | 71.933 ms | 6.485 ms | 71.951 ms | 932,932,669 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Domain.EmptyAndWideVolumes` | 35.88 µs | 4.70 µs |
| `Dense.SignedStridesBroadcastAndPadding` | 13.78 µs | 1.45 µs |
| `Dense.WindowScopeAndFailures` | 26.60 µs | 1.44 µs |
| `Dense.CheckerboardStreamsWithoutMaterializingRuns` | 204.558 ms | 2.400 ms |

</details>

### edit_brush

[Benchmark](../../../modules/mask/benches/edit_brush.cpp) · [Correctness tests](../../../modules/mask/tests/edit_brush.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `DrawDisjointDisks/4096` | CPU | 562.04 µs | 27.92 µs | 562.02 µs | 7,287,674 |
| `DrawDisjointDisks/65536` | CPU | 10.723 ms | 1.093 ms | 10.723 ms | 6,111,666 |
| `DrawRevisitedDisks/32768` | CPU | 22.460 ms | 1.151 ms | 22.491 ms | 2,917,848 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Brush.DiskSphereAndClippedStampMatchSquaredDistance` | 1.013 ms | 55.62 µs |
| `Brush.HugeRadiusAndBinaryErase` | 11.45 µs | 300.0 ns |
| `Brush.UnorderedOverlappingSlicesMatchIndependentCellRaster` | 15.517 ms | 321.23 µs |
| `Brush.SparseVolumeAndCancellation` | 16.99 µs | 150.0 ns |

</details>

### edit_patch

[Benchmark](../../../modules/mask/benches/edit_patch.cpp) · [Correctness tests](../../../modules/mask/tests/edit_patch.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `PreviewFullCanvas/1024` | CPU | 603.36 µs | 60.24 µs | 603.33 µs | 424,288 |
| `PreviewFullCanvas/4096` | CPU | 12.518 ms | 1.670 ms | 12.518 ms | 327,197 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Patch.SeamUndoPreservesOriginalInkAndOtherEdits` | 187.50 µs | 1.41 µs |
| `Patch.LateConflictAndCancellationNeverPublishPartialState` | 56.47 µs | 119.0 ns |

</details>

### measure

[Benchmark](../../../modules/mask/benches/measure.cpp) · [Correctness tests](../../../modules/mask/tests/measure.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `MeasureCheckerboard/1024` | CPU | 436.88 µs | 30.06 µs | 436.85 µs | 2,400,120,326 |
| `MeasureCheckerboard/4096` | CPU | 6.632 ms | 555.56 µs | 6.637 ms | 2,529,907,740 |
| `MeasureCheckerboard/8192` | CPU | 27.734 ms | 3.679 ms | 27.733 ms | 2,419,762,354 |

<details>
<summary>Debug scenarios (5)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Measure.EmptyAndWideCounts` | 13.12 µs | 50.0 ns |
| `Measure.AbsoluteWindowCoordinatesAcrossTiles` | 81.04 µs | 3.26 µs |
| `Measure.PaddedReverseAndBadData` | 15.02 µs | 2.45 µs |
| `Measure.EveryBinaryWordAtAnOffsetWithEveryTailLength` | 1.861 ms | 192.06 µs |
| `Measure.PaddedPlanesAndNonbinaryBytes` | 87.94 µs | 1.25 µs |

</details>

### ops

[Benchmark](../../../modules/mask/benches/ops.cpp) · [Correctness tests](../../../modules/mask/tests/ops.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `TallyShiftedStripes/4096` | CPU | 14.42 µs | 390.9 ns | 14.42 µs | 284,051,069 |
| `TallyShiftedStripes/131072` | CPU | 517.89 µs | 51.89 µs | 517.85 µs | 253,089,973 |
| `TallyShiftedStripes/524288` | CPU | 2.129 ms | 18.18 µs | 2.128 ms | 246,315,128 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Ops.SparseEndpointsAndOutputCap` | 37.31 µs | 600.0 ns |
| `Ops.DenseAndSparseAgainstBooleanOracle` | 3.496 ms | 281.0 ns |
| `Ops.StridedAndInvalidOperands` | 36.11 µs | 491.0 ns |
| `Ops.TallyNestedRunsWithSharedEndpointsAndDisjointPlanes` | 17.11 µs | 29.0 ns |

</details>

### overlap

[Benchmark](../../../modules/mask/benches/overlap.cpp) · [Correctness tests](../../../modules/mask/tests/overlap.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `PairwiseIntersection/64` | CPU | 572.89 µs | 48.48 µs | 572.85 µs | 7,149,756 |
| `PairwiseIntersection/256` | CPU | 9.767 ms | 1.091 ms | 9.767 ms | 6,710,126 |
| `FragmentedMasks/16` | CPU | 872.51 µs | 59.08 µs | 872.38 µs | 293,406 |
| `FragmentedMasks/64` | CPU | 13.815 ms | 1.196 ms | 13.834 ms | 296,481 |

<details>
<summary>Debug scenarios (5)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Overlap.UndefinedOnlyForTwoEmptySets` | 18.36 µs | 5.69 µs |
| `Overlap.IndependentVoxelCountsAcrossDifferentTileLayouts` | 5.708 ms | 324.65 µs |
| `Overlap.SparseTilesMissingFromEitherSide` | 94.82 µs | 27.80 µs |
| `Overlap.SelectedPairsDuplicatesAndBoundedBlocks` | 24.46 µs | 1.23 µs |
| `Overlap.SelfBlockMirrorsDirectionalCountsAndHandlesPartialAliases` | 16.41 µs | 672.0 ns |

</details>

### regions

[Benchmark](../../../modules/mask/benches/regions.cpp) · [Correctness tests](../../../modules/mask/tests/regions.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ExtractAcrossTiles/1024` | CPU | 136.22 µs | 7.51 µs | 136.21 µs | 60,022,240 |
| `ExtractAcrossTiles/4096` | CPU | 2.313 ms | 156.16 µs | 2.313 ms | 56,636,099 |
| `ExtractAcrossTiles/8192` | CPU | 10.477 ms | 1.113 ms | 10.485 ms | 50,030,348 |

<details>
<summary>Debug scenarios (5)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Regions.CropMergesTileSeamsBeforeChargingOutput` | 79.50 µs | 7.55 µs |
| `Regions.HoleAndDisconnectedRowsRemainSeparate` | 89.89 µs | 652.0 ns |
| `Regions.RandomThreeDimensionalWindowsMatchOriginalCells` | 39.748 ms | 3.051 ms |
| `Regions.CancellationIsNotEndOfStream` | 30.70 µs | 1.49 µs |
| `Regions.UnevenTileHeadsKeepSparseRowsAndSeamsInOrder` | 39.354 ms | 1.054 ms |

</details>

### runs

[Benchmark](../../../modules/mask/benches/runs.cpp) · [Correctness tests](../../../modules/mask/tests/runs.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ScanOccupancy/64` | CPU | 1.56 µs | 232.0 ns | 1.56 µs | 41,139,965 |
| `ScanOccupancy/4096` | CPU | 253.70 µs | 36.75 µs | 253.64 µs | 16,144,878 |
| `ScanOccupancy/262144` | CPU | 18.700 ms | 1.272 ms | 18.721 ms | 14,018,339 |

<details>
<summary>Debug scenarios (6)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Runs.RejectInvalidOrderBoundsAndNeighbors` | 94.06 µs | 21.37 µs |
| `Runs.BoundedBuilderAndLookup` | 15.68 µs | 5.87 µs |
| `Runs.OwnedSnapshotScanOrderAndDecode` | 48.59 µs | 3.49 µs |
| `Runs.WindowSkipsEmptyPlanesAndSuffixes` | 14.30 µs | 461.0 ns |
| `Runs.RandomCropsMatchDirectVoxelIndexing` | 16.052 ms | 592.31 µs |
| `Runs.ReverseDecodeCrossesChunkBoundary` | 1.300 ms | 276.67 µs |

</details>

### tiles

[Benchmark](../../../modules/mask/benches/tiles.cpp) · [Correctness tests](../../../modules/mask/tests/tiles.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `PartitionSquare/1024` | CPU | 131.29 µs | 15.79 µs | 132.63 µs | 62,398,394 |
| `PartitionSquare/4096` | CPU | 2.583 ms | 361.61 µs | 2.583 ms | 50,736,655 |
| `PartitionSquare/8192` | CPU | 11.133 ms | 1.198 ms | 11.133 ms | 47,092,745 |
| `PartitionVolume` | CPU | 8.594 ms | 1.520 ms | 8.594 ms | 62,176,871 |
| `PartitionCoco` | CPU | 139.302 ms | 5.512 ms | 139.336 ms | 35,893 |

<details>
<summary>Debug scenarios (5)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Tiles.ClipsOwnershipAtEveryEdge` | 179.97 µs | 3.24 µs |
| `Tiles.AtomicReplacementAndRemoval` | 40.03 µs | 3.17 µs |
| `Tiles.SparseLookupNearUnsignedLimit` | 14.14 µs | 942.0 ns |
| `Tiles.RangeVisitsSkipMissingRowsAndPlanes` | 665.33 µs | 7.71 µs |
| `Tiles.RevisitedColumnsAndSlicesPreserveEveryFragment` | 136.204 ms | 13.406 ms |

</details>

[All reports](../README.md) · [Reproduce locally](../../../benches/README.md)

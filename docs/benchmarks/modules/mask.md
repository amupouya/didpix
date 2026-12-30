# mask · modules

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

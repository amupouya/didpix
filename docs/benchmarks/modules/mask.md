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
| `LabelVolume/8` | CPU | 2.306 ms | 321.84 µs | 2.306 ms | 14,208,712 |
| `LabelVolume/64` | CPU | 20.172 ms | 1.637 ms | 20.173 ms | 12,995,340 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Components.IndependentCellOracleAcrossSeams` | 51.005 ms | 259.69 µs |
| `Components.LaterBridgeAndFirstEncounterIds` | 69.02 µs | 7.36 µs |
| `Components.CheckerboardBudgetAndConnectivity` | 210.586 ms | 6.572 ms |
| `Components.ExtremeSparseAndStridedExpansion` | 39.23 µs | 1.43 µs |

</details>

### dense

[Benchmark](../../../modules/mask/benches/dense.cpp) · [Correctness tests](../../../modules/mask/tests/dense.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ScanAlternatingRows/1024` | CPU | 1.835 ms | 66.99 µs | 1.835 ms | 571,423,485 |
| `ScanAlternatingRows/4096` | CPU | 30.390 ms | 2.575 ms | 30.389 ms | 552,066,030 |
| `ScanAlternatingRows/8192` | CPU | 111.383 ms | 1.433 ms | 111.385 ms | 602,505,121 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Domain.EmptyAndWideVolumes` | 35.03 µs | 2.46 µs |
| `Dense.SignedStridesBroadcastAndPadding` | 13.92 µs | 401.0 ns |
| `Dense.WindowScopeAndFailures` | 39.77 µs | 4.09 µs |
| `Dense.CheckerboardStreamsWithoutMaterializingRuns` | 245.593 ms | 2.364 ms |

</details>

### edit_brush

[Benchmark](../../../modules/mask/benches/edit_brush.cpp) · [Correctness tests](../../../modules/mask/tests/edit_brush.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `DrawDisjointDisks/4096` | CPU | 757.98 µs | 21.19 µs | 757.93 µs | 5,403,807 |
| `DrawDisjointDisks/65536` | CPU | 14.142 ms | 949.92 µs | 14.142 ms | 4,634,203 |
| `DrawRevisitedDisks/32768` | CPU | 28.998 ms | 2.083 ms | 29.028 ms | 2,260,008 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Brush.DiskSphereAndClippedStampMatchSquaredDistance` | 1.285 ms | 29.11 µs |
| `Brush.HugeRadiusAndBinaryErase` | 10.65 µs | 20.0 ns |
| `Brush.UnorderedOverlappingSlicesMatchIndependentCellRaster` | 18.337 ms | 791.70 µs |
| `Brush.SparseVolumeAndCancellation` | 19.85 µs | 451.0 ns |

</details>

### edit_patch

[Benchmark](../../../modules/mask/benches/edit_patch.cpp) · [Correctness tests](../../../modules/mask/tests/edit_patch.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `PreviewFullCanvas/1024` | CPU | 902.18 µs | 29.39 µs | 902.08 µs | 283,758 |
| `PreviewFullCanvas/4096` | CPU | 15.722 ms | 2.012 ms | 15.722 ms | 260,524 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Patch.SeamUndoPreservesOriginalInkAndOtherEdits` | 210.03 µs | 7.25 µs |
| `Patch.LateConflictAndCancellationNeverPublishPartialState` | 68.61 µs | 8.21 µs |

</details>

### measure

[Benchmark](../../../modules/mask/benches/measure.cpp) · [Correctness tests](../../../modules/mask/tests/measure.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `MeasureCheckerboard/1024` | CPU | 612.30 µs | 71.97 µs | 612.28 µs | 1,712,509,544 |
| `MeasureCheckerboard/4096` | CPU | 9.145 ms | 901.95 µs | 9.145 ms | 1,834,603,599 |
| `MeasureCheckerboard/8192` | CPU | 36.804 ms | 957.88 µs | 36.804 ms | 1,823,403,221 |

<details>
<summary>Debug scenarios (5)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Measure.EmptyAndWideCounts` | 10.04 µs | 892.0 ns |
| `Measure.AbsoluteWindowCoordinatesAcrossTiles` | 68.29 µs | 3.13 µs |
| `Measure.PaddedReverseAndBadData` | 15.26 µs | 50.0 ns |
| `Measure.EveryBinaryWordAtAnOffsetWithEveryTailLength` | 2.437 ms | 9.33 µs |
| `Measure.PaddedPlanesAndNonbinaryBytes` | 82.02 µs | 140.0 ns |

</details>

### ops

[Benchmark](../../../modules/mask/benches/ops.cpp) · [Correctness tests](../../../modules/mask/tests/ops.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `TallyShiftedStripes/4096` | CPU | 22.24 µs | 611.1 ns | 22.27 µs | 184,138,101 |
| `TallyShiftedStripes/131072` | CPU | 743.35 µs | 35.86 µs | 744.01 µs | 176,327,179 |
| `TallyShiftedStripes/524288` | CPU | 2.990 ms | 102.05 µs | 2.990 ms | 175,356,981 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Ops.SparseEndpointsAndOutputCap` | 43.10 µs | 320.0 ns |
| `Ops.DenseAndSparseAgainstBooleanOracle` | 4.348 ms | 17.06 µs |
| `Ops.StridedAndInvalidOperands` | 43.53 µs | 431.0 ns |
| `Ops.TallyNestedRunsWithSharedEndpointsAndDisjointPlanes` | 19.69 µs | 211.0 ns |

</details>

### overlap

[Benchmark](../../../modules/mask/benches/overlap.cpp) · [Correctness tests](../../../modules/mask/tests/overlap.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `PairwiseIntersection/64` | CPU | 872.42 µs | 50.70 µs | 872.35 µs | 4,694,996 |
| `PairwiseIntersection/256` | CPU | 14.725 ms | 993.90 µs | 14.726 ms | 4,450,519 |
| `FragmentedMasks/16` | CPU | 1.224 ms | 65.62 µs | 1.224 ms | 209,095 |
| `FragmentedMasks/64` | CPU | 19.508 ms | 522.88 µs | 19.507 ms | 209,969 |

<details>
<summary>Debug scenarios (5)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Overlap.UndefinedOnlyForTwoEmptySets` | 16.08 µs | 541.0 ns |
| `Overlap.IndependentVoxelCountsAcrossDifferentTileLayouts` | 5.610 ms | 28.46 µs |
| `Overlap.SparseTilesMissingFromEitherSide` | 89.04 µs | 3.78 µs |
| `Overlap.SelectedPairsDuplicatesAndBoundedBlocks` | 28.38 µs | 220.0 ns |
| `Overlap.SelfBlockMirrorsDirectionalCountsAndHandlesPartialAliases` | 16.94 µs | 271.0 ns |

</details>

### regions

[Benchmark](../../../modules/mask/benches/regions.cpp) · [Correctness tests](../../../modules/mask/tests/regions.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ExtractAcrossTiles/1024` | CPU | 162.05 µs | 8.95 µs | 162.05 µs | 50,452,748 |
| `ExtractAcrossTiles/4096` | CPU | 3.423 ms | 367.43 µs | 3.423 ms | 38,267,539 |
| `ExtractAcrossTiles/8192` | CPU | 11.727 ms | 617.94 µs | 12.389 ms | 44,696,695 |

<details>
<summary>Debug scenarios (5)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Regions.CropMergesTileSeamsBeforeChargingOutput` | 84.37 µs | 1.40 µs |
| `Regions.HoleAndDisconnectedRowsRemainSeparate` | 113.43 µs | 4.44 µs |
| `Regions.RandomThreeDimensionalWindowsMatchOriginalCells` | 44.233 ms | 195.69 µs |
| `Regions.CancellationIsNotEndOfStream` | 30.01 µs | 251.0 ns |
| `Regions.UnevenTileHeadsKeepSparseRowsAndSeamsInOrder` | 39.470 ms | 425.47 µs |

</details>

### runs

[Benchmark](../../../modules/mask/benches/runs.cpp) · [Correctness tests](../../../modules/mask/tests/runs.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ScanOccupancy/64` | CPU | 2.08 µs | 10.6 ns | 2.08 µs | 30,721,105 |
| `ScanOccupancy/4096` | CPU | 315.94 µs | 14.64 µs | 315.90 µs | 12,964,537 |
| `ScanOccupancy/262144` | CPU | 29.499 ms | 765.36 µs | 29.498 ms | 8,886,467 |

<details>
<summary>Debug scenarios (6)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Runs.RejectInvalidOrderBoundsAndNeighbors` | 48.68 µs | 3.27 µs |
| `Runs.BoundedBuilderAndLookup` | 8.93 µs | 0.0 ns |
| `Runs.OwnedSnapshotScanOrderAndDecode` | 22.41 µs | 240.0 ns |
| `Runs.WindowSkipsEmptyPlanesAndSuffixes` | 8.35 µs | 191.0 ns |
| `Runs.RandomCropsMatchDirectVoxelIndexing` | 9.379 ms | 15.91 µs |
| `Runs.ReverseDecodeCrossesChunkBoundary` | 706.39 µs | 9.75 µs |

</details>

### tiles

[Benchmark](../../../modules/mask/benches/tiles.cpp) · [Correctness tests](../../../modules/mask/tests/tiles.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `PartitionSquare/1024` | CPU | 188.08 µs | 9.36 µs | 188.06 µs | 43,555,959 |
| `PartitionSquare/4096` | CPU | 3.849 ms | 258.68 µs | 3.848 ms | 34,057,699 |
| `PartitionSquare/8192` | CPU | 15.260 ms | 981.41 µs | 15.260 ms | 34,356,271 |
| `PartitionVolume` | CPU | 12.586 ms | 271.54 µs | 12.585 ms | 42,456,306 |
| `PartitionCoco` | CPU | 194.459 ms | 2.957 ms | 194.568 ms | 25,712 |

<details>
<summary>Debug scenarios (5)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Tiles.ClipsOwnershipAtEveryEdge` | 214.74 µs | 6.46 µs |
| `Tiles.AtomicReplacementAndRemoval` | 45.94 µs | 1.98 µs |
| `Tiles.SparseLookupNearUnsignedLimit` | 16.61 µs | 1.0 ns |
| `Tiles.RangeVisitsSkipMissingRowsAndPlanes` | 749.71 µs | 19.85 µs |
| `Tiles.RevisitedColumnsAndSlicesPreserveEveryFragment` | 173.313 ms | 742.54 µs |

</details>

[All reports](../README.md) · [Reproduce locally](../../../benches/README.md)

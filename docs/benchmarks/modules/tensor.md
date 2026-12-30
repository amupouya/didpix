# tensor · modules

[All reports](../README.md) · [Method](../README.md#method) · [Tutorial](../../tutor/storage.md) · [Component](../../../modules/tensor)

**9 file pairs · 66 Release cases · 42 Debug scenarios**

Layout, slicing, conversion, copying and device transfers. A shared scale uses one set of coefficients. Per-axis conversion uses a separate scale for each channel.

### Packing a padded 4K RGB image

The [paired driver](../../../modules/tensor/benches/pitch/main.cpp) copies 11,520
active bytes in each of 2,160 rows, skipping 64 padding bytes per row.
That is 24,883,200 bytes per frame. Both paths use the same addresses.
Each pass resets the output outside the timer and verifies every row.
Four runs of 48 pairs alternate the order of the library and row-wise
`memcpy`. The table shows medians. The paired change and its median absolute
deviation use the ratio within each pair.

| Frame | Pairs | Tensor | Row memcpy | Paired change | MAD (percentage points) | Traversal only |
|:---|---:|---:|---:|---:|---:|---:|
| 1080p | 192 | 1.018 ms | 996.26 µs | +1.42% | 9.33 | 9.97 µs |
| 2160p | 192 | 4.210 ms | 4.179 ms | +1.09% | 5.52 | 18.18 µs |

At 4K, tensor copy took 1.09% longer at the median of paired ratios.
That gap is smaller than the variation between pairs.
The traversal column measures checking the block offsets without moving
pixels. It cannot be subtracted from the copy time. Independent Google
Benchmark samples below use separate buffers and a different timing loop.

For a pitched plane with a shared contiguous suffix, the walker advances
two offsets at fixed strides. It needs no index vector. The synchronous
copy operation borrows its callback. An allocation counter observed zero
C++ heap allocations during ten copies of preallocated 4K frames in this
build. More complex layouts can still require per-axis counters.

[Reproduce the paired comparison](../../../benches/README.md#tensor-row-copies)

## Measurements

[cast](#cast) · [compare](#compare) · [copy](#copy) · [cuda](#cuda) · [device](#device) · [layout](#layout) · [quant](#quant) · [slice](#slice) · [view](#view)

Median and MAD use the indicated clock. Wall is the median elapsed time.
Units/s counts the work units defined in each source. Open a scenario table
for full test times including fixtures and assertions.

### cast

[Benchmark](../../../modules/tensor/benches/cast.cpp) · [Correctness tests](../../../modules/tensor/tests/cast.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `CastHWC/0` | CPU | 1.575 ms | 140.07 µs | 1.577 ms | 312,166,550 |
| `CastHWC/64` | CPU | 1.562 ms | 130.07 µs | 1.562 ms | 314,600,344 |
| `Encode16<DType::f16>/1024` | CPU | 1.49 µs | 32.2 ns | 1.49 µs | 689,003,412 |
| `Encode16<DType::f16>/65536` | CPU | 125.06 µs | 32.07 µs | 125.04 µs | 524,031,392 |
| `Encode16<DType::f16>/4194304` | CPU | 13.459 ms | 369.88 µs | 13.459 ms | 311,636,722 |
| `Encode16<DType::bf16>/1024` | CPU | 3.33 µs | 79.8 ns | 3.33 µs | 307,920,296 |
| `Encode16<DType::bf16>/65536` | CPU | 249.56 µs | 11.78 µs | 249.53 µs | 262,609,472 |

<details>
<summary>Debug scenarios (6)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Cast.HalfPatternsAndRounding` | 17.066 ms | 87.08 µs |
| `Cast.WideIntegersStraddleBfloatMidpoints` | 36.68 µs | 6.25 µs |
| `Cast.IntegerExtremesAvoidFloatingIntermediates` | 73.51 µs | 16.85 µs |
| `Cast.ExceptionalValuesAndBooleanStorage` | 80.98 µs | 22.20 µs |
| `Cast.StridedAndUnaligned` | 14.79 µs | 4.53 µs |
| `Cast.FloatToHalfRoundsEachNormalMidpointAndItsNeighbors` | 47.443 ms | 3.559 ms |

</details>

### compare

[Benchmark](../../../modules/tensor/benches/compare.cpp) · [Correctness tests](../../../modules/tensor/tests/compare.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `StridedTolerance/1024` | CPU | 10.75 µs | 945.3 ns | 10.75 µs | 95,221,570 |
| `StridedTolerance/65536` | CPU | 706.32 µs | 80.52 µs | 706.32 µs | 92,784,981 |
| `FiniteMoments/1024` | CPU | 7.04 µs | 667.9 ns | 7.04 µs | 145,392,291 |
| `FiniteMoments/65536` | CPU | 431.85 µs | 34.74 µs | 432.09 µs | 151,757,794 |
| `LastMismatch/1024` | CPU | 11.32 µs | 614.4 ns | 11.32 µs | 90,447,109 |
| `LastMismatch/65536` | CPU | 689.19 µs | 7.65 µs | 689.12 µs | 95,091,184 |

<details>
<summary>Debug scenarios (6)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Compare.StableFiniteSummary` | 20.25 µs | 681.0 ns |
| `Compare.RelativeToReferenceAndFirstLogicalIndex` | 37.61 µs | 811.0 ns |
| `Compare.IntegerPrecisionAtStorageLimits` | 16.91 µs | 381.0 ns |
| `Compare.ExceptionalValuesAndCancellation` | 24.64 µs | 70.0 ns |
| `Compare.BytePrefixPreservesLogicalIndexAndAllDistances` | 3.866 ms | 114.85 µs |
| `Compare.MatchingBlocksAfterFirstDifferenceRetainEveryMeanUpdate` | 6.041 ms | 11.59 µs |

</details>

### copy

[Benchmark](../../../modules/tensor/benches/copy.cpp) · [Correctness tests](../../../modules/tensor/tests/copy.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `CopyHWC/0` | CPU | 16.01 µs | 151.9 ns | 16.01 µs | 30,707,703,883 |
| `CopyHWC/64` | CPU | 23.05 µs | 2.27 µs | 23.09 µs | 21,322,787,360 |
| `PackReversed/1024` | CPU | 809.5 ns | 100.3 ns | 812.6 ns | 1,264,903,741 |
| `PackReversed/491520` | CPU | 243.73 µs | 6.27 µs | 243.70 µs | 2,016,647,952 |
| `PackPitchedRGB<false>/1080/1920` | CPU | 1.513 ms | 228.08 µs | 1.515 ms | 4,111,608,650 |
| `PackPitchedRGB<false>/2160/3840` | CPU | 4.685 ms | 106.31 µs | 4.685 ms | 5,311,402,472 |
| `PackPitchedRGB<true>/1080/1920` | CPU | 1.073 ms | 49.91 µs | 1.073 ms | 5,799,328,422 |
| `PackPitchedRGB<true>/2160/3840` | CPU | 4.713 ms | 318.62 µs | 4.713 ms | 5,279,776,241 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Copy.StridedReversalAndPadding` | 45.40 µs | 13.32 µs |
| `Copy.BroadcastIntoLargeVolumeAndPreserveBits` | 89.882 ms | 1.906 ms |
| `Copy.RejectionBeforeWritingAndEmpty` | 69.89 µs | 10.03 µs |
| `Copy.PitchedRowsRespectOriginsAndSignedStepsAcrossBlockBoundaries` | 2.718 ms | 376.82 µs |

</details>

### cuda

[Benchmark](../../../modules/tensor/benches/cuda.cpp) · [Correctness tests](../../../modules/tensor/tests/cuda.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `CudaTransfer<Route::upload>/1024/65536/real_time` | WALL | 7.26 µs | 408.2 ns | 7.26 µs | 140,998,978 |
| `CudaTransfer<Route::upload>/1048576/65536/real_time` | WALL | 1.690 ms | 165.95 µs | 1.690 ms | 620,339,549 |
| `CudaTransfer<Route::upload>/1048576/4194304/real_time` | WALL | 909.18 µs | 89.36 µs | 909.18 µs | 1,153,316,836 |
| `CudaTransfer<Route::download>/1024/65536/real_time` | WALL | 8.82 µs | 569.0 ns | 8.82 µs | 116,105,167 |
| `CudaTransfer<Route::download>/1048576/65536/real_time` | WALL | 1.951 ms | 38.82 µs | 1.951 ms | 537,491,111 |
| `CudaTransfer<Route::download>/1048576/4194304/real_time` | WALL | 943.22 µs | 44.51 µs | 943.22 µs | 1,111,698,572 |
| `CudaTransfer<Route::device_copy>/1024/65536/real_time` | WALL | 7.46 µs | 137.1 ns | 7.46 µs | 137,340,000 |
| `CudaTransfer<Route::device_copy>/1048576/65536/real_time` | WALL | 322.65 µs | 17.20 µs | 322.65 µs | 3,249,857,664 |
| `CudaTransfer<Route::device_copy>/1048576/4194304/real_time` | WALL | 85.57 µs | 1.23 µs | 85.57 µs | 12,254,481,983 |
| `CudaRowWindow/real_time` | WALL | 111.1 ns | 7.8 ns | 111.1 ns | 8,999,087 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Cuda.ViewsPinTheAllocationAndShareTheBudget` | 1.116 ms | 61.93 µs |
| `Cuda.UploadWindowDeviceCopyAndDownloadUseWholeElements` | 1.240 ms | 89.01 µs |

</details>

### device

[Benchmark](../../../modules/tensor/benches/device.cpp) · [Correctness tests](../../../modules/tensor/tests/device.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `HostTransfer/1024` | CPU | 124.3 ns | 25.2 ns | 124.2 ns | 8,240,639,824 |
| `HostTransfer/262144` | CPU | 36.47 µs | 10.91 µs | 36.47 µs | 7,187,135,570 |
| `ChunkedHostBackend/4097` | CPU | 52.28 µs | 8.54 µs | 52.27 µs | 5,014,483,300 |
| `ChunkedHostBackend/65536` | CPU | 37.12 µs | 4.03 µs | 37.12 µs | 7,062,277,081 |
| `ChunkedHostBackend/2097152` | CPU | 34.90 µs | 3.06 µs | 34.90 µs | 7,511,369,428 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Device.HostTransferAndBoundedExternalRoutes` | 16.45 µs | 100.0 ns |
| `Device.MetadataValidatedBeforeTransfer` | 43.36 µs | 259.0 ns |
| `Device.StopAndBackendFailureAreVisible` | 16.65 µs | 1.0 ns |

</details>

### layout

[Benchmark](../../../modules/tensor/benches/layout.cpp) · [Correctness tests](../../../modules/tensor/tests/layout.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `PlanPayloads<false>/65536` | CPU | 3.399 ms | 176.06 µs | 3.402 ms | 19,281,385 |
| `PlanPayloads<false>/524288` | CPU | 26.985 ms | 1.206 ms | 27.025 ms | 19,429,126 |
| `PlanPayloads<true>/65536` | CPU | 645.43 µs | 67.49 µs | 645.43 µs | 101,538,323 |
| `PlanPayloads<true>/524288` | CPU | 5.311 ms | 473.83 µs | 5.310 ms | 98,726,605 |
| `RowMajorLayout/4` | CPU | 58.2 ns | 3.7 ns | 58.2 ns | 17,184,468 |
| `RowMajorLayout/64` | CPU | 214.1 ns | 10.0 ns | 214.1 ns | 4,670,878 |
| `InferBatch` | CPU | 27.8 ns | 2.5 ns | 27.8 ns | 35,962,652 |
| `SignedOffset` | CPU | 5.7 ns | 0.4 ns | 5.7 ns | 175,690,914 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Layout.CompactAndColumnMajor` | 7.65 µs | 382.0 ns |
| `Layout.ScalarsEmptyAndOverflow` | 31.50 µs | 30.0 ns |
| `Layout.DynamicDimensions` | 25.25 µs | 300.0 ns |
| `Layout.CompactPayloadWithoutStrideStorage` | 32.62 µs | 650.0 ns |

</details>

### quant

[Benchmark](../../../modules/tensor/benches/quant.cpp) · [Correctness tests](../../../modules/tensor/tests/quant.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `LinearQuant<Direction::encode>/1/1024` | CPU | 15.31 µs | 2.67 µs | 15.30 µs | 200,713,232 |
| `LinearQuant<Direction::encode>/3/1024` | CPU | 21.16 µs | 1.53 µs | 21.16 µs | 145,152,807 |
| `LinearQuant<Direction::encode>/1/163840` | CPU | 2.641 ms | 551.14 µs | 2.641 ms | 186,121,248 |
| `LinearQuant<Direction::encode>/3/163840` | CPU | 3.836 ms | 955.44 µs | 3.836 ms | 128,121,435 |
| `LinearQuant<Direction::encode>/1/1048576` | CPU | 16.716 ms | 2.763 ms | 17.001 ms | 188,188,167 |
| `LinearQuant<Direction::encode>/3/1048576` | CPU | 25.841 ms | 7.350 ms | 25.841 ms | 121,734,554 |
| `LinearQuant<Direction::decode>/1/1024` | CPU | 7.46 µs | 1.33 µs | 7.46 µs | 411,948,247 |
| `LinearQuant<Direction::decode>/3/1024` | CPU | 10.53 µs | 1.51 µs | 10.52 µs | 291,842,804 |
| `LinearQuant<Direction::decode>/1/163840` | CPU | 1.746 ms | 12.90 µs | 1.748 ms | 281,454,463 |
| `LinearQuant<Direction::decode>/3/163840` | CPU | 1.896 ms | 60.64 µs | 1.896 ms | 259,293,933 |

<details>
<summary>Debug scenarios (6)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Quant.BoundEncoderChecksAxisStorageAndRounding` | 29.68 µs | 731.0 ns |
| `Quant.TiesBeforeOffsetAndSaturation` | 8.60 µs | 300.0 ns |
| `Quant.StridesAndAxisAreIndependent` | 10.61 µs | 131.0 ns |
| `Quant.MiddleAxisAcrossChunkBoundary` | 26.118 ms | 1.020 ms |
| `Quant.RejectInvalidMetadataBeforeWriting` | 129.96 µs | 572.0 ns |
| `Quant.SharedScaleRespectsReverseRowsAndPadding` | 11.49 µs | 581.0 ns |

</details>

### slice

[Benchmark](../../../modules/tensor/benches/slice.cpp) · [Correctness tests](../../../modules/tensor/tests/slice.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `SteppedCrop` | CPU | 96.1 ns | 10.7 ns | 96.1 ns | 10,404,110 |
| `ChannelsFirst` | CPU | 63.4 ns | 1.2 ns | 63.4 ns | 15,775,187 |
| `BroadcastChannels` | CPU | 94.1 ns | 7.0 ns | 94.2 ns | 10,626,938 |
| `ReshapePadded` | CPU | 61.6 ns | 7.5 ns | 61.6 ns | 16,229,221 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Slice.NegativeBoundsAndEmptyAxes` | 23.82 µs | 371.0 ns |
| `Slice.ChannelFirstAndSelection` | 56.78 µs | 721.0 ns |
| `Slice.BroadcastAndReshapeGroups` | 37.51 µs | 421.0 ns |

</details>

### view

[Benchmark](../../../modules/tensor/benches/view.cpp) · [Correctness tests](../../../modules/tensor/tests/view.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `BorrowWritable/4` | CPU | 64.9 ns | 4.5 ns | 64.9 ns | 15,403,623 |
| `BorrowWritable/8` | CPU | 87.1 ns | 6.2 ns | 87.1 ns | 11,482,004 |
| `BorrowWritable/16` | CPU | 127.3 ns | 0.7 ns | 127.3 ns | 7,853,937 |
| `BorrowWritable/64` | CPU | 392.3 ns | 31.4 ns | 392.3 ns | 2,548,776 |
| `AllocateZeroed/4096` | CPU | 276.1 ns | 29.4 ns | 276.0 ns | 14,837,070,824 |
| `AllocateZeroed/1048576` | CPU | 23.34 µs | 2.42 µs | 23.34 µs | 44,928,900,034 |
| `WalkHWC/0` | CPU | 300.2 ns | 37.4 ns | 300.2 ns | 1,637,236,546,475 |
| `WalkHWC/64` | CPU | 3.35 µs | 201.2 ns | 3.35 µs | 146,642,469,365 |

<details>
<summary>Debug scenarios (8)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `View.PitchedRowsFuseOnlyAcrossSharedDenseAxes` | 12.03 µs | 730.0 ns |
| `View.ReverseAndBroadcastCanShareASpanButNotCrossPadding` | 7.20 µs | 280.0 ns |
| `View.DestinationGapsSplitLongInnerRunsWithoutCrossingPlanes` | 12.78 µs | 2.81 µs |
| `View.OwnerCapacityAndAddress` | 31.43 µs | 10.52 µs |
| `View.NegativeStrideBroadcastAndBadOutput` | 57.14 µs | 7.55 µs |
| `View.AllRankBucketsAndEmptyScalar` | 97.98 µs | 1.86 µs |
| `View.BoundedTraversalAndCancellation` | 18.77 µs | 61.0 ns |
| `View.PitchedBroadcastStopsBeforeNextRow` | 15.67 µs | 1.61 µs |

</details>

[All reports](../README.md) · [Reproduce locally](../../../benches/README.md)

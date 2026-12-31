# tensor · modules

<!-- current:start -->
[Current suite](../README.md#current-suite) · [Measurement method](../README.md#current-method)

## Current run

**9 file pairs · 66 kernel cases · 42 scenarios**. Open a file to see its results. CUDA marks cases taken from the GPU-enabled build.

<details>
<summary>cast.cpp · 7 kernels · 6 scenarios</summary>

[Benchmark](../../../modules/tensor/benches/cast.cpp) · [Tests](../../../modules/tensor/tests/cast.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `CastHWC/0` | cpu | 1.873 ms | 61.356 µs | 1.917 ms | 262,487,333.4 |
| `CastHWC/64` | cpu | 1.619 ms | 355.790 µs | 1.619 ms | 303,590,144.5 |
| `Encode16<DType::f16>/1024` | cpu | 2.286 µs | 66.197 ns | 2.286 µs | 447,897,313.1 |
| `Encode16<DType::f16>/65536` | cpu | 175.440 µs | 36.676 µs | 175.423 µs | 373,551,309.4 |
| `Encode16<DType::f16>/4194304` | cpu | 16.800 ms | 1.244 ms | 16.849 ms | 249,664,444.7 |
| `Encode16<DType::bf16>/1024` | cpu | 5.093 µs | 796.253 ns | 5.092 µs | 201,058,562.9 |
| `Encode16<DType::bf16>/65536` | cpu | 307.070 µs | 23.617 µs | 318.910 µs | 213,423,317.6 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Cast.HalfPatternsAndRounding` | 11.497 ms | 1.208 ms |
| `Cast.WideIntegersStraddleBfloatMidpoints` | 33.934 µs | 2.204 µs |
| `Cast.IntegerExtremesAvoidFloatingIntermediates` | 58.461 µs | 4.640 µs |
| `Cast.ExceptionalValuesAndBooleanStorage` | 56.296 µs | 5.430 µs |
| `Cast.StridedAndUnaligned` | 12.564 µs | 560.000 ns |
| `Cast.FloatToHalfRoundsEachNormalMidpointAndItsNeighbors` | 35.938 ms | 1.002 ms |

</details>

<details>
<summary>compare.cpp · 6 kernels · 6 scenarios</summary>

[Benchmark](../../../modules/tensor/benches/compare.cpp) · [Tests](../../../modules/tensor/tests/compare.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `StridedTolerance/1024` | cpu | 12.828 µs | 515.794 ns | 12.931 µs | 79,825,014.2 |
| `StridedTolerance/65536` | cpu | 802.588 µs | 36.003 µs | 810.462 µs | 81,655,804.6 |
| `FiniteMoments/1024` | cpu | 8.254 µs | 366.322 ns | 8.253 µs | 124,063,252.7 |
| `FiniteMoments/65536` | cpu | 571.877 µs | 44.554 µs | 571.927 µs | 114,598,011.9 |
| `LastMismatch/1024` | cpu | 13.865 µs | 738.454 ns | 13.862 µs | 73,855,857.6 |
| `LastMismatch/65536` | cpu | 919.817 µs | 44.757 µs | 924.369 µs | 71,248,950.7 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Compare.StableFiniteSummary` | 24.185 µs | 1.003 µs |
| `Compare.RelativeToReferenceAndFirstLogicalIndex` | 44.594 µs | 3.557 µs |
| `Compare.IntegerPrecisionAtStorageLimits` | 21.550 µs | 4.389 µs |
| `Compare.ExceptionalValuesAndCancellation` | 28.785 µs | 2.554 µs |
| `Compare.BytePrefixPreservesLogicalIndexAndAllDistances` | 4.137 ms | 94.819 µs |
| `Compare.MatchingBlocksAfterFirstDifferenceRetainEveryMeanUpdate` | 7.120 ms | 180.681 µs |

</details>

<details>
<summary>copy.cpp · 8 kernels · 4 scenarios</summary>

[Benchmark](../../../modules/tensor/benches/copy.cpp) · [Tests](../../../modules/tensor/tests/copy.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `CopyHWC/0` | cpu | 21.044 µs | 1.021 µs | 21.262 µs | 23,357,070,159.9 |
| `CopyHWC/64` | cpu | 28.258 µs | 1.790 µs | 28.512 µs | 17,394,302,047.8 |
| `PackReversed/1024` | cpu | 928.239 ns | 28.192 ns | 940.519 ns | 1,103,163,723.0 |
| `PackReversed/491520` | cpu | 353.651 µs | 33.744 µs | 361.676 µs | 1,389,842,936.7 |
| `PackPitchedRGB<false>/1080/1920` | cpu | 1.690 ms | 106.819 µs | 1.754 ms | 3,680,854,615.3 |
| `PackPitchedRGB<false>/2160/3840` | cpu | 6.543 ms | 122.203 µs | 6.542 ms | 3,803,268,331.8 |
| `PackPitchedRGB<true>/1080/1920` | cpu | 1.555 ms | 56.408 µs | 1.555 ms | 4,000,557,240.7 |
| `PackPitchedRGB<true>/2160/3840` | cpu | 6.385 ms | 141.080 µs | 6.384 ms | 3,897,058,224.7 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Copy.StridedReversalAndPadding` | 38.242 µs | 2.103 µs |
| `Copy.BroadcastIntoLargeVolumeAndPreserveBits` | 96.683 ms | 20.233 ms |
| `Copy.RejectionBeforeWritingAndEmpty` | 56.366 µs | 1.000 ns |
| `Copy.PitchedRowsRespectOriginsAndSignedStepsAcrossBlockBoundaries` | 2.045 ms | 22.512 µs |

</details>

<details>
<summary>cuda.cpp · 10 kernels · 2 scenarios · CUDA</summary>

[Benchmark](../../../modules/tensor/benches/cuda.cpp) · [Tests](../../../modules/tensor/tests/cuda.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `CudaTransfer<Route::upload>/1024/65536/real_time` | wall | 7.266 µs | 122.554 ns | 7.266 µs | 140,927,795.8 |
| `CudaTransfer<Route::upload>/1048576/65536/real_time` | wall | 3.206 ms | 356.209 µs | 3.206 ms | 327,035,714.1 |
| `CudaTransfer<Route::upload>/1048576/4194304/real_time` | wall | 1.770 ms | 200.655 µs | 1.770 ms | 592,348,820.3 |
| `CudaTransfer<Route::download>/1024/65536/real_time` | wall | 12.064 µs | 1.996 µs | 12.064 µs | 84,879,510.9 |
| `CudaTransfer<Route::download>/1048576/65536/real_time` | wall | 4.094 ms | 246.576 µs | 4.094 ms | 256,120,848.7 |
| `CudaTransfer<Route::download>/1048576/4194304/real_time` | wall | 1.855 ms | 398.573 µs | 1.855 ms | 565,325,272.5 |
| `CudaTransfer<Route::device_copy>/1024/65536/real_time` | wall | 16.562 µs | 579.147 ns | 16.562 µs | 61,829,886.9 |
| `CudaTransfer<Route::device_copy>/1048576/65536/real_time` | wall | 546.918 µs | 95.344 µs | 546.918 µs | 1,917,243,611.3 |
| `CudaTransfer<Route::device_copy>/1048576/4194304/real_time` | wall | 188.629 µs | 8.757 µs | 188.629 µs | 5,558,946,995.1 |
| `CudaRowWindow/real_time` | wall | 201.543 ns | 97.649 ns | 201.543 ns | 4,961,710.5 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Cuda.ViewsPinTheAllocationAndShareTheBudget` | 4.294 ms | 43.151 µs |
| `Cuda.UploadWindowDeviceCopyAndDownloadUseWholeElements` | 1.417 ms | 116.700 µs |

</details>

<details>
<summary>device.cpp · 5 kernels · 3 scenarios</summary>

[Benchmark](../../../modules/tensor/benches/device.cpp) · [Tests](../../../modules/tensor/tests/device.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `HostTransfer/1024` | cpu | 145.461 ns | 2.771 ns | 146.868 ns | 7,039,664,129.0 |
| `HostTransfer/262144` | cpu | 61.400 µs | 8.844 µs | 62.444 µs | 4,269,442,513.3 |
| `ChunkedHostBackend/4097` | cpu | 190.379 µs | 46.850 µs | 190.357 µs | 1,376,961,391.8 |
| `ChunkedHostBackend/65536` | cpu | 63.419 µs | 9.875 µs | 64.894 µs | 4,133,545,760.5 |
| `ChunkedHostBackend/2097152` | cpu | 55.081 µs | 6.391 µs | 56.458 µs | 4,759,278,716.5 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Device.HostTransferAndBoundedExternalRoutes` | 30.858 µs | 5.500 µs |
| `Device.MetadataValidatedBeforeTransfer` | 77.937 µs | 15.730 µs |
| `Device.StopAndBackendFailureAreVisible` | 27.412 µs | 1.022 µs |

</details>

<details>
<summary>layout.cpp · 8 kernels · 4 scenarios</summary>

[Benchmark](../../../modules/tensor/benches/layout.cpp) · [Tests](../../../modules/tensor/tests/layout.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `PlanPayloads<false>/65536` | cpu | 4.406 ms | 516.747 µs | 4.406 ms | 14,874,005.8 |
| `PlanPayloads<false>/524288` | cpu | 35.362 ms | 2.208 ms | 35.362 ms | 14,826,499.4 |
| `PlanPayloads<true>/65536` | cpu | 938.977 µs | 13.486 µs | 938.839 µs | 69,795,069.6 |
| `PlanPayloads<true>/524288` | cpu | 6.859 ms | 972.973 µs | 7.003 ms | 76,442,853.6 |
| `RowMajorLayout/4` | cpu | 70.973 ns | 4.272 ns | 70.967 ns | 14,089,908.6 |
| `RowMajorLayout/64` | cpu | 258.669 ns | 15.858 ns | 259.803 ns | 3,865,940.5 |
| `InferBatch` | cpu | 33.788 ns | 3.328 ns | 34.063 ns | 29,595,986.7 |
| `SignedOffset` | cpu | 7.000 ns | 0.288 ns | 7.000 ns | 142,848,509.1 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Layout.CompactAndColumnMajor` | 8.025 µs | 20.000 ns |
| `Layout.ScalarsEmptyAndOverflow` | 34.054 µs | 100.000 ns |
| `Layout.DynamicDimensions` | 27.622 µs | 190.000 ns |
| `Layout.CompactPayloadWithoutStrideStorage` | 34.756 µs | 101.000 ns |

</details>

<details>
<summary>quant.cpp · 10 kernels · 6 scenarios</summary>

[Benchmark](../../../modules/tensor/benches/quant.cpp) · [Tests](../../../modules/tensor/tests/quant.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `LinearQuant<Direction::encode>/1/1024` | cpu | 22.242 µs | 771.603 ns | 22.240 µs | 138,118,107.8 |
| `LinearQuant<Direction::encode>/3/1024` | cpu | 27.742 µs | 2.524 µs | 27.738 µs | 110,734,718.7 |
| `LinearQuant<Direction::encode>/1/163840` | cpu | 3.672 ms | 110.012 µs | 3.672 ms | 133,842,936.3 |
| `LinearQuant<Direction::encode>/3/163840` | cpu | 4.493 ms | 415.561 µs | 4.496 ms | 109,408,300.7 |
| `LinearQuant<Direction::encode>/1/1048576` | cpu | 21.233 ms | 1.353 ms | 21.233 ms | 148,150,841.3 |
| `LinearQuant<Direction::encode>/3/1048576` | cpu | 28.786 ms | 2.301 ms | 28.800 ms | 109,278,236.1 |
| `LinearQuant<Direction::decode>/1/1024` | cpu | 9.444 µs | 1.723 µs | 9.442 µs | 325,300,866.6 |
| `LinearQuant<Direction::decode>/3/1024` | cpu | 11.489 µs | 340.579 ns | 11.488 µs | 267,383,070.8 |
| `LinearQuant<Direction::decode>/1/163840` | cpu | 1.732 ms | 77.509 µs | 1.732 ms | 283,715,944.6 |
| `LinearQuant<Direction::decode>/3/163840` | cpu | 1.919 ms | 86.804 µs | 1.918 ms | 256,197,402.1 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Quant.BoundEncoderChecksAxisStorageAndRounding` | 27.983 µs | 741.000 ns |
| `Quant.TiesBeforeOffsetAndSaturation` | 7.865 µs | 140.000 ns |
| `Quant.StridesAndAxisAreIndependent` | 9.759 µs | 81.000 ns |
| `Quant.MiddleAxisAcrossChunkBoundary` | 26.467 ms | 585.214 µs |
| `Quant.RejectInvalidMetadataBeforeWriting` | 132.800 µs | 1.724 µs |
| `Quant.SharedScaleRespectsReverseRowsAndPadding` | 12.344 µs | 571.000 ns |

</details>

<details>
<summary>slice.cpp · 4 kernels · 3 scenarios</summary>

[Benchmark](../../../modules/tensor/benches/slice.cpp) · [Tests](../../../modules/tensor/tests/slice.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `SteppedCrop` | cpu | 96.341 ns | 9.798 ns | 96.332 ns | 10,379,828.6 |
| `ChannelsFirst` | cpu | 69.156 ns | 7.009 ns | 69.148 ns | 14,460,138.0 |
| `BroadcastChannels` | cpu | 95.353 ns | 8.659 ns | 95.340 ns | 10,487,333.7 |
| `ReshapePadded` | cpu | 61.397 ns | 1.183 ns | 61.389 ns | 16,287,429.5 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Slice.NegativeBoundsAndEmptyAxes` | 25.278 µs | 751.000 ns |
| `Slice.ChannelFirstAndSelection` | 59.242 µs | 261.000 ns |
| `Slice.BroadcastAndReshapeGroups` | 41.409 µs | 2.706 µs |

</details>

<details>
<summary>view.cpp · 8 kernels · 8 scenarios</summary>

[Benchmark](../../../modules/tensor/benches/view.cpp) · [Tests](../../../modules/tensor/tests/view.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `BorrowWritable/4` | cpu | 68.860 ns | 1.276 ns | 69.608 ns | 14,522,114.9 |
| `BorrowWritable/8` | cpu | 85.354 ns | 4.111 ns | 85.688 ns | 11,715,846.4 |
| `BorrowWritable/16` | cpu | 130.820 ns | 17.953 ns | 130.935 ns | 7,644,095.6 |
| `BorrowWritable/64` | cpu | 401.896 ns | 10.005 ns | 401.834 ns | 2,488,204.5 |
| `AllocateZeroed/4096` | cpu | 282.253 ns | 7.922 ns | 285.318 ns | 14,511,808,677.2 |
| `AllocateZeroed/1048576` | cpu | 29.672 µs | 710.975 ns | 29.669 µs | 35,339,004,173.2 |
| `WalkHWC/0` | cpu | 298.157 ns | 13.304 ns | 304.391 ns | 1,648,527,924,474.0 |
| `WalkHWC/64` | cpu | 3.507 µs | 133.816 ns | 3.516 µs | 140,158,904,165.0 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `View.PitchedRowsFuseOnlyAcrossSharedDenseAxes` | 13.495 µs | 1.722 µs |
| `View.ReverseAndBroadcastCanShareASpanButNotCrossPadding` | 8.647 µs | 550.000 ns |
| `View.DestinationGapsSplitLongInnerRunsWithoutCrossingPlanes` | 10.810 µs | 1.302 µs |
| `View.OwnerCapacityAndAddress` | 19.737 µs | 260.000 ns |
| `View.NegativeStrideBroadcastAndBadOutput` | 43.703 µs | 2.093 µs |
| `View.AllRankBucketsAndEmptyScalar` | 91.082 µs | 2.164 µs |
| `View.BoundedTraversalAndCancellation` | 18.926 µs | 872.000 ns |
| `View.PitchedBroadcastStopsBeforeNextRow` | 18.154 µs | 191.000 ns |

</details>

## Earlier measurements
<!-- current:end -->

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

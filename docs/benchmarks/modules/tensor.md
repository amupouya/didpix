# tensor · modules

[All reports](../README.md) · [Method](../README.md#method) · [Tutorial](../../tutor/storage.md) · [Component](../../../modules/tensor)

**9 file pairs · 66 Release cases · 40 Debug scenarios**

Layout, slicing, conversion, copying and device transfers. A shared scale uses one set of coefficients. Per-axis conversion uses a separate scale for each channel.

### Packing a padded 4K RGB image

Both paths write a compact 3,840 × 2,160 frame and check the active bytes
of every row. The control calls `memcpy` per row. DidPix accepts validated
views with general strides and cancellation points. A small gap can change
with cache pressure. Use the spread in the table before choosing a path.

```text
Tensor copy          ████████████████████████     5.464 ms
Row memcpy           ██████████████████████       5.031 ms
```

## Measurements

[cast](#cast) · [compare](#compare) · [copy](#copy) · [cuda](#cuda) · [device](#device) · [layout](#layout) · [quant](#quant) · [slice](#slice) · [view](#view)

Median and MAD use the indicated clock. Wall is the median elapsed time.
Units/s counts the work units defined in each source. Open a scenario table
for full test times including fixtures and assertions.

### cast

[Benchmark](../../../modules/tensor/benches/cast.cpp) · [Correctness tests](../../../modules/tensor/tests/cast.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `CastHWC/0` | CPU | 1.527 ms | 589.63 µs | 1.529 ms | 321,813,891 |
| `CastHWC/64` | CPU | 977.12 µs | 96.12 µs | 977.13 µs | 503,030,662 |
| `Encode16<DType::f16>/1024` | CPU | 3.17 µs | 672.3 ns | 3.17 µs | 322,958,618 |
| `Encode16<DType::f16>/65536` | CPU | 188.98 µs | 32.15 µs | 188.97 µs | 346,780,148 |
| `Encode16<DType::f16>/4194304` | CPU | 14.972 ms | 2.083 ms | 14.972 ms | 280,141,011 |
| `Encode16<DType::bf16>/1024` | CPU | 5.81 µs | 685.6 ns | 5.81 µs | 176,193,477 |
| `Encode16<DType::bf16>/65536` | CPU | 384.07 µs | 62.18 µs | 384.32 µs | 170,634,283 |

<details>
<summary>Debug scenarios (6)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Cast.HalfPatternsAndRounding` | 15.171 ms | 20.93 µs |
| `Cast.WideIntegersStraddleBfloatMidpoints` | 26.57 µs | 802.0 ns |
| `Cast.IntegerExtremesAvoidFloatingIntermediates` | 71.34 µs | 220.0 ns |
| `Cast.ExceptionalValuesAndBooleanStorage` | 77.99 µs | 481.0 ns |
| `Cast.StridedAndUnaligned` | 13.81 µs | 81.0 ns |
| `Cast.FloatToHalfRoundsEachNormalMidpointAndItsNeighbors` | 53.300 ms | 5.91 µs |

</details>

### compare

[Benchmark](../../../modules/tensor/benches/compare.cpp) · [Correctness tests](../../../modules/tensor/tests/compare.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `StridedTolerance/1024` | CPU | 15.26 µs | 2.20 µs | 15.31 µs | 67,092,476 |
| `StridedTolerance/65536` | CPU | 955.17 µs | 53.47 µs | 955.06 µs | 68,612,018 |
| `FiniteMoments/1024` | CPU | 10.42 µs | 1.31 µs | 10.41 µs | 98,313,887 |
| `FiniteMoments/65536` | CPU | 638.48 µs | 22.58 µs | 638.45 µs | 102,643,513 |
| `LastMismatch/1024` | CPU | 14.96 µs | 1.69 µs | 14.96 µs | 68,440,174 |
| `LastMismatch/65536` | CPU | 915.80 µs | 54.70 µs | 915.72 µs | 71,561,711 |

<details>
<summary>Debug scenarios (6)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Compare.StableFiniteSummary` | 23.39 µs | 1.73 µs |
| `Compare.RelativeToReferenceAndFirstLogicalIndex` | 44.22 µs | 139.0 ns |
| `Compare.IntegerPrecisionAtStorageLimits` | 20.48 µs | 9.0 ns |
| `Compare.ExceptionalValuesAndCancellation` | 30.06 µs | 201.0 ns |
| `Compare.BytePrefixPreservesLogicalIndexAndAllDistances` | 5.197 ms | 171.97 µs |
| `Compare.MatchingBlocksAfterFirstDifferenceRetainEveryMeanUpdate` | 7.952 ms | 68.25 µs |

</details>

### copy

[Benchmark](../../../modules/tensor/benches/copy.cpp) · [Correctness tests](../../../modules/tensor/tests/copy.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `CopyHWC/0` | CPU | 18.80 µs | 1.38 µs | 18.80 µs | 26,141,003,982 |
| `CopyHWC/64` | CPU | 25.58 µs | 1.49 µs | 25.57 µs | 19,217,523,186 |
| `PackReversed/1024` | CPU | 1.05 µs | 83.9 ns | 1.05 µs | 976,915,231 |
| `PackReversed/491520` | CPU | 325.24 µs | 52.01 µs | 325.22 µs | 1,511,265,653 |
| `PackPitchedRGB<false>/1080/1920` | CPU | 1.512 ms | 89.63 µs | 1.512 ms | 4,114,635,299 |
| `PackPitchedRGB<false>/2160/3840` | CPU | 5.464 ms | 350.30 µs | 5.464 ms | 4,554,244,454 |
| `PackPitchedRGB<true>/1080/1920` | CPU | 1.298 ms | 130.03 µs | 1.298 ms | 4,791,441,214 |
| `PackPitchedRGB<true>/2160/3840` | CPU | 5.031 ms | 426.45 µs | 5.030 ms | 4,946,452,788 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Copy.StridedReversalAndPadding` | 26.18 µs | 2.21 µs |
| `Copy.BroadcastIntoLargeVolumeAndPreserveBits` | 84.716 ms | 2.172 ms |
| `Copy.RejectionBeforeWritingAndEmpty` | 62.26 µs | 3.51 µs |

</details>

### cuda

[Benchmark](../../../modules/tensor/benches/cuda.cpp) · [Correctness tests](../../../modules/tensor/tests/cuda.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `CudaTransfer<Route::upload>/1024/65536/real_time` | WALL | 7.73 µs | 142.0 ns | 7.73 µs | 132,545,914 |
| `CudaTransfer<Route::upload>/1048576/65536/real_time` | WALL | 1.806 ms | 47.16 µs | 1.806 ms | 580,728,735 |
| `CudaTransfer<Route::upload>/1048576/4194304/real_time` | WALL | 919.46 µs | 18.95 µs | 919.46 µs | 1,140,423,096 |
| `CudaTransfer<Route::download>/1024/65536/real_time` | WALL | 9.16 µs | 143.6 ns | 9.16 µs | 111,844,370 |
| `CudaTransfer<Route::download>/1048576/65536/real_time` | WALL | 2.159 ms | 68.67 µs | 2.159 ms | 485,641,762 |
| `CudaTransfer<Route::download>/1048576/4194304/real_time` | WALL | 1.004 ms | 1.03 µs | 1.004 ms | 1,044,268,133 |
| `CudaTransfer<Route::device_copy>/1024/65536/real_time` | WALL | 7.99 µs | 7.8 ns | 7.99 µs | 128,190,227 |
| `CudaTransfer<Route::device_copy>/1048576/65536/real_time` | WALL | 301.04 µs | 874.1 ns | 301.04 µs | 3,483,172,835 |
| `CudaTransfer<Route::device_copy>/1048576/4194304/real_time` | WALL | 83.74 µs | 20.1 ns | 83.74 µs | 12,521,536,734 |
| `CudaRowWindow/real_time` | WALL | 128.0 ns | 1.6 ns | 128.0 ns | 7,809,962 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Cuda.ViewsPinTheAllocationAndShareTheBudget` | 1.414 ms | 220.21 µs |
| `Cuda.UploadWindowDeviceCopyAndDownloadUseWholeElements` | 1.558 ms | 299.69 µs |

</details>

### device

[Benchmark](../../../modules/tensor/benches/device.cpp) · [Correctness tests](../../../modules/tensor/tests/device.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `HostTransfer/1024` | CPU | 195.6 ns | 19.4 ns | 195.6 ns | 5,234,159,649 |
| `HostTransfer/262144` | CPU | 46.68 µs | 4.20 µs | 46.67 µs | 5,615,791,171 |
| `ChunkedHostBackend/4097` | CPU | 63.46 µs | 8.62 µs | 63.46 µs | 4,130,652,558 |
| `ChunkedHostBackend/65536` | CPU | 48.27 µs | 5.59 µs | 48.26 µs | 5,431,332,489 |
| `ChunkedHostBackend/2097152` | CPU | 44.40 µs | 3.82 µs | 44.40 µs | 5,903,938,108 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Device.HostTransferAndBoundedExternalRoutes` | 18.09 µs | 411.0 ns |
| `Device.MetadataValidatedBeforeTransfer` | 51.72 µs | 310.0 ns |
| `Device.StopAndBackendFailureAreVisible` | 19.32 µs | 50.0 ns |

</details>

### layout

[Benchmark](../../../modules/tensor/benches/layout.cpp) · [Correctness tests](../../../modules/tensor/tests/layout.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `PlanPayloads<false>/65536` | CPU | 4.793 ms | 399.79 µs | 4.793 ms | 13,673,550 |
| `PlanPayloads<false>/524288` | CPU | 37.521 ms | 4.127 ms | 37.522 ms | 13,973,058 |
| `PlanPayloads<true>/65536` | CPU | 933.75 µs | 70.22 µs | 933.75 µs | 70,185,796 |
| `PlanPayloads<true>/524288` | CPU | 6.567 ms | 200.77 µs | 6.567 ms | 79,834,188 |
| `RowMajorLayout/4` | CPU | 79.9 ns | 5.5 ns | 79.9 ns | 12,514,716 |
| `RowMajorLayout/64` | CPU | 278.4 ns | 12.3 ns | 278.4 ns | 3,591,869 |
| `InferBatch` | CPU | 36.7 ns | 2.5 ns | 36.7 ns | 27,239,074 |
| `SignedOffset` | CPU | 8.8 ns | 1.1 ns | 8.8 ns | 113,655,784 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Layout.CompactAndColumnMajor` | 8.14 µs | 181.0 ns |
| `Layout.ScalarsEmptyAndOverflow` | 36.78 µs | 231.0 ns |
| `Layout.DynamicDimensions` | 30.29 µs | 301.0 ns |
| `Layout.CompactPayloadWithoutStrideStorage` | 38.00 µs | 140.0 ns |

</details>

### quant

[Benchmark](../../../modules/tensor/benches/quant.cpp) · [Correctness tests](../../../modules/tensor/tests/quant.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `LinearQuant<Direction::encode>/1/1024` | CPU | 21.67 µs | 1.01 µs | 21.66 µs | 141,786,406 |
| `LinearQuant<Direction::encode>/3/1024` | CPU | 28.41 µs | 1.41 µs | 28.43 µs | 108,121,927 |
| `LinearQuant<Direction::encode>/1/163840` | CPU | 3.597 ms | 275.56 µs | 3.597 ms | 136,643,232 |
| `LinearQuant<Direction::encode>/3/163840` | CPU | 4.786 ms | 221.05 µs | 4.786 ms | 102,696,872 |
| `LinearQuant<Direction::encode>/1/1048576` | CPU | 23.417 ms | 456.69 µs | 23.432 ms | 134,334,056 |
| `LinearQuant<Direction::encode>/3/1048576` | CPU | 29.820 ms | 537.31 µs | 29.832 ms | 105,491,743 |
| `LinearQuant<Direction::decode>/1/1024` | CPU | 10.00 µs | 305.0 ns | 9.99 µs | 307,344,827 |
| `LinearQuant<Direction::decode>/3/1024` | CPU | 13.05 µs | 618.7 ns | 13.04 µs | 235,404,141 |
| `LinearQuant<Direction::decode>/1/163840` | CPU | 1.784 ms | 114.46 µs | 1.784 ms | 275,506,892 |
| `LinearQuant<Direction::decode>/3/163840` | CPU | 2.072 ms | 322.26 µs | 2.072 ms | 237,232,763 |

<details>
<summary>Debug scenarios (6)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Quant.BoundEncoderChecksAxisStorageAndRounding` | 41.91 µs | 271.0 ns |
| `Quant.TiesBeforeOffsetAndSaturation` | 10.83 µs | 0.0 ns |
| `Quant.StridesAndAxisAreIndependent` | 13.71 µs | 501.0 ns |
| `Quant.MiddleAxisAcrossChunkBoundary` | 33.615 ms | 17.26 µs |
| `Quant.RejectInvalidMetadataBeforeWriting` | 177.05 µs | 19.83 µs |
| `Quant.SharedScaleRespectsReverseRowsAndPadding` | 15.16 µs | 1.58 µs |

</details>

### slice

[Benchmark](../../../modules/tensor/benches/slice.cpp) · [Correctness tests](../../../modules/tensor/tests/slice.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `SteppedCrop` | CPU | 125.8 ns | 11.4 ns | 125.8 ns | 7,949,682 |
| `ChannelsFirst` | CPU | 88.9 ns | 7.8 ns | 88.9 ns | 11,243,746 |
| `BroadcastChannels` | CPU | 114.4 ns | 7.9 ns | 114.5 ns | 8,741,383 |
| `ReshapePadded` | CPU | 80.0 ns | 8.6 ns | 79.9 ns | 12,507,483 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Slice.NegativeBoundsAndEmptyAxes` | 20.28 µs | 221.0 ns |
| `Slice.ChannelFirstAndSelection` | 48.82 µs | 70.0 ns |
| `Slice.BroadcastAndReshapeGroups` | 32.09 µs | 331.0 ns |

</details>

### view

[Benchmark](../../../modules/tensor/benches/view.cpp) · [Correctness tests](../../../modules/tensor/tests/view.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `BorrowWritable/4` | CPU | 91.7 ns | 3.7 ns | 91.7 ns | 10,907,269 |
| `BorrowWritable/8` | CPU | 109.4 ns | 6.3 ns | 109.4 ns | 9,142,912 |
| `BorrowWritable/16` | CPU | 154.9 ns | 9.0 ns | 155.0 ns | 6,455,707 |
| `BorrowWritable/64` | CPU | 540.9 ns | 22.6 ns | 540.9 ns | 1,848,618 |
| `AllocateZeroed/4096` | CPU | 364.0 ns | 37.4 ns | 364.0 ns | 11,252,116,077 |
| `AllocateZeroed/1048576` | CPU | 28.37 µs | 1.75 µs | 28.36 µs | 36,963,227,986 |
| `WalkHWC/0` | CPU | 295.3 ns | 8.8 ns | 295.3 ns | 1,664,424,514,603 |
| `WalkHWC/64` | CPU | 4.24 µs | 123.3 ns | 4.24 µs | 115,955,588,449 |

<details>
<summary>Debug scenarios (7)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `View.PitchedRowsFuseOnlyAcrossSharedDenseAxes` | 11.92 µs | 621.0 ns |
| `View.ReverseAndBroadcastCanShareASpanButNotCrossPadding` | 7.19 µs | 29.0 ns |
| `View.DestinationGapsSplitLongInnerRunsWithoutCrossingPlanes` | 9.66 µs | 210.0 ns |
| `View.OwnerCapacityAndAddress` | 20.98 µs | 170.0 ns |
| `View.NegativeStrideBroadcastAndBadOutput` | 39.73 µs | 120.0 ns |
| `View.AllRankBucketsAndEmptyScalar` | 95.19 µs | 471.0 ns |
| `View.BoundedTraversalAndCancellation` | 18.82 µs | 410.0 ns |

</details>

[All reports](../README.md) · [Reproduce locally](../../../benches/README.md)

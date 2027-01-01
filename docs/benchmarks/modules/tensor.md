# tensor · modules

## Shared-scale byte reconstruction

The latest CPU change processes eight contiguous int8 or uint8 samples
at a time on SSE2. The baseline is [77128b5](https://github.com/amupouya/didpix/commit/77128b5116ea4ab9560bce57b9a2a4a5fd08b5a1).
The previous loop used scalar double multiplies. Four packed multiplies now
handle eight samples. Both paths read one byte and write four bytes per
element in a single pass, with constant scratch space.

The difference between a code and its zero point lies in [−255, 255].
It fits a signed 16-bit lane and converts exactly to binary64. Each lane
multiplies by the original binary64 scale before conversion to float32.
Tails, non-unit strides and systems without SSE2 use scalar arithmetic.
Cancellation checkpoints stay at the same block boundaries.

The primary case was **decode** with 16,777,219 signed codes. On the same
host and protocol described below, the revised kernel took less time in
all eight pairs. The other rows are controls. The copy and compare libraries
were byte-identical between builds. The higher median for cancellable copy
was smaller than its median absolute deviation, with mixed paired results.
No gain or regression is attributed to the controls.

| Case | 77128b5 ms ± MAD | Revised ms ± MAD | Factor | Wins |
| --- | ---: | ---: | ---: | ---: |
| copy | 12.387 ± 3.030 | 12.265 ± 2.479 | 1.01× | 4/8 |
| cancellable | 20.553 ± 4.683 | 22.312 ± 3.782 | 0.92× | 5/8 |
| equal | 2.113 ± 0.367 | 2.117 ± 0.101 | 1.00× | 5/8 |
| first | 2.255 ± 0.170 | 1.943 ± 0.203 | 1.16× | 6/8 |
| middle | 2.123 ± 0.270 | 1.770 ± 0.154 | 1.20× | 7/8 |
| late | 2.006 ± 0.367 | 2.021 ± 0.334 | 0.99× | 6/8 |
| dense | 53.272 ± 5.683 | 44.578 ± 5.320 | 1.20× | 6/8 |
| stats | 2.889 ± 0.421 | 2.290 ± 0.228 | 1.26× | 7/8 |
| encode | 17.064 ± 1.316 | 16.102 ± 0.784 | 1.06× | 5/8 |
| decode | 30.748 ± 1.217 | 10.680 ± 0.603 | 2.88× | 8/8 |

Use the reproduction steps below with 77128b5 as BASE and the current
checkout as UPDATED. The earlier table records the preceding revision.

## Large tensor operations at 77128b5

This focused follow-up compares [ac7a4bd](https://github.com/amupouya/didpix/commit/ac7a4bdacb95e676095877055a7e658800d5908c) with the revised CPU kernels on a Ryzen 7 3750H, Linux x86-64,
GCC 15.2, Release, one logical CPU. Both executables used the same
[driver](../../../modules/tensor/benches/bulk/main.cpp). Each run started
a new process. After one warm-up pair, eight pairs alternated which build
ran first. The table includes every case. Values are median wall time ±
median absolute deviation in milliseconds. The factor is baseline median
divided by revised median. Wins count pairs with a shorter revised time.
Allocation, input generation and verification were outside the timers.

| Case | Baseline ms | Revised ms | Factor | Wins |
| --- | ---: | ---: | ---: | ---: |
| copy | 17.374 ± 0.548 | 10.521 ± 0.509 | 1.65× | 8/8 |
| cancellable | 16.785 ± 0.818 | 16.093 ± 0.279 | 1.04× | 5/8 |
| equal | 1.983 ± 0.147 | 1.892 ± 0.108 | 1.05× | 4/8 |
| first | 115.856 ± 0.079 | 1.862 ± 0.072 | 62.22× | 8/8 |
| middle | 59.257 ± 0.221 | 1.787 ± 0.035 | 33.17× | 8/8 |
| late | 2.011 ± 0.119 | 1.684 ± 0.062 | 1.19× | 7/8 |
| dense | 183.003 ± 8.605 | 43.637 ± 4.201 | 4.19× | 8/8 |
| stats | 204.532 ± 1.821 | 2.266 ± 0.330 | 90.27× | 8/8 |
| encode | 267.818 ± 4.138 | 15.324 ± 1.021 | 17.48× | 8/8 |
| decode | 55.574 ± 1.893 | 29.215 ± 0.614 | 1.90× | 8/8 |

- **Copy** covers 100,010,000 contiguous bytes. Without a possible stop
  request, one checked bulk copy lets the runtime choose its transfer
  strategy. A live stop token retains the 16,384-element checkpoint limit.
  The cancellable and equal-input controls do not show a reliable gain.
- **Diagnostics** cover 16,780,000 unsigned bytes. One difference of
  magnitude one was placed at index zero, halfway through, or seven
  elements from the end. The dense case toggles the low bit of every
  element. Identical contiguous blocks contribute zero distance.
  For `n <= UINT64_MAX / 255` the worst-case sum fits in uint64.
  One final division replaces the previous rounded update per element.
  This can change the last digits of the reported mean. Counts, tolerance
  rules and first mismatch keep their original meanings.
- **Statistics** use exact integer sums and squared sums per byte block.
  For a block of length `k <= 16384`, both terms of
  `k * sum(x²) - sum(x)²` are below 2^44. Subtraction precedes conversion
  to floating point. Combining centered moments across blocks avoids
  accumulating large floating-point raw moments.
- **Affine conversion** covers 16,777,219 float32 samples and signed int8
  codes with scale 0.01 and zero point zero. Contiguous SSE2 encoding
  divides in binary64, rounds ties to even and adds the zero point.
  Other rounding modes use the scalar rule. Shared-scale byte decoding
  omits channel lookup. Both directions check every result.

These measurements isolate individual CPU operations. They do not measure
a complete application or establish a speed advantage over another library.

### Reproduce the paired measurements

Install each Release SDK with the tensor components enabled, position
independent code and the same compiler flags. Define `BASE` and `UPDATED`
as the two installation prefixes. From the revised source checkout use
the same client for both SDKs. The following Linux example uses NumPy
2.5.5 for the shared input only. Select an available CPU on the host.

```bash
mkdir -p build/bulk
for version in BASE UPDATED; do
  sdk="${!version}"
  c++ -std=c++20 -O3 -DNDEBUG -I"$sdk/include" modules/tensor/benches/bulk/main.cpp \
    -L"$sdk/lib" -ldidpix_tensor.compare -ldidpix_tensor.quant -ldidpix_tensor.cast \
    -ldidpix_tensor.copy -ldidpix_tensor.view -ldidpix_tensor.layout -ldidpix_buf \
    -o "build/bulk/$version"
done
cd build/bulk
python -c 'import numpy as np; np.random.default_rng(42).standard_normal(16777219,dtype=np.float32).tofile("fixture.f32")'
set -e
echo 'trial,version,operation,ns' > paired.csv
for i in -1 {0..7}; do
  if (( i % 2 == 0 )); then order="BASE UPDATED"; else order="UPDATED BASE"; fi
  for version in $order; do
    taskset -c 3 "./$version" fixture.f32 > trial.csv
    sed "s/^/$i,$version,/" trial.csv >> paired.csv
  done
done
```

Trial −1 is the warm-up. For a single build with benchmarks enabled,
`cmake --build build/release --target bench.tensor.bulk` builds the same client.

<!-- current:start -->
[Current suite](../README.md#current-suite) · [Measurement method](../README.md#current-method)

## Current run

**9 file pairs · 69 kernel cases · 47 scenarios**. Open a file to see its results. CUDA marks cases taken from the GPU-enabled build.

### Image conversion

The [cast implementation](../../../modules/tensor/src/cast.cpp) now resolves
the byte pointers once per block. For contiguous integer input and floating
output, the inner loop uses constant unit steps. Its element indices are
`a + j` and `b + j`, exactly the original formulas with both strides set to
one. The same conversion rules apply to every element. The traversal still
checks bounds, overlap and cancellation. The operation uses linear time and
no additional image buffer.

**Prepared uint8 to float32, median wall time in milliseconds** · 12 trials per
participant, rotating and reversing order. The previous SDK is
[`4b91e66`](https://github.com/amupouya/didpix/commit/4b91e66b5bd49f374045c41e7ac1b39673d5f642).
All participants used the same byte pattern, logical HWC shape and reusable
float destination. All possible input values have exact float32 representations.
Full output checks and allocation were outside the timers.

| Input | Previous C++ | Current C++ | NumPy 2.5.5 copyto | Median paired current / NumPy |
| --- | ---: | ---: | ---: | ---: |
| 1920 × 1080 × 3 | 21.07 | 3.53 | 3.43 | 1.006 |
| 3840 × 2160 × 3 | 77.77 | 13.65 | 12.90 | 1.017 |
| 3840 × 2160 × 3 with 64 padding bytes per row | 78.03 | 13.62 | 13.08 | 1.057 |

Lower times are better. A ratio above one favors NumPy. The ratios use
per-trial pairs, so they can differ from the ratio of the two medians.
These results show a large improvement over the earlier SDK. They do not
show a speed advantage over NumPy. See [reproduction instructions](../../../benches/README.md#compare-image-conversion).

**Real input check** · One pass per build over 5,000 COCO validation images
prepared as 416 × 416 BGR with aspect-preserving resize and padding. For 625
batches of eight, the accumulated conversion time was 8.665 s previously and
1.679 s currently. The current median, p95 and p99 per batch were 2.48,
3.40 and 4.46 ms. Every output value was checked. Reading and preprocessing
were excluded. This is a single sequential observation, with no model run.

**Consumer checks** · Five alternating pairs with preallocated outputs.
[Pipe](../../../modules/pipe/benches/image_tensor.cpp) converted four 1080p
images in a median 15.70 ms versus 86.63 ms previously.
[Predict](../../../modules/predict/benches/contract.cpp) unpacked 1,048,576
rows of eight raw codes in 5.50 ms versus 27.68 ms. Quantized channels use a
separate route. These measurements exclude model execution.

**Regression review** · The initial run used nine tensor pairs and five
pairs for each other changed executable. Nineteen of 256 cases took over
10% longer in the median pair and were slower in at least 80% of pairs.
This screening rule was exploratory. On 12 further trials alternating with
two runs of the previous build, two still exceeded those thresholds.
`SteppedCrop` and `ChannelsFirst` took 10.7% and 14.7% longer respectively
against the first reference. A subsequent quieter run measured 7.6% and
4.9% longer. Both are nanosecond-scale layout operations. Standalone
slice executables independently built from both revisions were byte-identical.
The timing change in the combined executable remains unexplained. No
general claim of unchanged latency is warranted.

<details>
<summary>cast.cpp · 10 kernels · 9 scenarios</summary>

[Benchmark](../../../modules/tensor/benches/cast.cpp) · [Tests](../../../modules/tensor/tests/cast.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `CastHWC/0` | cpu | 81.846 µs | 2.301 µs | 81.845 µs | 6,005,424,496.1 |
| `CastHWC/64` | cpu | 78.828 µs | 8.618 µs | 78.827 µs | 6,235,340,203.4 |
| `CastFrame/1080/1920/0/real_time` | wall | 3.503 ms | 37.749 µs | 3.503 ms | 1,775,814,901.3 |
| `CastFrame/2160/3840/0/real_time` | wall | 14.469 ms | 1.148 ms | 14.469 ms | 1,719,749,977.1 |
| `CastFrame/2160/3840/64/real_time` | wall | 13.928 ms | 647.222 µs | 13.928 ms | 1,786,496,598.0 |
| `Encode16<DType::f16>/1024` | cpu | 1.237 µs | 33.814 ns | 1.237 µs | 827,810,888.9 |
| `Encode16<DType::f16>/65536` | cpu | 75.343 µs | 2.307 µs | 75.338 µs | 869,832,197.8 |
| `Encode16<DType::f16>/4194304` | cpu | 5.062 ms | 130.566 µs | 5.062 ms | 828,517,477.3 |
| `Encode16<DType::bf16>/1024` | cpu | 2.864 µs | 186.647 ns | 2.864 µs | 357,500,475.9 |
| `Encode16<DType::bf16>/65536` | cpu | 183.645 µs | 14.627 µs | 183.632 µs | 356,861,928.6 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Cast.HalfPatternsAndRounding` | 9.642 ms | 166.745 µs |
| `Cast.WideIntegersStraddleBfloatMidpoints` | 27.171 µs | 2.144 µs |
| `Cast.IntegerExtremesAvoidFloatingIntermediates` | 53.360 µs | 1.021 µs |
| `Cast.ExceptionalValuesAndBooleanStorage` | 58.230 µs | 4.328 µs |
| `Cast.StridedAndUnaligned` | 9.217 µs | 470.000 ns |
| `Cast.IntegerPlanesToSingleAndDoubleAtAllWidths` | 406.397 µs | 17.052 µs |
| `Cast.ByteImagesKeepPitchesUnalignedOriginsAndBlockTails` | 4.930 ms | 156.626 µs |
| `Cast.ByteImageChecksAliasingAndCancellationBeforeWriting` | 40.256 µs | 5.209 µs |
| `Cast.FloatToHalfRoundsEachNormalMidpointAndItsNeighbors` | 30.553 ms | 343.077 µs |

</details>

<details>
<summary>compare.cpp · 6 kernels · 6 scenarios</summary>

[Benchmark](../../../modules/tensor/benches/compare.cpp) · [Tests](../../../modules/tensor/tests/compare.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `StridedTolerance/1024` | cpu | 10.210 µs | 479.567 ns | 10.209 µs | 100,291,031.6 |
| `StridedTolerance/65536` | cpu | 635.845 µs | 17.424 µs | 635.782 µs | 103,069,079.4 |
| `FiniteMoments/1024` | cpu | 6.568 µs | 185.537 ns | 6.567 µs | 155,915,782.3 |
| `FiniteMoments/65536` | cpu | 421.379 µs | 25.143 µs | 421.691 µs | 155,527,588.7 |
| `LastMismatch/1024` | cpu | 10.523 µs | 262.418 ns | 10.522 µs | 97,309,706.8 |
| `LastMismatch/65536` | cpu | 687.309 µs | 16.250 µs | 687.228 µs | 95,351,552.4 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Compare.StableFiniteSummary` | 13.566 µs | 231.000 ns |
| `Compare.RelativeToReferenceAndFirstLogicalIndex` | 31.831 µs | 851.000 ns |
| `Compare.IntegerPrecisionAtStorageLimits` | 13.646 µs | 251.000 ns |
| `Compare.ExceptionalValuesAndCancellation` | 20.128 µs | 561.000 ns |
| `Compare.BytePrefixPreservesLogicalIndexAndAllDistances` | 2.648 ms | 44.705 µs |
| `Compare.MatchingBlocksAfterFirstDifferenceRetainEveryMeanUpdate` | 4.076 ms | 3.006 µs |

</details>

<details>
<summary>copy.cpp · 8 kernels · 4 scenarios</summary>

[Benchmark](../../../modules/tensor/benches/copy.cpp) · [Tests](../../../modules/tensor/tests/copy.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `CopyHWC/0` | cpu | 14.429 µs | 1.317 µs | 14.428 µs | 34,064,229,571.5 |
| `CopyHWC/64` | cpu | 20.720 µs | 160.393 ns | 20.718 µs | 23,721,636,647.1 |
| `PackReversed/1024` | cpu | 721.604 ns | 17.329 ns | 721.526 ns | 1,419,060,271.0 |
| `PackReversed/491520` | cpu | 239.147 µs | 2.367 µs | 239.130 µs | 2,055,308,835.2 |
| `PackPitchedRGB<false>/1080/1920` | cpu | 1.386 ms | 62.555 µs | 1.386 ms | 4,488,147,511.5 |
| `PackPitchedRGB<false>/2160/3840` | cpu | 4.556 ms | 166.608 µs | 4.556 ms | 5,462,101,174.4 |
| `PackPitchedRGB<true>/1080/1920` | cpu | 1.205 ms | 88.953 µs | 1.206 ms | 5,161,044,105.9 |
| `PackPitchedRGB<true>/2160/3840` | cpu | 4.466 ms | 105.581 µs | 4.466 ms | 5,571,433,417.3 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Copy.StridedReversalAndPadding` | 22.943 µs | 1.833 µs |
| `Copy.BroadcastIntoLargeVolumeAndPreserveBits` | 68.087 ms | 2.114 ms |
| `Copy.RejectionBeforeWritingAndEmpty` | 49.102 µs | 751.000 ns |
| `Copy.PitchedRowsRespectOriginsAndSignedStepsAcrossBlockBoundaries` | 1.856 ms | 255.944 µs |

</details>

<details>
<summary>cuda.cpp · 10 kernels · 4 scenarios · CUDA</summary>

[Benchmark](../../../modules/tensor/benches/cuda.cpp) · [Tests](../../../modules/tensor/tests/cuda.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `CudaTransfer<Route::upload>/1024/65536/real_time` | wall | 7.204 µs | 299.649 ns | 7.204 µs | 142,139,751.5 |
| `CudaTransfer<Route::upload>/1048576/65536/real_time` | wall | 1.724 ms | 44.972 µs | 1.724 ms | 608,274,368.2 |
| `CudaTransfer<Route::upload>/1048576/4194304/real_time` | wall | 849.192 µs | 18.433 µs | 849.192 µs | 1,234,792,143.3 |
| `CudaTransfer<Route::download>/1024/65536/real_time` | wall | 8.366 µs | 127.664 ns | 8.366 µs | 122,399,586.2 |
| `CudaTransfer<Route::download>/1048576/65536/real_time` | wall | 2.149 ms | 202.040 µs | 2.149 ms | 487,958,058.7 |
| `CudaTransfer<Route::download>/1048576/4194304/real_time` | wall | 943.544 µs | 26.533 µs | 943.544 µs | 1,111,316,875.9 |
| `CudaTransfer<Route::device_copy>/1024/65536/real_time` | wall | 7.306 µs | 90.452 ns | 7.306 µs | 140,159,002.9 |
| `CudaTransfer<Route::device_copy>/1048576/65536/real_time` | wall | 255.236 µs | 16.819 µs | 255.236 µs | 4,108,257,141.2 |
| `CudaTransfer<Route::device_copy>/1048576/4194304/real_time` | wall | 83.490 µs | 782.486 ns | 83.490 µs | 12,559,319,226.9 |
| `CudaRowWindow/real_time` | wall | 81.663 ns | 5.034 ns | 81.663 ns | 12,245,375.0 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Cuda.ViewsPinTheAllocationAndShareTheBudget` | 1.118 ms | 1.392 µs |
| `Cuda.UploadWindowDeviceCopyAndDownloadUseWholeElements` | 1.241 ms | 47.850 µs |
| `Cuda.ExternalRowsKeepTheirOwnerAndRespectReadOnlyAccess` | 1.173 ms | 31.400 µs |
| `Cuda.RejectUnpinnedMisalignedOrExcessExternalRanges` | 1.172 ms | 44.725 µs |

</details>

<details>
<summary>device.cpp · 5 kernels · 3 scenarios</summary>

[Benchmark](../../../modules/tensor/benches/device.cpp) · [Tests](../../../modules/tensor/tests/device.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `HostTransfer/1024` | cpu | 104.144 ns | 4.336 ns | 104.134 ns | 9,832,582,835.8 |
| `HostTransfer/262144` | cpu | 33.402 µs | 316.257 ns | 33.401 µs | 7,848,206,623.4 |
| `ChunkedHostBackend/4097` | cpu | 48.018 µs | 5.443 µs | 48.056 µs | 5,459,303,572.8 |
| `ChunkedHostBackend/65536` | cpu | 34.774 µs | 684.065 ns | 34.771 µs | 7,538,568,107.0 |
| `ChunkedHostBackend/2097152` | cpu | 33.343 µs | 393.494 ns | 33.339 µs | 7,862,135,448.7 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Device.HostTransferAndBoundedExternalRoutes` | 13.125 µs | 1.182 µs |
| `Device.MetadataValidatedBeforeTransfer` | 33.874 µs | 171.000 ns |
| `Device.StopAndBackendFailureAreVisible` | 12.874 µs | 180.000 ns |

</details>

<details>
<summary>layout.cpp · 8 kernels · 4 scenarios</summary>

[Benchmark](../../../modules/tensor/benches/layout.cpp) · [Tests](../../../modules/tensor/tests/layout.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `PlanPayloads<false>/65536` | cpu | 3.068 ms | 84.004 µs | 3.068 ms | 21,363,576.1 |
| `PlanPayloads<false>/524288` | cpu | 24.157 ms | 461.138 µs | 24.157 ms | 21,703,333.8 |
| `PlanPayloads<true>/65536` | cpu | 591.341 µs | 3.710 µs | 591.328 µs | 110,826,065.1 |
| `PlanPayloads<true>/524288` | cpu | 4.823 ms | 198.701 µs | 4.823 ms | 108,706,746.5 |
| `RowMajorLayout/4` | cpu | 47.793 ns | 0.516 ns | 47.788 ns | 20,923,456.8 |
| `RowMajorLayout/64` | cpu | 197.168 ns | 6.012 ns | 197.156 ns | 5,071,815.7 |
| `InferBatch` | cpu | 25.203 ns | 0.286 ns | 25.200 ns | 39,678,533.5 |
| `SignedOffset` | cpu | 5.721 ns | 0.455 ns | 5.721 ns | 174,781,893.1 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Layout.CompactAndColumnMajor` | 7.124 µs | 81.000 ns |
| `Layout.ScalarsEmptyAndOverflow` | 31.359 µs | 251.000 ns |
| `Layout.DynamicDimensions` | 25.528 µs | 220.000 ns |
| `Layout.CompactPayloadWithoutStrideStorage` | 31.960 µs | 40.000 ns |

</details>

<details>
<summary>quant.cpp · 10 kernels · 6 scenarios</summary>

[Benchmark](../../../modules/tensor/benches/quant.cpp) · [Tests](../../../modules/tensor/tests/quant.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `LinearQuant<Direction::encode>/1/1024` | cpu | 13.778 µs | 1.610 µs | 13.795 µs | 222,962,131.9 |
| `LinearQuant<Direction::encode>/3/1024` | cpu | 18.160 µs | 1.499 µs | 18.158 µs | 169,161,622.9 |
| `LinearQuant<Direction::encode>/1/163840` | cpu | 2.553 ms | 347.503 µs | 2.553 ms | 192,531,835.8 |
| `LinearQuant<Direction::encode>/3/163840` | cpu | 3.696 ms | 421.442 µs | 3.696 ms | 132,998,905.9 |
| `LinearQuant<Direction::encode>/1/1048576` | cpu | 14.833 ms | 715.125 µs | 14.833 ms | 212,076,945.4 |
| `LinearQuant<Direction::encode>/3/1048576` | cpu | 21.307 ms | 1.556 ms | 21.307 ms | 147,639,509.0 |
| `LinearQuant<Direction::decode>/1/1024` | cpu | 6.353 µs | 469.293 ns | 6.353 µs | 483,531,184.5 |
| `LinearQuant<Direction::decode>/3/1024` | cpu | 9.288 µs | 330.856 ns | 9.288 µs | 330,737,708.0 |
| `LinearQuant<Direction::decode>/1/163840` | cpu | 1.492 ms | 36.603 µs | 1.492 ms | 329,519,649.1 |
| `LinearQuant<Direction::decode>/3/163840` | cpu | 1.677 ms | 12.348 µs | 1.677 ms | 293,048,601.6 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Quant.BoundEncoderChecksAxisStorageAndRounding` | 24.767 µs | 170.000 ns |
| `Quant.TiesBeforeOffsetAndSaturation` | 6.813 µs | 20.000 ns |
| `Quant.StridesAndAxisAreIndependent` | 8.706 µs | 0.000 ns |
| `Quant.MiddleAxisAcrossChunkBoundary` | 19.311 ms | 86.874 µs |
| `Quant.RejectInvalidMetadataBeforeWriting` | 109.997 µs | 1.312 µs |
| `Quant.SharedScaleRespectsReverseRowsAndPadding` | 9.138 µs | 80.000 ns |

</details>

<details>
<summary>slice.cpp · 4 kernels · 3 scenarios</summary>

[Benchmark](../../../modules/tensor/benches/slice.cpp) · [Tests](../../../modules/tensor/tests/slice.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `SteppedCrop` | cpu | 98.236 ns | 1.032 ns | 98.227 ns | 10,179,554.0 |
| `ChannelsFirst` | cpu | 66.035 ns | 0.984 ns | 66.030 ns | 15,143,567.6 |
| `BroadcastChannels` | cpu | 85.988 ns | 1.785 ns | 85.981 ns | 11,629,567.1 |
| `ReshapePadded` | cpu | 56.033 ns | 2.250 ns | 56.028 ns | 17,846,480.7 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Slice.NegativeBoundsAndEmptyAxes` | 28.223 µs | 391.000 ns |
| `Slice.ChannelFirstAndSelection` | 64.973 µs | 109.000 ns |
| `Slice.BroadcastAndReshapeGroups` | 44.985 µs | 611.000 ns |

</details>

<details>
<summary>view.cpp · 8 kernels · 8 scenarios</summary>

[Benchmark](../../../modules/tensor/benches/view.cpp) · [Tests](../../../modules/tensor/tests/view.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `BorrowWritable/4` | cpu | 61.477 ns | 7.643 ns | 61.696 ns | 16,266,114.8 |
| `BorrowWritable/8` | cpu | 73.558 ns | 4.814 ns | 73.552 ns | 13,594,651.2 |
| `BorrowWritable/16` | cpu | 97.691 ns | 5.645 ns | 97.682 ns | 10,236,365.2 |
| `BorrowWritable/64` | cpu | 335.494 ns | 8.016 ns | 335.456 ns | 2,980,682.6 |
| `AllocateZeroed/4096` | cpu | 261.886 ns | 10.255 ns | 262.361 ns | 15,640,370,840.5 |
| `AllocateZeroed/1048576` | cpu | 24.493 µs | 642.024 ns | 24.490 µs | 42,811,649,213.2 |
| `WalkHWC/0` | cpu | 250.340 ns | 0.498 ns | 250.321 ns | 1,963,405,935,964.6 |
| `WalkHWC/64` | cpu | 2.808 µs | 20.133 ns | 2.808 µs | 175,036,617,566.1 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `View.PitchedRowsFuseOnlyAcrossSharedDenseAxes` | 12.313 µs | 441.000 ns |
| `View.ReverseAndBroadcastCanShareASpanButNotCrossPadding` | 6.502 µs | 180.000 ns |
| `View.DestinationGapsSplitLongInnerRunsWithoutCrossingPlanes` | 9.949 µs | 1.313 µs |
| `View.OwnerCapacityAndAddress` | 18.485 µs | 732.000 ns |
| `View.NegativeStrideBroadcastAndBadOutput` | 32.672 µs | 1.000 ns |
| `View.AllRankBucketsAndEmptyScalar` | 90.411 µs | 5.371 µs |
| `View.BoundedTraversalAndCancellation` | 17.523 µs | 111.000 ns |
| `View.PitchedBroadcastStopsBeforeNextRow` | 15.229 µs | 321.000 ns |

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

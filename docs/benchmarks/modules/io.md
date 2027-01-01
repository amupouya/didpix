# io · modules

<!-- current:start -->
[Current suite](../README.md#current-suite) · [Measurement method](../README.md#current-method)

## Current run

**5 file pairs · 10 kernel cases · 23 scenarios**. Open a file to see its results. CUDA marks cases taken from the GPU-enabled build.

<details>
<summary>atomic.cpp · 2 kernels · 7 scenarios</summary>

[Benchmark](../../../modules/io/benches/atomic.cpp) · [Tests](../../../modules/io/tests/atomic.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ReplacePayload/4096/iterations:5/real_time` | wall | 29.488 µs | 3.709 µs | 29.488 µs | 138,905,841.2 |
| `ReplacePayload/65536/iterations:5/real_time` | wall | 81.009 µs | 581.201 ns | 81.009 µs | 808,998,535.4 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `AtomicTest.ExistingTargetAndOpenReader` | 210.417 µs | 6.152 µs |
| `AtomicTest.NoPrefixOnFailureOrSwallowedError` | 218.252 µs | 25.298 µs |
| `AtomicTest.CancelBeforePublication` | 152.037 µs | 10.661 µs |
| `AtomicTest.ConcurrentCreatorsHaveExactlyOneWinner` | 378.865 µs | 6.242 µs |
| `AtomicTest.TransferAcrossWriteBoundaries` | 309.308 ms | 1.556 ms |
| `AtomicTest.InvalidTargetsAndDirectoryCollision` | 225.726 µs | 3.236 µs |
| `AtomicTest.ReplaceLinkEntryNeverItsReferent` | 223.282 µs | 3.035 µs |

</details>

<details>
<summary>file.cpp · 2 kernels · 4 scenarios</summary>

[Benchmark](../../../modules/io/benches/file.cpp) · [Tests](../../../modules/io/tests/file.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ReadAt/512` | cpu | 641.459 ns | 34.170 ns | 641.408 ns | 798,179,794.4 |
| `ReadAt/1048576` | cpu | 171.956 µs | 14.125 µs | 171.957 µs | 6,097,948,764.1 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `FileTest.ExtentAndShortSuffix` | 75.402 µs | 480.000 ns |
| `FileTest.ConcurrentOffsetsAndSharedLifetime` | 325.995 µs | 13.636 µs |
| `FileTest.LargeSparseOffset` | 79.791 µs | 210.000 ns |
| `FileTest.BadSourcesTruncationAndCancellation` | 103.515 µs | 491.000 ns |

</details>

<details>
<summary>range.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../modules/io/benches/range.cpp) · [Tests](../../../modules/io/tests/range.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `Subwindows/64` | cpu | 162.708 ns | 2.708 ns | 162.688 ns | 393,343,614.1 |
| `Subwindows/4096` | cpu | 10.095 µs | 447.651 ns | 10.093 µs | 405,760,389.5 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Range.LastByteAndEmptySuffix` | 14.577 µs | 581.000 ns |
| `Range.SignedExtremes` | 8.957 µs | 171.000 ns |
| `Range.ExhaustSmallWindows` | 9.704 ms | 78.999 µs |

</details>

<details>
<summary>reader.cpp · 2 kernels · 4 scenarios</summary>

[Benchmark](../../../modules/io/benches/reader.cpp) · [Tests](../../../modules/io/tests/reader.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ReadWindow/512` | cpu | 16.888 ns | 0.821 ns | 16.886 ns | 30,317,996,931.9 |
| `ReadWindow/1048576` | cpu | 32.185 µs | 3.216 µs | 32.186 µs | 32,579,294,294.6 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Reader.NestedWindowsAndIndependentCopies` | 9.197 µs | 30.000 ns |
| `Reader.FailedOperationsLeavePositionAndKnownShortOutputIntact` | 19.016 µs | 150.000 ns |
| `Reader.RetainedFileAndByteParity` | 20.249 µs | 71.000 ns |
| `Reader.EmptyMemory` | 5.500 µs | 10.000 ns |

</details>

<details>
<summary>stream.cpp · 2 kernels · 5 scenarios</summary>

[Benchmark](../../../modules/io/benches/stream.cpp) · [Tests](../../../modules/io/tests/stream.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `StreamChunks/4097` | cpu | 29.538 ns | 1.972 ns | 29.536 ns | 138,700,527,137.5 |
| `StreamChunks/1048576` | cpu | 1.943 µs | 95.393 ns | 1.944 µs | 539,800,339,975.5 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Stream.BorrowedChunksAndExactTail` | 33.673 µs | 581.000 ns |
| `Stream.FileScratchAndFailedSinkResume` | 74.441 µs | 240.000 ns |
| `Stream.CancellationBetweenChunks` | 12.894 µs | 281.000 ns |
| `Stream.SequentialBinaryAndPrematureEnd` | 12.163 µs | 591.000 ns |
| `Stream.BoundedMultiMegabyteBatch` | 22.120 ms | 556.820 µs |

</details>

## Earlier measurements
<!-- current:end -->

[All reports](../README.md) · [Method](../README.md#method) · [Tutorial](../../tutor/storage.md) · [Component](../../../modules/io)

**5 file pairs · 10 Release cases · 23 Debug scenarios**

File ranges, positioned reads, streaming and atomic replacement. Filesystem caches are uncontrolled. Treat these as local filesystem timings.

## Measurements

[atomic](#atomic) · [file](#file) · [range](#range) · [reader](#reader) · [stream](#stream)

Median and MAD use the indicated clock. Wall is the median elapsed time.
Units/s counts the work units defined in each source. Open a scenario table
for full test times including fixtures and assertions.

### atomic

[Benchmark](../../../modules/io/benches/atomic.cpp) · [Correctness tests](../../../modules/io/tests/atomic.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ReplacePayload/4096/iterations:5/real_time` | WALL | 26.19 µs | 573.0 ns | 26.19 µs | 156,423,045 |
| `ReplacePayload/65536/iterations:5/real_time` | WALL | 67.44 µs | 5.27 µs | 67.44 µs | 971,721,389 |

<details>
<summary>Debug scenarios (7)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `AtomicTest.ExistingTargetAndOpenReader` | 239.68 µs | 31.67 µs |
| `AtomicTest.NoPrefixOnFailureOrSwallowedError` | 205.62 µs | 20.65 µs |
| `AtomicTest.CancelBeforePublication` | 153.97 µs | 10.49 µs |
| `AtomicTest.ConcurrentCreatorsHaveExactlyOneWinner` | 425.74 µs | 138.77 µs |
| `AtomicTest.TransferAcrossWriteBoundaries` | 333.070 ms | 16.012 ms |
| `AtomicTest.InvalidTargetsAndDirectoryCollision` | 241.12 µs | 47.11 µs |
| `AtomicTest.ReplaceLinkEntryNeverItsReferent` | 231.87 µs | 21.01 µs |

</details>

### file

[Benchmark](../../../modules/io/benches/file.cpp) · [Correctness tests](../../../modules/io/tests/file.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ReadAt/512` | CPU | 663.6 ns | 36.9 ns | 664.7 ns | 771,587,929 |
| `ReadAt/1048576` | CPU | 170.14 µs | 5.51 µs | 170.14 µs | 6,162,974,379 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `FileTest.ExtentAndShortSuffix` | 105.22 µs | 6.93 µs |
| `FileTest.ConcurrentOffsetsAndSharedLifetime` | 499.77 µs | 76.27 µs |
| `FileTest.LargeSparseOffset` | 120.16 µs | 25.12 µs |
| `FileTest.BadSourcesTruncationAndCancellation` | 135.15 µs | 711.0 ns |

</details>

### range

[Benchmark](../../../modules/io/benches/range.cpp) · [Correctness tests](../../../modules/io/tests/range.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `Subwindows/64` | CPU | 181.5 ns | 18.2 ns | 181.4 ns | 352,703,649 |
| `Subwindows/4096` | CPU | 11.06 µs | 1.53 µs | 11.06 µs | 370,221,207 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Range.LastByteAndEmptySuffix` | 19.58 µs | 1.51 µs |
| `Range.SignedExtremes` | 12.96 µs | 1.20 µs |
| `Range.ExhaustSmallWindows` | 12.704 ms | 382.21 µs |

</details>

### reader

[Benchmark](../../../modules/io/benches/reader.cpp) · [Correctness tests](../../../modules/io/tests/reader.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ReadWindow/512` | CPU | 19.5 ns | 2.1 ns | 19.5 ns | 26,205,512,295 |
| `ReadWindow/1048576` | CPU | 30.87 µs | 1.02 µs | 30.87 µs | 33,968,069,651 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Reader.NestedWindowsAndIndependentCopies` | 12.20 µs | 221.0 ns |
| `Reader.FailedOperationsLeavePositionAndKnownShortOutputIntact` | 24.89 µs | 390.0 ns |
| `Reader.RetainedFileAndByteParity` | 26.96 µs | 521.0 ns |
| `Reader.EmptyMemory` | 7.57 µs | 71.0 ns |

</details>

### stream

[Benchmark](../../../modules/io/benches/stream.cpp) · [Correctness tests](../../../modules/io/tests/stream.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `StreamChunks/4097` | CPU | 28.2 ns | 0.4 ns | 28.2 ns | 145,356,543,315 |
| `StreamChunks/1048576` | CPU | 1.87 µs | 55.1 ns | 1.87 µs | 559,912,609,843 |

<details>
<summary>Debug scenarios (5)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Stream.BorrowedChunksAndExactTail` | 36.95 µs | 101.0 ns |
| `Stream.FileScratchAndFailedSinkResume` | 81.50 µs | 6.15 µs |
| `Stream.CancellationBetweenChunks` | 15.95 µs | 812.0 ns |
| `Stream.SequentialBinaryAndPrematureEnd` | 15.71 µs | 50.0 ns |
| `Stream.BoundedMultiMegabyteBatch` | 28.064 ms | 1.456 ms |

</details>

[All reports](../README.md) · [Reproduce locally](../../../benches/README.md)

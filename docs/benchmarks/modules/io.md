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
| `ReplacePayload/4096/iterations:5/real_time` | wall | 40.587 µs | 2.593 µs | 40.587 µs | 100,920,007.7 |
| `ReplacePayload/65536/iterations:5/real_time` | wall | 101.900 µs | 6.496 µs | 101.900 µs | 643,137,810.7 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `AtomicTest.ExistingTargetAndOpenReader` | 225.596 µs | 1.033 µs |
| `AtomicTest.NoPrefixOnFailureOrSwallowedError` | 203.154 µs | 4.288 µs |
| `AtomicTest.CancelBeforePublication` | 177.585 µs | 18.685 µs |
| `AtomicTest.ConcurrentCreatorsHaveExactlyOneWinner` | 350.491 µs | 28.433 µs |
| `AtomicTest.TransferAcrossWriteBoundaries` | 314.859 ms | 4.814 ms |
| `AtomicTest.InvalidTargetsAndDirectoryCollision` | 267.886 µs | 14.908 µs |
| `AtomicTest.ReplaceLinkEntryNeverItsReferent` | 236.827 µs | 7.134 µs |

</details>

<details>
<summary>file.cpp · 2 kernels · 4 scenarios</summary>

[Benchmark](../../../modules/io/benches/file.cpp) · [Tests](../../../modules/io/tests/file.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ReadAt/512` | cpu | 913.842 ns | 17.963 ns | 914.567 ns | 560,271,791.4 |
| `ReadAt/1048576` | cpu | 279.268 µs | 31.978 µs | 279.258 µs | 3,754,729,083.9 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `FileTest.ExtentAndShortSuffix` | 126.579 µs | 6.222 µs |
| `FileTest.ConcurrentOffsetsAndSharedLifetime` | 541.652 µs | 25.649 µs |
| `FileTest.LargeSparseOffset` | 146.116 µs | 6.652 µs |
| `FileTest.BadSourcesTruncationAndCancellation` | 187.353 µs | 1.944 µs |

</details>

<details>
<summary>range.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../modules/io/benches/range.cpp) · [Tests](../../../modules/io/tests/range.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `Subwindows/64` | cpu | 216.244 ns | 15.418 ns | 216.215 ns | 295,961,911.1 |
| `Subwindows/4096` | cpu | 12.707 µs | 527.713 ns | 12.741 µs | 322,350,438.4 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Range.LastByteAndEmptySuffix` | 17.183 µs | 71.000 ns |
| `Range.SignedExtremes` | 11.031 µs | 60.000 ns |
| `Range.ExhaustSmallWindows` | 12.126 ms | 87.214 µs |

</details>

<details>
<summary>reader.cpp · 2 kernels · 4 scenarios</summary>

[Benchmark](../../../modules/io/benches/reader.cpp) · [Tests](../../../modules/io/tests/reader.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ReadWindow/512` | cpu | 32.542 ns | 1.886 ns | 32.573 ns | 15,733,508,078.9 |
| `ReadWindow/1048576` | cpu | 89.068 µs | 7.974 µs | 89.078 µs | 11,772,710,535.4 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Reader.NestedWindowsAndIndependentCopies` | 14.978 µs | 1.553 µs |
| `Reader.FailedOperationsLeavePositionAndKnownShortOutputIntact` | 30.798 µs | 1.372 µs |
| `Reader.RetainedFileAndByteParity` | 30.788 µs | 5.891 µs |
| `Reader.EmptyMemory` | 7.725 µs | 922.000 ns |

</details>

<details>
<summary>stream.cpp · 2 kernels · 5 scenarios</summary>

[Benchmark](../../../modules/io/benches/stream.cpp) · [Tests](../../../modules/io/tests/stream.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `StreamChunks/4097` | cpu | 38.427 ns | 0.490 ns | 39.691 ns | 106,618,806,153.2 |
| `StreamChunks/1048576` | cpu | 2.643 µs | 178.667 ns | 2.726 µs | 396,790,742,901.8 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Stream.BorrowedChunksAndExactTail` | 53.211 µs | 5.100 µs |
| `Stream.FileScratchAndFailedSinkResume` | 102.513 µs | 3.837 µs |
| `Stream.CancellationBetweenChunks` | 20.789 µs | 2.505 µs |
| `Stream.SequentialBinaryAndPrematureEnd` | 21.320 µs | 812.000 ns |
| `Stream.BoundedMultiMegabyteBatch` | 37.179 ms | 1.581 ms |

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

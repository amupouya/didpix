# io · modules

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

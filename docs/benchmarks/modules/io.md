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
| `ReplacePayload/4096/iterations:5/real_time` | WALL | 37.93 µs | 2.28 µs | 37.93 µs | 108,001,499 |
| `ReplacePayload/65536/iterations:5/real_time` | WALL | 101.41 µs | 11.41 µs | 101.41 µs | 646,251,738 |

<details>
<summary>Debug scenarios (7)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `AtomicTest.ExistingTargetAndOpenReader` | 240.76 µs | 2.31 µs |
| `AtomicTest.NoPrefixOnFailureOrSwallowedError` | 215.22 µs | 541.0 ns |
| `AtomicTest.CancelBeforePublication` | 175.47 µs | 2.60 µs |
| `AtomicTest.ConcurrentCreatorsHaveExactlyOneWinner` | 354.92 µs | 4.48 µs |
| `AtomicTest.TransferAcrossWriteBoundaries` | 356.780 ms | 4.536 ms |
| `AtomicTest.InvalidTargetsAndDirectoryCollision` | 247.88 µs | 9.50 µs |
| `AtomicTest.ReplaceLinkEntryNeverItsReferent` | 261.86 µs | 7.38 µs |

</details>

### file

[Benchmark](../../../modules/io/benches/file.cpp) · [Correctness tests](../../../modules/io/tests/file.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ReadAt/512` | CPU | 821.1 ns | 27.4 ns | 823.7 ns | 623,547,034 |
| `ReadAt/1048576` | CPU | 213.06 µs | 22.50 µs | 213.07 µs | 4,921,422,641 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `FileTest.ExtentAndShortSuffix` | 95.42 µs | 101.0 ns |
| `FileTest.ConcurrentOffsetsAndSharedLifetime` | 490.45 µs | 10.37 µs |
| `FileTest.LargeSparseOffset` | 110.43 µs | 40.0 ns |
| `FileTest.BadSourcesTruncationAndCancellation` | 142.59 µs | 1.73 µs |

</details>

### range

[Benchmark](../../../modules/io/benches/range.cpp) · [Correctness tests](../../../modules/io/tests/range.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `Subwindows/64` | CPU | 212.1 ns | 24.0 ns | 212.1 ns | 301,730,778 |
| `Subwindows/4096` | CPU | 12.57 µs | 746.0 ns | 12.58 µs | 325,829,702 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Range.LastByteAndEmptySuffix` | 20.23 µs | 291.0 ns |
| `Range.SignedExtremes` | 14.02 µs | 150.0 ns |
| `Range.ExhaustSmallWindows` | 15.299 ms | 63.12 µs |

</details>

### reader

[Benchmark](../../../modules/io/benches/reader.cpp) · [Correctness tests](../../../modules/io/tests/reader.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ReadWindow/512` | CPU | 30.7 ns | 1.8 ns | 30.6 ns | 16,704,495,574 |
| `ReadWindow/1048576` | CPU | 40.44 µs | 2.96 µs | 40.43 µs | 25,931,913,393 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Reader.NestedWindowsAndIndependentCopies` | 13.70 µs | 90.0 ns |
| `Reader.FailedOperationsLeavePositionAndKnownShortOutputIntact` | 27.53 µs | 10.0 ns |
| `Reader.RetainedFileAndByteParity` | 26.86 µs | 120.0 ns |
| `Reader.EmptyMemory` | 7.96 µs | 0.0 ns |

</details>

### stream

[Benchmark](../../../modules/io/benches/stream.cpp) · [Correctness tests](../../../modules/io/tests/stream.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `StreamChunks/4097` | CPU | 43.4 ns | 1.4 ns | 43.4 ns | 94,463,211,557 |
| `StreamChunks/1048576` | CPU | 2.98 µs | 109.1 ns | 2.98 µs | 351,862,492,893 |

<details>
<summary>Debug scenarios (5)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Stream.BorrowedChunksAndExactTail` | 38.78 µs | 913.0 ns |
| `Stream.FileScratchAndFailedSinkResume` | 93.31 µs | 992.0 ns |
| `Stream.CancellationBetweenChunks` | 16.33 µs | 281.0 ns |
| `Stream.SequentialBinaryAndPrematureEnd` | 15.85 µs | 391.0 ns |
| `Stream.BoundedMultiMegabyteBatch` | 26.498 ms | 214.59 µs |

</details>

[All reports](../README.md) · [Reproduce locally](../../../benches/README.md)

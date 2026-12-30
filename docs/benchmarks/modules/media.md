# media · modules

[All reports](../README.md) · [Method](../README.md#method) · [Tutorial](../../tutor/media.md) · [Component](../../../modules/media)

**13 file pairs · 28 Release cases · 44 Debug scenarios**

Encoded images, arrays, video and spatial formats. Codec and stream setup vary by workload. Live fixtures do not measure a remote camera network.

## Measurements

[array](#array) · [cloud](#cloud) · [depth](#depth) · [image](#image) · [live](#live) · [mesh](#mesh) · [meta](#meta) · [probe](#probe) · [seq](#seq) · [tiff](#tiff) · [time](#time) · [video](#video) · [volume](#volume)

Median and MAD use the indicated clock. Wall is the median elapsed time.
Units/s counts the work units defined in each source. Open a scenario table
for full test times including fixtures and assertions.

### array

[Benchmark](../../../modules/media/benches/array.cpp) · [Correctness tests](../../../modules/media/tests/array.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ReadNpyBatch/65536/32` | CPU | 31.508 ms | 987.33 µs | 31.508 ms | 2,129,916,438 |
| `ReadNpyBatch/64/1024` | CPU | 4.194 ms | 628.17 µs | 4.194 ms | 16,002,489,477 |

<details>
<summary>Debug scenarios (7)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Array.ExplicitBigEndianAndFortranOrder` | 64.30 µs | 2.79 µs |
| `Array.LiteralScalarAndForbiddenObjects` | 21.84 µs | 852.0 ns |
| `Array.SelectOneMemberAndCheckBudget` | 407.37 µs | 34.96 µs |
| `Array.MetadataKeepsExactIds` | 260.51 µs | 72.26 µs |
| `Array.OffsetReaderAndIndependentHeaderAndPayloadLimits` | 75.54 µs | 5.45 µs |
| `Array.CompressedPayloadCrossesChunksAndPreservesShapeAndBudget` | 19.835 ms | 472.47 µs |
| `Array.CompressedBooleanValidationAndDeferredChecksum` | 457.03 µs | 95.25 µs |

</details>

### cloud

[Benchmark](../../../modules/media/benches/cloud.cpp) · [Correctness tests](../../../modules/media/tests/cloud.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `StreamLidarPly/65536` | CPU | 32.154 ms | 1.550 ms | 32.154 ms | 2,038,193 |
| `StreamLidarPly/262144` | CPU | 140.855 ms | 17.505 ms | 140.948 ms | 1,861,094 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Cloud.TypedBatchesAndStableSourceRows` | 167.87 µs | 24.11 µs |
| `Cloud.PointProfilesPreserveMeasuredCoordinates` | 736.32 µs | 19.97 µs |
| `Cloud.UnknownVectorFieldsAndTruncation` | 239.04 µs | 37.66 µs |
| `Cloud.EarlyExitReleasesCompressedStream` | 477.05 µs | 18.73 µs |

</details>

### depth

[Benchmark](../../../modules/media/benches/depth.cpp) · [Correctness tests](../../../modules/media/tests/depth.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `LoadDepthPlane/512` | CPU | 29.31 µs | 3.02 µs | 29.31 µs | 8,943,233,462 |
| `LoadDepthPlane/2048` | CPU | 1.577 ms | 62.40 µs | 1.577 ms | 2,659,010,994 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Depth.StoredUnitsAndPageSelection` | 130.52 µs | 11.16 µs |
| `Depth.StereoConfidenceAndSeparateColorSensor` | 898.54 µs | 162.01 µs |
| `Depth.NoInventedUnitsOrInvalidMasks` | 477.60 µs | 55.08 µs |

</details>

### image

[Benchmark](../../../modules/media/benches/image.cpp) · [Correctness tests](../../../modules/media/tests/image.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `DecodePng/32/0` | CPU | 6.12 µs | 216.3 ns | 6.12 µs | 167,234,383 |
| `DecodePng/512/0` | CPU | 811.24 µs | 39.78 µs | 811.25 µs | 323,138,431 |
| `DecodePng/32/1` | CPU | 7.32 µs | 563.7 ns | 7.32 µs | 139,822,085 |
| `DecodePng/512/1` | CPU | 852.14 µs | 48.49 µs | 852.15 µs | 307,631,628 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Image.KnownPngAndHeader` | 59.59 µs | 11.21 µs |
| `Image.NativeGray16AndLimits` | 189.25 µs | 3.13 µs |
| `Image.ColorProfilesAndPaddedRows` | 337.60 µs | 26.26 µs |
| `Image.LosslessWebpKeepsTransparentEvidence` | 195.56 µs | 5.34 µs |

</details>

### live

[Benchmark](../../../modules/media/benches/live.cpp) · [Correctness tests](../../../modules/media/tests/live.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `DrainVirtualCameras/8` | CPU | 2.381 ms | 749.17 µs | 5.034 ms | 33,603 |
| `DrainVirtualCameras/64` | CPU | 18.811 ms | 4.305 ms | 40.638 ms | 34,023 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Live.BoundedVirtualCameraAndDrain` | 795.17 µs | 7.87 µs |
| `Live.DropAccountingAndCancellation` | 1.582 ms | 344.16 µs |
| `Live.RefuseOtherProtocolsBeforeOpen` | 23.01 µs | 542.0 ns |

</details>

### mesh

[Benchmark](../../../modules/media/benches/mesh.cpp) · [Correctness tests](../../../modules/media/tests/mesh.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `LoadObjFaces/4096` | CPU | 2.350 ms | 243.63 µs | 2.350 ms | 1,742,993 |
| `LoadObjFaces/65536` | CPU | 28.554 ms | 1.523 ms | 28.554 ms | 2,295,157 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Mesh.ObjIndicesAndShading` | 1.100 ms | 180.65 µs |
| `Mesh.AssetBundles` | 4.055 ms | 145.92 µs |
| `Mesh.RejectPolygonBadIndexAndOversize` | 3.417 ms | 227.01 µs |
| `Mesh.EmbeddedTextureSurvivesGlbWithoutExternalReads` | 1.399 ms | 71.92 µs |

</details>

### meta

[Benchmark](../../../modules/media/benches/meta.cpp) · [Correctness tests](../../../modules/media/tests/meta.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ParseExifOrientation/4096` | CPU | 289.70 µs | 16.98 µs | 289.67 µs | 14,138,832 |
| `ParseExifOrientation/65536` | CPU | 4.902 ms | 474.18 µs | 4.905 ms | 13,368,463 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Meta.BothByteOrdersAndMalformedOffsets` | 11.28 µs | 120.0 ns |
| `Meta.IndexSkipsPixelsAndRetainsRawColorBytes` | 16.94 µs | 211.0 ns |
| `Meta.SharedImageRetainsOffsetsAndRejectsLateCancellation` | 10.80 µs | 151.0 ns |

</details>

### probe

[Benchmark](../../../modules/media/benches/probe.cpp) · [Correctness tests](../../../modules/media/tests/probe.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ProbeOffsetPng/4096` | CPU | 32.81 µs | 912.0 ns | 32.81 µs | 124,840,227 |
| `ProbeOffsetPng/65536` | CPU | 529.65 µs | 36.40 µs | 529.60 µs | 123,735,664 |

<details>
<summary>Debug scenarios (5)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Probe.BoundedSignatureAtCurrentPosition` | 15.28 µs | 411.0 ns |
| `Probe.ContainersAndHintsStayDistinct` | 13.36 µs | 661.0 ns |
| `Probe.OperationsAreProfileSpecific` | 2.75 µs | 20.0 ns |
| `Probe.SharedImageRespectsWindowsBudgetsAndStorageLifetime` | 15.11 µs | 201.0 ns |
| `Probe.FilePrefixAndTailCoverTheExactUnreadWindow` | 234.13 µs | 2.48 µs |

</details>

### seq

[Benchmark](../../../modules/media/benches/seq.cpp) · [Correctness tests](../../../modules/media/tests/seq.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `DecodeSparseSequence/256` | CPU | 9.473 ms | 511.06 µs | 9.473 ms | 27,024 |
| `DecodeSparseSequence/2048` | CPU | 73.469 ms | 1.567 ms | 73.481 ms | 27,876 |

<details>
<summary>Debug scenarios (1)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Sequence.LazyReverseRequestsPreserveGapsAndRepeats` | 83.96 µs | 9.18 µs |

</details>

### tiff

[Benchmark](../../../modules/media/benches/tiff.cpp) · [Correctness tests](../../../modules/media/tests/tiff.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ReadTiledPage/512` | CPU | 55.46 µs | 10.24 µs | 55.46 µs | 4,726,565,810 |
| `ReadTiledPage/2048` | CPU | 2.734 ms | 164.87 µs | 2.734 ms | 1,533,928,765 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Tiff.WindowAcrossFourTilesAndTwoPages` | 237.44 µs | 38.30 µs |
| `Tiff.StripAndWriteCeiling` | 374.51 µs | 8.44 µs |

</details>

### time

[Benchmark](../../../modules/media/benches/time.cpp) · [Correctness tests](../../../modules/media/tests/time.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `SeekFrameTimestamps/4096` | CPU | 152.32 µs | 9.00 µs | 152.28 µs | 26,890,248 |
| `SeekFrameTimestamps/65536` | CPU | 3.179 ms | 249.18 µs | 3.179 ms | 20,618,494 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Time.VariableRateGapAndDuplicateTimestamps` | 4.81 µs | 20.0 ns |
| `Time.RejectUnmarkedDiscontinuity` | 9.92 µs | 410.0 ns |

</details>

### video

[Benchmark](../../../modules/media/benches/video.cpp) · [Correctness tests](../../../modules/media/tests/video.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `DecodeVideoStream/64` | CPU | 8.908 ms | 311.24 µs | 8.916 ms | 7,185 |
| `DecodeVideoStream/512` | CPU | 69.580 ms | 1.160 ms | 69.581 ms | 7,358 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Video.VariableRateFramesDrainAndSeek` | 418.54 µs | 12.10 µs |
| `Video.RejectDuplicatePtsAndShortOutput` | 158.29 µs | 2.81 µs |
| `Video.LimitedRangeLumaUsesVideoBlackAndWhite` | 165.54 µs | 18.85 µs |

</details>

### volume

[Benchmark](../../../modules/media/benches/volume.cpp) · [Correctness tests](../../../modules/media/tests/volume.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `InflateVoxelGrid/64` | CPU | 664.10 µs | 9.18 µs | 664.14 µs | 394,738,453 |
| `InflateVoxelGrid/256` | CPU | 39.269 ms | 573.16 µs | 39.269 ms | 427,243,357 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Volume.PhysicalGridChannelsAndOwnership` | 667.16 µs | 11.96 µs |
| `Volume.UnknownIsNotFree` | 1.593 ms | 206.80 µs |
| `Volume.RejectMismatchedShapeAndContradictoryEvidence` | 44.14 µs | 10.92 µs |

</details>

[All reports](../README.md) · [Reproduce locally](../../../benches/README.md)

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
| `ReadNpyBatch/65536/32` | CPU | 46.843 ms | 571.07 µs | 46.844 ms | 1,432,627,813 |
| `ReadNpyBatch/64/1024` | CPU | 4.669 ms | 707.70 µs | 4.670 ms | 14,372,042,168 |

<details>
<summary>Debug scenarios (7)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Array.ExplicitBigEndianAndFortranOrder` | 44.90 µs | 650.0 ns |
| `Array.LiteralScalarAndForbiddenObjects` | 26.56 µs | 1.14 µs |
| `Array.SelectOneMemberAndCheckBudget` | 425.60 µs | 6.44 µs |
| `Array.MetadataKeepsExactIds` | 209.12 µs | 2.50 µs |
| `Array.OffsetReaderAndIndependentHeaderAndPayloadLimits` | 69.44 µs | 2.07 µs |
| `Array.CompressedPayloadCrossesChunksAndPreservesShapeAndBudget` | 20.919 ms | 176.88 µs |
| `Array.CompressedBooleanValidationAndDeferredChecksum` | 472.15 µs | 10.39 µs |

</details>

### cloud

[Benchmark](../../../modules/media/benches/cloud.cpp) · [Correctness tests](../../../modules/media/tests/cloud.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `StreamLidarPly/65536` | CPU | 44.382 ms | 472.59 µs | 44.383 ms | 1,476,618 |
| `StreamLidarPly/262144` | CPU | 181.079 ms | 3.279 ms | 181.081 ms | 1,447,677 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Cloud.TypedBatchesAndStableSourceRows` | 172.62 µs | 441.0 ns |
| `Cloud.PointProfilesPreserveMeasuredCoordinates` | 890.36 µs | 10.89 µs |
| `Cloud.UnknownVectorFieldsAndTruncation` | 254.41 µs | 1.38 µs |
| `Cloud.EarlyExitReleasesCompressedStream` | 561.70 µs | 180.0 ns |

</details>

### depth

[Benchmark](../../../modules/media/benches/depth.cpp) · [Correctness tests](../../../modules/media/tests/depth.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `LoadDepthPlane/512` | CPU | 33.41 µs | 158.8 ns | 33.40 µs | 7,847,106,344 |
| `LoadDepthPlane/2048` | CPU | 1.649 ms | 19.38 µs | 1.649 ms | 2,544,043,967 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Depth.StoredUnitsAndPageSelection` | 146.78 µs | 370.0 ns |
| `Depth.StereoConfidenceAndSeparateColorSensor` | 1.427 ms | 99.99 µs |
| `Depth.NoInventedUnitsOrInvalidMasks` | 705.10 µs | 5.40 µs |

</details>

### image

[Benchmark](../../../modules/media/benches/image.cpp) · [Correctness tests](../../../modules/media/tests/image.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `DecodePng/32/0` | CPU | 7.75 µs | 50.3 ns | 7.75 µs | 132,105,343 |
| `DecodePng/512/0` | CPU | 1.026 ms | 11.90 µs | 1.026 ms | 255,431,250 |
| `DecodePng/32/1` | CPU | 9.97 µs | 43.5 ns | 9.98 µs | 102,662,305 |
| `DecodePng/512/1` | CPU | 1.106 ms | 73.50 µs | 1.106 ms | 237,022,335 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Image.KnownPngAndHeader` | 50.99 µs | 400.0 ns |
| `Image.NativeGray16AndLimits` | 125.85 µs | 1.73 µs |
| `Image.ColorProfilesAndPaddedRows` | 278.47 µs | 2.71 µs |
| `Image.LosslessWebpKeepsTransparentEvidence` | 205.31 µs | 1.59 µs |

</details>

### live

[Benchmark](../../../modules/media/benches/live.cpp) · [Correctness tests](../../../modules/media/tests/live.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `DrainVirtualCameras/8` | CPU | 3.148 ms | 190.57 µs | 6.845 ms | 25,415 |
| `DrainVirtualCameras/64` | CPU | 27.442 ms | 4.503 ms | 57.896 ms | 23,322 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Live.BoundedVirtualCameraAndDrain` | 807.89 µs | 7.84 µs |
| `Live.DropAccountingAndCancellation` | 1.672 ms | 9.41 µs |
| `Live.RefuseOtherProtocolsBeforeOpen` | 27.11 µs | 89.0 ns |

</details>

### mesh

[Benchmark](../../../modules/media/benches/mesh.cpp) · [Correctness tests](../../../modules/media/tests/mesh.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `LoadObjFaces/4096` | CPU | 2.798 ms | 39.08 µs | 2.797 ms | 1,464,105 |
| `LoadObjFaces/65536` | CPU | 36.731 ms | 1.596 ms | 36.731 ms | 1,784,205 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Mesh.ObjIndicesAndShading` | 862.98 µs | 137.19 µs |
| `Mesh.AssetBundles` | 2.947 ms | 149.07 µs |
| `Mesh.RejectPolygonBadIndexAndOversize` | 2.681 ms | 217.32 µs |
| `Mesh.EmbeddedTextureSurvivesGlbWithoutExternalReads` | 1.275 ms | 3.49 µs |

</details>

### meta

[Benchmark](../../../modules/media/benches/meta.cpp) · [Correctness tests](../../../modules/media/tests/meta.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ParseExifOrientation/4096` | CPU | 416.72 µs | 11.80 µs | 416.68 µs | 9,829,176 |
| `ParseExifOrientation/65536` | CPU | 6.717 ms | 144.00 µs | 6.723 ms | 9,756,055 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Meta.BothByteOrdersAndMalformedOffsets` | 13.79 µs | 80.0 ns |
| `Meta.IndexSkipsPixelsAndRetainsRawColorBytes` | 20.54 µs | 230.0 ns |
| `Meta.SharedImageRetainsOffsetsAndRejectsLateCancellation` | 13.24 µs | 110.0 ns |

</details>

### probe

[Benchmark](../../../modules/media/benches/probe.cpp) · [Correctness tests](../../../modules/media/tests/probe.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ProbeOffsetPng/4096` | CPU | 46.41 µs | 1.42 µs | 46.40 µs | 88,260,564 |
| `ProbeOffsetPng/65536` | CPU | 754.02 µs | 13.43 µs | 753.94 µs | 86,915,645 |

<details>
<summary>Debug scenarios (5)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Probe.BoundedSignatureAtCurrentPosition` | 15.52 µs | 200.0 ns |
| `Probe.ContainersAndHintsStayDistinct` | 15.38 µs | 200.0 ns |
| `Probe.OperationsAreProfileSpecific` | 3.05 µs | 40.0 ns |
| `Probe.SharedImageRespectsWindowsBudgetsAndStorageLifetime` | 18.21 µs | 160.0 ns |
| `Probe.FilePrefixAndTailCoverTheExactUnreadWindow` | 260.82 µs | 932.0 ns |

</details>

### seq

[Benchmark](../../../modules/media/benches/seq.cpp) · [Correctness tests](../../../modules/media/tests/seq.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `DecodeSparseSequence/256` | CPU | 11.420 ms | 282.76 µs | 11.419 ms | 22,417 |
| `DecodeSparseSequence/2048` | CPU | 93.223 ms | 1.990 ms | 93.224 ms | 21,969 |

<details>
<summary>Debug scenarios (1)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Sequence.LazyReverseRequestsPreserveGapsAndRepeats` | 61.16 µs | 671.0 ns |

</details>

### tiff

[Benchmark](../../../modules/media/benches/tiff.cpp) · [Correctness tests](../../../modules/media/tests/tiff.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ReadTiledPage/512` | CPU | 66.58 µs | 2.62 µs | 66.64 µs | 3,937,226,689 |
| `ReadTiledPage/2048` | CPU | 3.118 ms | 141.06 µs | 3.118 ms | 1,345,181,015 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Tiff.WindowAcrossFourTilesAndTwoPages` | 233.48 µs | 19.38 µs |
| `Tiff.StripAndWriteCeiling` | 238.22 µs | 1.11 µs |

</details>

### time

[Benchmark](../../../modules/media/benches/time.cpp) · [Correctness tests](../../../modules/media/tests/time.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `SeekFrameTimestamps/4096` | CPU | 196.26 µs | 2.86 µs | 196.25 µs | 20,870,557 |
| `SeekFrameTimestamps/65536` | CPU | 4.013 ms | 105.62 µs | 4.013 ms | 16,328,981 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Time.VariableRateGapAndDuplicateTimestamps` | 6.06 µs | 80.0 ns |
| `Time.RejectUnmarkedDiscontinuity` | 12.51 µs | 491.0 ns |

</details>

### video

[Benchmark](../../../modules/media/benches/video.cpp) · [Correctness tests](../../../modules/media/tests/video.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `DecodeVideoStream/64` | CPU | 13.592 ms | 46.86 µs | 13.591 ms | 4,709 |
| `DecodeVideoStream/512` | CPU | 105.324 ms | 3.870 ms | 106.434 ms | 4,861 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Video.VariableRateFramesDrainAndSeek` | 561.01 µs | 20.18 µs |
| `Video.RejectDuplicatePtsAndShortOutput` | 219.87 µs | 9.31 µs |
| `Video.LimitedRangeLumaUsesVideoBlackAndWhite` | 226.95 µs | 14.87 µs |

</details>

### volume

[Benchmark](../../../modules/media/benches/volume.cpp) · [Correctness tests](../../../modules/media/tests/volume.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `InflateVoxelGrid/64` | CPU | 838.00 µs | 43.67 µs | 837.98 µs | 312,821,226 |
| `InflateVoxelGrid/256` | CPU | 45.743 ms | 687.45 µs | 45.756 ms | 366,774,622 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Volume.PhysicalGridChannelsAndOwnership` | 766.78 µs | 27.62 µs |
| `Volume.UnknownIsNotFree` | 1.476 ms | 88.35 µs |
| `Volume.RejectMismatchedShapeAndContradictoryEvidence` | 46.39 µs | 17.12 µs |

</details>

[All reports](../README.md) · [Reproduce locally](../../../benches/README.md)

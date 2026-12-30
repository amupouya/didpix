# scene · modules

[All reports](../README.md) · [Method](../README.md#method) · [Tutorial](../../tutor/images.md) · [Component](../../../modules/scene)

**9 file pairs · 23 Release cases · 27 Debug scenarios**

Sensor synchronization, calibration, point sets and depth maps. The inputs are already decoded.

## Measurements

[attr](#attr) · [calib](#calib) · [clock](#clock) · [cloud](#cloud) · [depth](#depth) · [mesh](#mesh) · [sensor](#sensor) · [sync](#sync) · [volume](#volume)

Median and MAD use the indicated clock. Wall is the median elapsed time.
Units/s counts the work units defined in each source. Open a scenario table
for full test times including fixtures and assertions.

### attr

[Benchmark](../../../modules/scene/benches/attr.cpp) · [Correctness tests](../../../modules/scene/tests/attr.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ResolveStablePointIds/4096` | CPU | 9.49 µs | 275.1 ns | 9.49 µs | 431,751,129 |
| `ResolveStablePointIds/65536` | CPU | 152.76 µs | 5.60 µs | 152.73 µs | 429,020,457 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Attr.UnknownStridedFieldsAndStableIDs` | 38.97 µs | 1.52 µs |
| `Attr.ExactLargeClassAndIntensity` | 22.13 µs | 261.0 ns |
| `Attr.RejectMalformedColumnsAndAliasing` | 39.76 µs | 2.83 µs |

</details>

### calib

[Benchmark](../../../modules/scene/benches/calib.cpp) · [Correctness tests](../../../modules/scene/tests/calib.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `FindCalibrationIntervals/4096` | CPU | 26.12 µs | 667.3 ns | 26.12 µs | 156,808,894 |
| `FindCalibrationIntervals/65536` | CPU | 407.03 µs | 38.08 µs | 406.98 µs | 161,010,914 |
| `ProjectBatch/65536` | CPU | 3.561 ms | 124.58 µs | 3.561 ms | 18,404,986 |
| `ProjectBatch/262144` | CPU | 12.525 ms | 443.35 µs | 12.525 ms | 20,929,749 |
| `ProjectRotated/262144` | CPU | 12.578 ms | 382.85 µs | 12.577 ms | 20,841,309 |
| `ProjectWithDepth/65536` | CPU | 3.920 ms | 277.56 µs | 3.920 ms | 16,719,719 |
| `ProjectWithDepth/262144` | CPU | 16.411 ms | 948.48 µs | 16.411 ms | 15,973,479 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Calib.VersionsGapsAndMetricChain` | 21.44 µs | 181.0 ns |
| `Calib.MovingRigAtLargeEpoch` | 14.83 µs | 160.0 ns |
| `Calib.PixelTransformAndVisibility` | 15.55 µs | 101.0 ns |
| `Calib.SignedCameraDepthAndInvalidEvidence` | 9.45 µs | 39.0 ns |

</details>

### clock

[Benchmark](../../../modules/scene/benches/clock.cpp) · [Correctness tests](../../../modules/scene/tests/clock.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `StampVideoTicks/4096` | CPU | 95.52 µs | 2.42 µs | 95.62 µs | 42,882,302 |
| `StampVideoTicks/65536` | CPU | 1.573 ms | 46.67 µs | 1.573 ms | 41,669,362 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Clock.RationalTimeWithoutFrameDrift` | 6.11 µs | 40.0 ns |
| `Clock.ExtremesBeforeAndAfterOffset` | 11.74 µs | 141.0 ns |

</details>

### cloud

[Benchmark](../../../modules/scene/benches/cloud.cpp) · [Correctness tests](../../../modules/scene/tests/cloud.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ScanPoints/64` | CPU | 1.83 µs | 9.9 ns | 1.83 µs | 35,032,794 |
| `ScanPoints/4096` | CPU | 109.35 µs | 7.23 µs | 109.34 µs | 37,457,099 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Cloud.OverlappingSweepsPreserveEverySource` | 82.38 µs | 20.32 µs |
| `Cloud.SeparateMissingNonfiniteFilteredAndOutside` | 8.01 µs | 643.0 ns |
| `Cloud.BoundedBlocksAndCancellation` | 18.515 ms | 555.02 µs |

</details>

### depth

[Benchmark](../../../modules/scene/benches/depth.cpp) · [Correctness tests](../../../modules/scene/tests/depth.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `DecodeDepthMeters/256` | CPU | 1.398 ms | 45.06 µs | 1.397 ms | 46,892,493 |
| `DecodeDepthMeters/1024` | CPU | 25.799 ms | 626.94 µs | 25.800 ms | 40,643,817 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Depth.UnitsValidityAndAbsolutePixelCoordinates` | 29.74 µs | 712.0 ns |
| `Depth.RelativeAndStereo` | 25.69 µs | 3.22 µs |
| `Depth.ZBufferOcclusionAndMissingTarget` | 32.03 µs | 4.10 µs |

</details>

### mesh

[Benchmark](../../../modules/scene/benches/mesh.cpp) · [Correctness tests](../../../modules/scene/tests/mesh.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `SampleTriangle/4096` | CPU | 322.63 µs | 23.18 µs | 322.95 µs | 12,695,544 |
| `SampleTriangle/65536` | CPU | 5.265 ms | 112.79 µs | 5.265 ms | 12,447,116 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Mesh.OriginalFacesAndPerCornerUV` | 26.22 µs | 602.0 ns |
| `Mesh.LossAndSharedTargets` | 43.28 µs | 1.02 µs |
| `Mesh.InvalidAttachments` | 20.21 µs | 943.0 ns |

</details>

### sensor

[Benchmark](../../../modules/scene/benches/sensor.cpp) · [Correctness tests](../../../modules/scene/tests/sensor.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `OrderSensorRecords/4096` | CPU | 227.55 µs | 20.40 µs | 227.53 µs | 18,000,289 |
| `OrderSensorRecords/65536` | CPU | 6.129 ms | 428.83 µs | 6.129 ms | 10,692,302 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Sensor.PreserveSourceAndResolveDuplicates` | 14.87 µs | 1.27 µs |
| `Sensor.EmptyAndMalformedStreams` | 20.08 µs | 1.71 µs |

</details>

### sync

[Benchmark](../../../modules/scene/benches/sync.cpp) · [Correctness tests](../../../modules/scene/tests/sync.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `MatchCameraTicks/4096` | CPU | 362.86 µs | 18.92 µs | 362.84 µs | 11,288,039 |
| `MatchCameraTicks/65536` | CPU | 10.996 ms | 1.478 ms | 11.000 ms | 5,959,886 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Sync.OffsetToleranceCutsAndMissingViews` | 35.00 µs | 10.0 ns |
| `Sync.IrregularStreamAgainstEnumeration` | 10.266 ms | 510.81 µs |
| `Sync.RigIdentity` | 62.28 µs | 6.35 µs |

</details>

### volume

[Benchmark](../../../modules/scene/benches/volume.cpp) · [Correctness tests](../../../modules/scene/tests/volume.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `BorrowVolumeSections/4096` | CPU | 905.84 µs | 132.35 µs | 905.79 µs | 4,521,758 |
| `BorrowVolumeSections/65536` | CPU | 13.916 ms | 1.926 ms | 13.917 ms | 4,709,355 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Volume.PhysicalSectionsPreserveStridesAndChannels` | 29.11 µs | 180.0 ns |
| `Volume.SparseThreeStateSectionsAcrossAllAxes` | 31.10 µs | 5.09 µs |
| `Volume.LinearFieldAndUnknownSupport` | 29.01 µs | 5.46 µs |
| `Volume.SparseHugeGridDoesNotRequireDenseStorage` | 8.35 µs | 210.0 ns |

</details>

[All reports](../README.md) · [Reproduce locally](../../../benches/README.md)

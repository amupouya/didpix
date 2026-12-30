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
| `ResolveStablePointIds/4096` | CPU | 12.43 µs | 142.0 ns | 12.43 µs | 329,561,376 |
| `ResolveStablePointIds/65536` | CPU | 196.83 µs | 5.94 µs | 196.83 µs | 332,950,215 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Attr.UnknownStridedFieldsAndStableIDs` | 35.01 µs | 101.0 ns |
| `Attr.ExactLargeClassAndIntensity` | 18.59 µs | 160.0 ns |
| `Attr.RejectMalformedColumnsAndAliasing` | 38.15 µs | 260.0 ns |

</details>

### calib

[Benchmark](../../../modules/scene/benches/calib.cpp) · [Correctness tests](../../../modules/scene/tests/calib.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `FindCalibrationIntervals/4096` | CPU | 34.61 µs | 430.8 ns | 34.61 µs | 118,347,710 |
| `FindCalibrationIntervals/65536` | CPU | 558.30 µs | 20.43 µs | 558.25 µs | 117,384,615 |
| `ProjectBatch/65536` | CPU | 4.190 ms | 251.47 µs | 4.246 ms | 15,641,567 |
| `ProjectBatch/262144` | CPU | 16.465 ms | 711.67 µs | 16.483 ms | 15,921,176 |
| `ProjectRotated/262144` | CPU | 16.406 ms | 244.21 µs | 16.408 ms | 15,978,073 |
| `ProjectWithDepth/65536` | CPU | 4.919 ms | 217.89 µs | 4.918 ms | 13,324,216 |
| `ProjectWithDepth/262144` | CPU | 19.458 ms | 360.36 µs | 19.458 ms | 13,471,979 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Calib.VersionsGapsAndMetricChain` | 30.95 µs | 821.0 ns |
| `Calib.MovingRigAtLargeEpoch` | 20.54 µs | 261.0 ns |
| `Calib.PixelTransformAndVisibility` | 23.95 µs | 40.0 ns |
| `Calib.SignedCameraDepthAndInvalidEvidence` | 13.46 µs | 100.0 ns |

</details>

### clock

[Benchmark](../../../modules/scene/benches/clock.cpp) · [Correctness tests](../../../modules/scene/tests/clock.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `StampVideoTicks/4096` | CPU | 108.36 µs | 6.67 µs | 108.35 µs | 37,800,801 |
| `StampVideoTicks/65536` | CPU | 1.812 ms | 81.50 µs | 1.812 ms | 36,171,506 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Clock.RationalTimeWithoutFrameDrift` | 7.83 µs | 130.0 ns |
| `Clock.ExtremesBeforeAndAfterOffset` | 15.23 µs | 79.0 ns |

</details>

### cloud

[Benchmark](../../../modules/scene/benches/cloud.cpp) · [Correctness tests](../../../modules/scene/tests/cloud.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ScanPoints/64` | CPU | 2.24 µs | 38.4 ns | 2.24 µs | 28,599,721 |
| `ScanPoints/4096` | CPU | 142.44 µs | 3.93 µs | 142.42 µs | 28,756,691 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Cloud.OverlappingSweepsPreserveEverySource` | 70.81 µs | 1.89 µs |
| `Cloud.SeparateMissingNonfiniteFilteredAndOutside` | 8.44 µs | 340.0 ns |
| `Cloud.BoundedBlocksAndCancellation` | 22.154 ms | 32.89 µs |

</details>

### depth

[Benchmark](../../../modules/scene/benches/depth.cpp) · [Correctness tests](../../../modules/scene/tests/depth.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `DecodeDepthMeters/256` | CPU | 1.515 ms | 15.04 µs | 1.515 ms | 43,251,898 |
| `DecodeDepthMeters/1024` | CPU | 25.211 ms | 545.29 µs | 25.260 ms | 41,592,538 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Depth.UnitsValidityAndAbsolutePixelCoordinates` | 27.33 µs | 250.0 ns |
| `Depth.RelativeAndStereo` | 25.35 µs | 159.0 ns |
| `Depth.ZBufferOcclusionAndMissingTarget` | 32.13 µs | 89.0 ns |

</details>

### mesh

[Benchmark](../../../modules/scene/benches/mesh.cpp) · [Correctness tests](../../../modules/scene/tests/mesh.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `SampleTriangle/4096` | CPU | 418.46 µs | 14.05 µs | 420.26 µs | 9,788,211 |
| `SampleTriangle/65536` | CPU | 7.069 ms | 746.92 µs | 7.694 ms | 9,270,672 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Mesh.OriginalFacesAndPerCornerUV` | 28.34 µs | 251.0 ns |
| `Mesh.LossAndSharedTargets` | 52.28 µs | 582.0 ns |
| `Mesh.InvalidAttachments` | 26.01 µs | 20.0 ns |

</details>

### sensor

[Benchmark](../../../modules/scene/benches/sensor.cpp) · [Correctness tests](../../../modules/scene/tests/sensor.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `OrderSensorRecords/4096` | CPU | 289.41 µs | 8.48 µs | 289.39 µs | 14,152,993 |
| `OrderSensorRecords/65536` | CPU | 9.011 ms | 172.07 µs | 9.011 ms | 7,272,528 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Sensor.PreserveSourceAndResolveDuplicates` | 11.05 µs | 201.0 ns |
| `Sensor.EmptyAndMalformedStreams` | 15.43 µs | 581.0 ns |

</details>

### sync

[Benchmark](../../../modules/scene/benches/sync.cpp) · [Correctness tests](../../../modules/scene/tests/sync.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `MatchCameraTicks/4096` | CPU | 560.27 µs | 51.44 µs | 560.35 µs | 7,310,809 |
| `MatchCameraTicks/65536` | CPU | 12.599 ms | 404.20 µs | 12.608 ms | 5,201,823 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Sync.OffsetToleranceCutsAndMissingViews` | 56.36 µs | 5.03 µs |
| `Sync.IrregularStreamAgainstEnumeration` | 11.734 ms | 244.91 µs |
| `Sync.RigIdentity` | 35.86 µs | 350.0 ns |

</details>

### volume

[Benchmark](../../../modules/scene/benches/volume.cpp) · [Correctness tests](../../../modules/scene/tests/volume.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `BorrowVolumeSections/4096` | CPU | 1.247 ms | 49.18 µs | 1.249 ms | 3,285,864 |
| `BorrowVolumeSections/65536` | CPU | 20.762 ms | 997.36 µs | 20.781 ms | 3,156,603 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Volume.PhysicalSectionsPreserveStridesAndChannels` | 25.63 µs | 30.0 ns |
| `Volume.SparseThreeStateSectionsAcrossAllAxes` | 28.43 µs | 161.0 ns |
| `Volume.LinearFieldAndUnknownSupport` | 25.05 µs | 511.0 ns |
| `Volume.SparseHugeGridDoesNotRequireDenseStorage` | 6.87 µs | 30.0 ns |

</details>

[All reports](../README.md) · [Reproduce locally](../../../benches/README.md)

# raster · modules

[All reports](../README.md) · [Method](../README.md#method) · [Tutorial](../../tutor/masks.md) · [Component](../../../modules/raster)

**3 file pairs · 7 Release cases · 20 Debug scenarios**

Filling polygons, extracting contours and measuring conversion loss. Holes, boundaries and disconnected islands change the cost.

## Measurements

[audit](#audit) · [contours](#contours) · [fill](#fill)

Median and MAD use the indicated clock. Wall is the median elapsed time.
Units/s counts the work units defined in each source. Open a scenario table
for full test times including fixtures and assertions.

### audit

[Benchmark](../../../modules/raster/benches/audit.cpp) · [Correctness tests](../../../modules/raster/tests/audit.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `CheckFractionalCoverage/4096` | CPU | 610.19 µs | 37.33 µs | 610.19 µs | 6,712,666 |
| `CheckFractionalCoverage/65536` | CPU | 8.202 ms | 427.03 µs | 8.202 ms | 7,990,427 |

<details>
<summary>Debug scenarios (6)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Audit.FractionalErrorsAndClippingAreIndependent` | 238.93 µs | 8.23 µs |
| `Audit.ClippingSplitsShellAndSamplingDeletesOneIsland` | 373.03 µs | 7.31 µs |
| `Audit.FilledHoleAndEqualAreaDisplacement` | 273.95 µs | 11.30 µs |
| `Audit.EmptyAndExactRegions` | 134.86 µs | 6.41 µs |
| `Audit.PreservesSmallLossBesideVeryLargeClippedArea` | 211.23 µs | 2.07 µs |
| `Audit.ErrorsPropagateWithoutRepair` | 61.35 µs | 922.0 ns |

</details>

### contours

[Benchmark](../../../modules/raster/benches/contours.cpp) · [Correctness tests](../../../modules/raster/tests/contours.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `TraceIslands/1024` | CPU | 306.33 µs | 5.26 µs | 306.54 µs | 3,342,762 |
| `TraceIslands/16384` | CPU | 8.769 ms | 427.64 µs | 8.777 ms | 1,868,398 |

<details>
<summary>Debug scenarios (7)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Contours.SparseFullWidthAndDistantRowsUseOnlyCorners` | 105.79 µs | 4.20 µs |
| `Contours.NestedIslandHolesAndTileSeams` | 520.04 µs | 2.52 µs |
| `Contours.DiagonalContactsDependOnForegroundConnectivity` | 93.34 µs | 8.86 µs |
| `Contours.DenseSignedStridesOnlyInspectRequestedPixels` | 49.64 µs | 942.0 ns |
| `Contours.RejectVolumeInvalidWindowsAndCancellation` | 25.10 µs | 712.0 ns |
| `Contours.AllThreeByThreePatternsAndSeededGrids` | 60.858 ms | 938.99 µs |
| `Contours.CheckerboardHonorsLimitsBeforeUnboundedOutput` | 213.760 ms | 16.113 ms |

</details>

### fill

[Benchmark](../../../modules/raster/benches/fill.cpp) · [Correctness tests](../../../modules/raster/tests/fill.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `FillRectangle/64` | CPU | 1.10 µs | 26.4 ns | 1.10 µs | 58,363,688 |
| `FillRectangle/4096` | CPU | 43.31 µs | 2.14 µs | 43.31 µs | 94,567,650 |
| `FillRectangle/65536` | CPU | 814.98 µs | 17.93 µs | 814.99 µs | 80,414,419 |

<details>
<summary>Debug scenarios (7)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Fill.HalfOpenTiesHolesAndReversedWinding` | 68.50 µs | 1.42 µs |
| `Fill.DiagonalTiesAndAdjacentFloatingValues` | 93.91 µs | 812.0 ns |
| `Fill.PreparedWindowsRetainGlobalIndicesAndIndependentOverlap` | 82.17 µs | 180.0 ns |
| `Fill.SparseExtremesAndNarrowGap` | 85.74 µs | 2.18 µs |
| `Fill.ExactSignsRecoverCentersLostInInterpolation` | 3.111 ms | 17.41 µs |
| `Fill.RejectInvalidGeometryWindowsBudgetsAndCancellation` | 102.07 µs | 2.38 µs |
| `Fill.CompareClippedBatchesToIndependentPointQueries` | 52.459 ms | 253.33 µs |

</details>

[All reports](../README.md) · [Reproduce locally](../../../benches/README.md)

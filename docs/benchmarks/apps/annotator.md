# annotator · workflows

[All reports](../README.md) · [Method](../README.md#method) · [Tutorial](../../tutor/workflows.md) · [Component](../../../apps/annotator)

**13 file pairs · 26 Release cases · 36 Debug scenarios**

Geometry editing, brush strokes, tile updates and history. These timings cover C++ editing operations without rendering or event dispatch.

## Measurements

[boxes](#boxes) · [brush](#brush) · [draft](#draft) · [edit](#edit) · [gallery](#gallery) · [labels](#labels) · [polys](#polys) · [pose](#pose) · [schema](#schema) · [spatial](#spatial) · [tiles](#tiles) · [track](#track) · [view](#view)

Median and MAD use the indicated clock. Wall is the median elapsed time.
Units/s counts the work units defined in each source. Open a scenario table
for full test times including fixtures and assertions.

### boxes

[Benchmark](../../../apps/annotator/benches/boxes.cpp) · [Correctness tests](../../../apps/annotator/tests/boxes.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `DragBoxCorners/4096` | CPU | 251.61 µs | 19.46 µs | 260.32 µs | 16,278,965 |
| `DragBoxCorners/65536` | CPU | 3.837 ms | 306.72 µs | 3.838 ms | 17,081,756 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Boxes.ReverseDrawingNudgeAndFixedCorner` | 17.11 µs | 140.0 ns |
| `Boxes.RotatedAxisAndQuarterTurns` | 9.69 µs | 50.0 ns |

</details>

### brush

[Benchmark](../../../apps/annotator/benches/brush.cpp) · [Correctness tests](../../../apps/annotator/tests/brush.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `RasterizeLongStroke/4096` | CPU | 452.22 µs | 4.06 µs | 456.12 µs | 9,057,554 |
| `RasterizeLongStroke/65536` | CPU | 8.950 ms | 864.55 µs | 9.930 ms | 7,322,342 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Brush.NoHolesAcrossSparseEventsOrDepthSlices` | 36.65 µs | 681.0 ns |
| `Brush.SelectedComponentAndInstanceOverlap` | 27.06 µs | 421.0 ns |
| `Brush.PolygonHoleStaysBackground` | 45.38 µs | 642.0 ns |

</details>

### draft

[Benchmark](../../../apps/annotator/benches/draft.cpp) · [Correctness tests](../../../apps/annotator/tests/draft.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `UndoRedoDraft/256` | CPU | 35.72 µs | 1.53 µs | 35.72 µs | 14,331,712 |
| `UndoRedoDraft/4096` | CPU | 2.601 ms | 131.85 µs | 2.600 ms | 3,150,041 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Draft.CompetingTabsWithSameNumericHead` | 111.12 µs | 1.68 µs |
| `Draft.DelayedSaveCannotAcknowledgeUndoAndOfflineRetry` | 63.27 µs | 1.31 µs |
| `Draft.RehydrateUnsavedUndoOnFreshDocument` | 115.01 µs | 2.75 µs |
| `Draft.RejectForeignAndLateReceiptsWithoutDroppingTheLocalEdit` | 62.97 µs | 1.35 µs |

</details>

### edit

[Benchmark](../../../apps/annotator/benches/edit.cpp) · [Correctness tests](../../../apps/annotator/tests/edit.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `RelabelSelection/256` | CPU | 183.18 µs | 11.90 µs | 183.14 µs | 1,397,505 |
| `RelabelSelection/4096` | CPU | 6.390 ms | 788.34 µs | 6.396 ms | 640,963 |

<details>
<summary>Debug scenarios (5)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Edit.OneUndoForThreeImagesAndIndependentDeletion` | 145.48 µs | 220.0 ns |
| `Edit.DuplicateHasIndependentSourceBoundGeometry` | 136.09 µs | 40.0 ns |
| `Edit.SpatialRegionsAndJointsUseTheirOwnSource` | 128.11 µs | 4.86 µs |
| `Edit.PolicyEvidenceCannotAuthorizeADifferentClass` | 71.89 µs | 210.0 ns |
| `Edit.OneStrokeCanBeRecoveredAndUndoneAcrossASlice` | 149.88 µs | 5.98 µs |

</details>

### gallery

[Benchmark](../../../apps/annotator/benches/gallery.cpp) · [Correctness tests](../../../apps/annotator/tests/gallery.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `FilterArea/64` | CPU | 678.6 ns | 27.8 ns | 678.5 ns | 94,312,244 |
| `FilterArea/4096` | CPU | 29.47 µs | 516.1 ns | 29.46 µs | 139,004,601 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Gallery.FilterAndSortWithoutTreatingUnknownAsZero` | 18.17 µs | 10.0 ns |
| `Gallery.ReconcileMovedStaleAndMissingItems` | 4.22 µs | 80.0 ns |
| `Gallery.StableOrderingAcrossRepeatedKeysAndOutputBounds` | 4.723 ms | 113.73 µs |
| `Gallery.SortByClassOrIssueKeepsEmptyValuesLastAndTiesStable` | 32.94 µs | 360.0 ns |

</details>

### labels

[Benchmark](../../../apps/annotator/benches/labels.cpp) · [Correctness tests](../../../apps/annotator/tests/labels.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ResolveFavoriteAliases/4096` | CPU | 134.40 µs | 8.30 µs | 134.38 µs | 30,475,958 |
| `ResolveFavoriteAliases/65536` | CPU | 2.053 ms | 68.19 µs | 2.053 ms | 31,916,151 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Labels.FavoritesMultipleClassesAndRequiredFields` | 85.33 µs | 2.88 µs |
| `Labels.ExplicitNegativeRequiresExhaustiveClearScope` | 26.75 µs | 121.0 ns |

</details>

### polys

[Benchmark](../../../apps/annotator/benches/polys.cpp) · [Correctness tests](../../../apps/annotator/tests/polys.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `CutPolygonHoles/256` | CPU | 1.427 ms | 52.43 µs | 1.427 ms | 179,453 |
| `CutPolygonHoles/4096` | CPU | 22.125 ms | 838.53 µs | 22.141 ms | 185,134 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Polys.HoleTopologyAndExplicitClosure` | 129.68 µs | 50.0 ns |
| `Polys.SnapWithinEdgeTileUsingGlobalCenters` | 20.60 µs | 50.0 ns |

</details>

### pose

[Benchmark](../../../apps/annotator/benches/pose.cpp) · [Correctness tests](../../../apps/annotator/tests/pose.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `MirrorJointVisibility/4096` | CPU | 678.15 µs | 64.91 µs | 678.72 µs | 6,039,934 |
| `MirrorJointVisibility/65536` | CPU | 11.091 ms | 319.61 µs | 11.133 ms | 5,908,961 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Pose.MirrorCarriesOcclusionAndMissingLocation` | 19.75 µs | 572.0 ns |
| `Pose.RejectUnknownOrDuplicateJoints` | 18.30 µs | 442.0 ns |

</details>

### schema

[Benchmark](../../../apps/annotator/benches/schema.cpp) · [Correctness tests](../../../apps/annotator/tests/schema.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `PredictMergeImpact/4096` | CPU | 83.03 µs | 2.47 µs | 83.02 µs | 49,334,297 |
| `PredictMergeImpact/65536` | CPU | 3.426 ms | 504.55 µs | 3.426 ms | 19,127,790 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Schema.RenameAndMergeIdentifyEveryAffectedSplit` | 79.66 µs | 4.40 µs |
| `Schema.AmbiguousClassRequiresReassignmentAndStaleRowsFail` | 45.69 µs | 2.37 µs |
| `Schema.AddedOptionalAttributeChangesTheEditorButNotIdentity` | 30.19 µs | 691.0 ns |
| `Schema.UnchangedFieldAndRevisedRangeHaveDifferentEditorImpact` | 75.86 µs | 8.85 µs |

</details>

### spatial

[Benchmark](../../../apps/annotator/benches/spatial.cpp) · [Correctness tests](../../../apps/annotator/tests/spatial.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `RepositionCuboid/4096` | CPU | 744.40 µs | 37.18 µs | 744.43 µs | 5,502,406 |
| `RepositionCuboid/65536` | CPU | 11.424 ms | 384.77 µs | 11.425 ms | 5,736,517 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Spatial.MillimeterCuboidAndMissingCameraKeepOverrides` | 50.62 µs | 1.33 µs |
| `Spatial.OriginalMeshAndLidarIdsOnly` | 25.82 µs | 89.0 ns |

</details>

### tiles

[Benchmark](../../../apps/annotator/benches/tiles.cpp) · [Correctness tests](../../../apps/annotator/tests/tiles.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `StreamVisibleTiles/512` | CPU | 77.99 µs | 812.2 ns | 77.99 µs | 3,361,270,856 |
| `StreamVisibleTiles/2048` | CPU | 1.692 ms | 31.54 µs | 1.703 ms | 2,478,368,171 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Tiles.FourVisibleCornersReadOnce` | 137.82 µs | 7.92 µs |
| `Tiles.SecondTileFailureAndSeamSpanningUndo` | 301.44 µs | 60.0 ns |

</details>

### track

[Benchmark](../../../apps/annotator/benches/track.cpp) · [Correctness tests](../../../apps/annotator/tests/track.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `PinTimelineFrames/4096` | CPU | 138.74 µs | 5.66 µs | 138.72 µs | 29,523,302 |
| `PinTimelineFrames/65536` | CPU | 2.428 ms | 189.84 µs | 2.442 ms | 26,990,355 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Track.VariableRateAndCoincidentFrames` | 36.56 µs | 1.69 µs |
| `Track.BothDirectionsLocksAndSplitLineage` | 52.36 µs | 410.0 ns |

</details>

### view

[Benchmark](../../../apps/annotator/benches/view.cpp) · [Correctness tests](../../../apps/annotator/tests/view.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `MapZoomedCursor/4096` | CPU | 20.98 µs | 115.4 ns | 20.98 µs | 195,219,324 |
| `MapZoomedCursor/65536` | CPU | 333.27 µs | 3.42 µs | 336.67 µs | 196,646,820 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `View.CursorAtFourHundredPercentAndScrolledDrag` | 4.88 µs | 49.0 ns |
| `View.CenterFitAndInvalidZoom` | 11.51 µs | 130.0 ns |

</details>

[All reports](../README.md) · [Reproduce locally](../../../benches/README.md)

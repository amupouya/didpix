# annotator · workflows

<!-- current:start -->
[Current suite](../README.md#current-suite) · [Measurement method](../README.md#current-method)

## Current run

**13 file pairs · 26 kernel cases · 36 scenarios**. Open a file to see its results. CUDA marks cases taken from the GPU-enabled build.

<details>
<summary>boxes.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/annotator/benches/boxes.cpp) · [Tests](../../../apps/annotator/tests/boxes.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `DragBoxCorners/4096` | cpu | 200.521 µs | 8.082 µs | 200.815 µs | 20,426,829.9 |
| `DragBoxCorners/65536` | cpu | 3.154 ms | 105.654 µs | 3.158 ms | 20,776,864.9 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Boxes.ReverseDrawingNudgeAndFixedCorner` | 14.197 µs | 170.000 ns |
| `Boxes.RotatedAxisAndQuarterTurns` | 8.095 µs | 150.000 ns |

</details>

<details>
<summary>brush.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../apps/annotator/benches/brush.cpp) · [Tests](../../../apps/annotator/tests/brush.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `RasterizeLongStroke/4096` | cpu | 305.073 µs | 24.760 µs | 305.394 µs | 13,426,278.4 |
| `RasterizeLongStroke/65536` | cpu | 5.851 ms | 343.696 µs | 5.851 ms | 11,200,290.1 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Brush.NoHolesAcrossSparseEventsOrDepthSlices` | 28.884 µs | 420.000 ns |
| `Brush.SelectedComponentAndInstanceOverlap` | 22.242 µs | 552.000 ns |
| `Brush.PolygonHoleStaysBackground` | 37.421 µs | 411.000 ns |

</details>

<details>
<summary>draft.cpp · 2 kernels · 4 scenarios</summary>

[Benchmark](../../../apps/annotator/benches/draft.cpp) · [Tests](../../../apps/annotator/tests/draft.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `UndoRedoDraft/256` | cpu | 24.612 µs | 1.174 µs | 24.609 µs | 20,802,909.3 |
| `UndoRedoDraft/4096` | cpu | 1.202 ms | 103.249 µs | 1.202 ms | 6,812,992.4 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Draft.CompetingTabsWithSameNumericHead` | 88.447 µs | 501.000 ns |
| `Draft.DelayedSaveCannotAcknowledgeUndoAndOfflineRetry` | 52.228 µs | 250.000 ns |
| `Draft.RehydrateUnsavedUndoOnFreshDocument` | 94.238 µs | 1.463 µs |
| `Draft.RejectForeignAndLateReceiptsWithoutDroppingTheLocalEdit` | 51.387 µs | 10.000 ns |

</details>

<details>
<summary>edit.cpp · 2 kernels · 5 scenarios</summary>

[Benchmark](../../../apps/annotator/benches/edit.cpp) · [Tests](../../../apps/annotator/tests/edit.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `RelabelSelection/256` | cpu | 125.932 µs | 5.675 µs | 125.922 µs | 2,032,844.5 |
| `RelabelSelection/4096` | cpu | 2.993 ms | 643.027 µs | 2.993 ms | 1,368,619.7 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Edit.OneUndoForThreeImagesAndIndependentDeletion` | 114.877 µs | 2.144 µs |
| `Edit.DuplicateHasIndependentSourceBoundGeometry` | 109.116 µs | 341.000 ns |
| `Edit.SpatialRegionsAndJointsUseTheirOwnSource` | 99.898 µs | 532.000 ns |
| `Edit.PolicyEvidenceCannotAuthorizeADifferentClass` | 56.487 µs | 151.000 ns |
| `Edit.OneStrokeCanBeRecoveredAndUndoneAcrossASlice` | 111.922 µs | 873.000 ns |

</details>

<details>
<summary>gallery.cpp · 2 kernels · 4 scenarios</summary>

[Benchmark](../../../apps/annotator/benches/gallery.cpp) · [Tests](../../../apps/annotator/tests/gallery.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `FilterArea/64` | cpu | 402.360 ns | 11.310 ns | 402.330 ns | 159,061,696.5 |
| `FilterArea/4096` | cpu | 19.769 µs | 1.041 µs | 19.766 µs | 207,198,246.6 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Gallery.FilterAndSortWithoutTreatingUnknownAsZero` | 13.976 µs | 311.000 ns |
| `Gallery.ReconcileMovedStaleAndMissingItems` | 3.416 µs | 11.000 ns |
| `Gallery.StableOrderingAcrossRepeatedKeysAndOutputBounds` | 3.018 ms | 89.860 µs |
| `Gallery.SortByClassOrIssueKeepsEmptyValuesLastAndTiesStable` | 23.805 µs | 181.000 ns |

</details>

<details>
<summary>labels.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/annotator/benches/labels.cpp) · [Tests](../../../apps/annotator/tests/labels.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ResolveFavoriteAliases/4096` | cpu | 92.875 µs | 8.199 µs | 92.868 µs | 44,102,213.6 |
| `ResolveFavoriteAliases/65536` | cpu | 1.623 ms | 156.157 µs | 1.625 ms | 40,369,771.0 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Labels.FavoritesMultipleClassesAndRequiredFields` | 72.386 µs | 1.774 µs |
| `Labels.ExplicitNegativeRequiresExhaustiveClearScope` | 20.909 µs | 9.000 ns |

</details>

<details>
<summary>polys.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/annotator/benches/polys.cpp) · [Tests](../../../apps/annotator/tests/polys.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `CutPolygonHoles/256` | cpu | 970.383 µs | 24.991 µs | 970.389 µs | 263,813.5 |
| `CutPolygonHoles/4096` | cpu | 16.026 ms | 1.199 ms | 16.026 ms | 255,587.6 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Polys.HoleTopologyAndExplicitClosure` | 114.366 µs | 8.346 µs |
| `Polys.SnapWithinEdgeTileUsingGlobalCenters` | 18.766 µs | 591.000 ns |

</details>

<details>
<summary>pose.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/annotator/benches/pose.cpp) · [Tests](../../../apps/annotator/tests/pose.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `MirrorJointVisibility/4096` | cpu | 521.967 µs | 70.084 µs | 521.918 µs | 7,847,232.3 |
| `MirrorJointVisibility/65536` | cpu | 6.273 ms | 571.642 µs | 6.273 ms | 10,447,108.2 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Pose.MirrorCarriesOcclusionAndMissingLocation` | 16.441 µs | 1.062 µs |
| `Pose.RejectUnknownOrDuplicateJoints` | 14.177 µs | 171.000 ns |

</details>

<details>
<summary>schema.cpp · 2 kernels · 4 scenarios</summary>

[Benchmark](../../../apps/annotator/benches/schema.cpp) · [Tests](../../../apps/annotator/tests/schema.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `PredictMergeImpact/4096` | cpu | 57.887 µs | 1.929 µs | 57.879 µs | 70,758,519.3 |
| `PredictMergeImpact/65536` | cpu | 2.141 ms | 77.931 µs | 2.140 ms | 30,616,145.9 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Schema.RenameAndMergeIdentifyEveryAffectedSplit` | 64.332 µs | 1.322 µs |
| `Schema.AmbiguousClassRequiresReassignmentAndStaleRowsFail` | 36.519 µs | 1.102 µs |
| `Schema.AddedOptionalAttributeChangesTheEditorButNotIdentity` | 25.167 µs | 801.000 ns |
| `Schema.UnchangedFieldAndRevisedRangeHaveDifferentEditorImpact` | 52.839 µs | 170.000 ns |

</details>

<details>
<summary>spatial.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/annotator/benches/spatial.cpp) · [Tests](../../../apps/annotator/tests/spatial.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `RepositionCuboid/4096` | cpu | 526.337 µs | 32.678 µs | 526.307 µs | 7,782,083.4 |
| `RepositionCuboid/65536` | cpu | 8.546 ms | 540.751 µs | 8.547 ms | 7,668,440.1 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Spatial.MillimeterCuboidAndMissingCameraKeepOverrides` | 41.358 µs | 731.000 ns |
| `Spatial.OriginalMeshAndLidarIdsOnly` | 19.527 µs | 120.000 ns |

</details>

<details>
<summary>tiles.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/annotator/benches/tiles.cpp) · [Tests](../../../apps/annotator/tests/tiles.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `StreamVisibleTiles/512` | cpu | 50.975 µs | 1.723 µs | 50.972 µs | 5,142,575,281.4 |
| `StreamVisibleTiles/2048` | cpu | 1.092 ms | 78.536 µs | 1.092 ms | 3,839,375,126.1 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Tiles.FourVisibleCornersReadOnce` | 155.864 µs | 7.054 µs |
| `Tiles.SecondTileFailureAndSeamSpanningUndo` | 254.661 µs | 12.824 µs |

</details>

<details>
<summary>track.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/annotator/benches/track.cpp) · [Tests](../../../apps/annotator/tests/track.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `PinTimelineFrames/4096` | cpu | 124.711 µs | 27.774 µs | 124.696 µs | 32,843,818.3 |
| `PinTimelineFrames/65536` | cpu | 1.835 ms | 135.262 µs | 1.835 ms | 35,708,292.2 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Track.VariableRateAndCoincidentFrames` | 29.115 µs | 191.000 ns |
| `Track.BothDirectionsLocksAndSplitLineage` | 40.096 µs | 581.000 ns |

</details>

<details>
<summary>view.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/annotator/benches/view.cpp) · [Tests](../../../apps/annotator/tests/view.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `MapZoomedCursor/4096` | cpu | 14.533 µs | 392.084 ns | 14.545 µs | 281,846,192.1 |
| `MapZoomedCursor/65536` | cpu | 238.875 µs | 2.297 µs | 238.850 µs | 274,352,412.2 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `View.CursorAtFourHundredPercentAndScrolledDrag` | 3.626 µs | 91.000 ns |
| `View.CenterFitAndInvalidZoom` | 8.436 µs | 20.000 ns |

</details>

## Earlier measurements
<!-- current:end -->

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
| `DragBoxCorners/4096` | CPU | 123.41 µs | 3.59 µs | 123.60 µs | 33,189,738 |
| `DragBoxCorners/65536` | CPU | 1.969 ms | 51.23 µs | 1.968 ms | 33,290,797 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Boxes.ReverseDrawingNudgeAndFixedCorner` | 15.07 µs | 110.0 ns |
| `Boxes.RotatedAxisAndQuarterTurns` | 9.30 µs | 410.0 ns |

</details>

### brush

[Benchmark](../../../apps/annotator/benches/brush.cpp) · [Correctness tests](../../../apps/annotator/tests/brush.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `RasterizeLongStroke/4096` | CPU | 262.08 µs | 6.63 µs | 262.06 µs | 15,628,874 |
| `RasterizeLongStroke/65536` | CPU | 5.534 ms | 223.36 µs | 5.534 ms | 11,842,313 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Brush.NoHolesAcrossSparseEventsOrDepthSlices` | 32.01 µs | 101.0 ns |
| `Brush.SelectedComponentAndInstanceOverlap` | 25.31 µs | 240.0 ns |
| `Brush.PolygonHoleStaysBackground` | 43.19 µs | 1.42 µs |

</details>

### draft

[Benchmark](../../../apps/annotator/benches/draft.cpp) · [Correctness tests](../../../apps/annotator/tests/draft.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `UndoRedoDraft/256` | CPU | 23.54 µs | 441.6 ns | 23.54 µs | 21,745,739 |
| `UndoRedoDraft/4096` | CPU | 1.107 ms | 106.55 µs | 1.107 ms | 7,399,682 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Draft.CompetingTabsWithSameNumericHead` | 99.92 µs | 7.71 µs |
| `Draft.DelayedSaveCannotAcknowledgeUndoAndOfflineRetry` | 59.05 µs | 762.0 ns |
| `Draft.RehydrateUnsavedUndoOnFreshDocument` | 104.63 µs | 1.39 µs |
| `Draft.RejectForeignAndLateReceiptsWithoutDroppingTheLocalEdit` | 57.09 µs | 391.0 ns |

</details>

### edit

[Benchmark](../../../apps/annotator/benches/edit.cpp) · [Correctness tests](../../../apps/annotator/tests/edit.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `RelabelSelection/256` | CPU | 99.66 µs | 2.77 µs | 99.64 µs | 2,568,828 |
| `RelabelSelection/4096` | CPU | 3.157 ms | 334.59 µs | 3.434 ms | 1,297,413 |

<details>
<summary>Debug scenarios (5)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Edit.OneUndoForThreeImagesAndIndependentDeletion` | 161.60 µs | 4.80 µs |
| `Edit.DuplicateHasIndependentSourceBoundGeometry` | 131.42 µs | 5.65 µs |
| `Edit.SpatialRegionsAndJointsUseTheirOwnSource` | 124.33 µs | 9.81 µs |
| `Edit.PolicyEvidenceCannotAuthorizeADifferentClass` | 66.07 µs | 2.05 µs |
| `Edit.OneStrokeCanBeRecoveredAndUndoneAcrossASlice` | 137.78 µs | 971.0 ns |

</details>

### gallery

[Benchmark](../../../apps/annotator/benches/gallery.cpp) · [Correctness tests](../../../apps/annotator/tests/gallery.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `FilterArea/64` | CPU | 378.2 ns | 6.2 ns | 378.1 ns | 169,236,043 |
| `FilterArea/4096` | CPU | 16.76 µs | 254.4 ns | 16.76 µs | 244,340,567 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Gallery.FilterAndSortWithoutTreatingUnknownAsZero` | 16.47 µs | 1.52 µs |
| `Gallery.ReconcileMovedStaleAndMissingItems` | 3.98 µs | 510.0 ns |
| `Gallery.StableOrderingAcrossRepeatedKeysAndOutputBounds` | 4.812 ms | 10.91 µs |
| `Gallery.SortByClassOrIssueKeepsEmptyValuesLastAndTiesStable` | 30.62 µs | 1.39 µs |

</details>

### labels

[Benchmark](../../../apps/annotator/benches/labels.cpp) · [Correctness tests](../../../apps/annotator/tests/labels.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ResolveFavoriteAliases/4096` | CPU | 79.77 µs | 7.29 µs | 79.76 µs | 51,346,461 |
| `ResolveFavoriteAliases/65536` | CPU | 1.220 ms | 125.12 µs | 1.220 ms | 53,700,853 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Labels.FavoritesMultipleClassesAndRequiredFields` | 82.19 µs | 8.66 µs |
| `Labels.ExplicitNegativeRequiresExhaustiveClearScope` | 30.33 µs | 4.17 µs |

</details>

### polys

[Benchmark](../../../apps/annotator/benches/polys.cpp) · [Correctness tests](../../../apps/annotator/tests/polys.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `CutPolygonHoles/256` | CPU | 902.98 µs | 61.64 µs | 902.88 µs | 283,504 |
| `CutPolygonHoles/4096` | CPU | 14.261 ms | 609.14 µs | 14.261 ms | 287,224 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Polys.HoleTopologyAndExplicitClosure` | 114.36 µs | 1.71 µs |
| `Polys.SnapWithinEdgeTileUsingGlobalCenters` | 18.68 µs | 70.0 ns |

</details>

### pose

[Benchmark](../../../apps/annotator/benches/pose.cpp) · [Correctness tests](../../../apps/annotator/tests/pose.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `MirrorJointVisibility/4096` | CPU | 398.42 µs | 20.66 µs | 398.38 µs | 10,280,541 |
| `MirrorJointVisibility/65536` | CPU | 6.282 ms | 172.64 µs | 6.282 ms | 10,431,788 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Pose.MirrorCarriesOcclusionAndMissingLocation` | 17.89 µs | 430.0 ns |
| `Pose.RejectUnknownOrDuplicateJoints` | 18.06 µs | 1.31 µs |

</details>

### schema

[Benchmark](../../../apps/annotator/benches/schema.cpp) · [Correctness tests](../../../apps/annotator/tests/schema.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `PredictMergeImpact/4096` | CPU | 57.50 µs | 127.5 ns | 57.50 µs | 71,231,513 |
| `PredictMergeImpact/65536` | CPU | 1.925 ms | 57.75 µs | 1.924 ms | 34,053,318 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Schema.RenameAndMergeIdentifyEveryAffectedSplit` | 72.84 µs | 8.68 µs |
| `Schema.AmbiguousClassRequiresReassignmentAndStaleRowsFail` | 45.16 µs | 1.71 µs |
| `Schema.AddedOptionalAttributeChangesTheEditorButNotIdentity` | 27.77 µs | 2.80 µs |
| `Schema.UnchangedFieldAndRevisedRangeHaveDifferentEditorImpact` | 63.48 µs | 8.78 µs |

</details>

### spatial

[Benchmark](../../../apps/annotator/benches/spatial.cpp) · [Correctness tests](../../../apps/annotator/tests/spatial.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `RepositionCuboid/4096` | CPU | 449.33 µs | 11.22 µs | 449.29 µs | 9,115,863 |
| `RepositionCuboid/65536` | CPU | 7.143 ms | 240.21 µs | 7.144 ms | 9,174,292 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Spatial.MillimeterCuboidAndMissingCameraKeepOverrides` | 47.49 µs | 160.0 ns |
| `Spatial.OriginalMeshAndLidarIdsOnly` | 23.34 µs | 340.0 ns |

</details>

### tiles

[Benchmark](../../../apps/annotator/benches/tiles.cpp) · [Correctness tests](../../../apps/annotator/tests/tiles.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `StreamVisibleTiles/512` | CPU | 44.62 µs | 3.15 µs | 44.62 µs | 5,875,113,292 |
| `StreamVisibleTiles/2048` | CPU | 932.60 µs | 17.35 µs | 932.63 µs | 4,497,440,483 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Tiles.FourVisibleCornersReadOnce` | 119.00 µs | 1.68 µs |
| `Tiles.SecondTileFailureAndSeamSpanningUndo` | 317.72 µs | 30.12 µs |

</details>

### track

[Benchmark](../../../apps/annotator/benches/track.cpp) · [Correctness tests](../../../apps/annotator/tests/track.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `PinTimelineFrames/4096` | CPU | 97.51 µs | 1.03 µs | 97.56 µs | 42,005,169 |
| `PinTimelineFrames/65536` | CPU | 1.631 ms | 12.29 µs | 1.632 ms | 40,191,854 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Track.VariableRateAndCoincidentFrames` | 33.46 µs | 180.0 ns |
| `Track.BothDirectionsLocksAndSplitLineage` | 49.72 µs | 441.0 ns |

</details>

### view

[Benchmark](../../../apps/annotator/benches/view.cpp) · [Correctness tests](../../../apps/annotator/tests/view.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `MapZoomedCursor/4096` | CPU | 10.63 µs | 218.2 ns | 10.63 µs | 385,340,967 |
| `MapZoomedCursor/65536` | CPU | 173.96 µs | 1.13 µs | 173.94 µs | 376,740,342 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `View.CursorAtFourHundredPercentAndScrolledDrag` | 4.59 µs | 141.0 ns |
| `View.CenterFitAndInvalidZoom` | 10.22 µs | 10.0 ns |

</details>

[All reports](../README.md) · [Reproduce locally](../../../benches/README.md)

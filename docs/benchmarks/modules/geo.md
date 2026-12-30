# geo · modules

[All reports](../README.md) · [Method](../README.md#method) · [Tutorial](../../tutor/masks.md) · [Component](../../../modules/geo)

**49 file pairs · 100 Release cases · 197 Debug scenarios**

Geometry primitives, overlap, transforms and projection. Compare sizes within one representation and operation.

## Measurements

[boxes_clip](#boxes_clip) · [boxes_convert](#boxes_convert) · [boxes_measure](#boxes_measure) · [boxes_overlap](#boxes_overlap) · [boxes_pairs](#boxes_pairs) · [boxes_relations](#boxes_relations) · [boxes_scale](#boxes_scale) · [boxes_validate](#boxes_validate) · [boxes_windows](#boxes_windows) · [camera_lens](#camera_lens) · [camera_stereo](#camera_stereo) · [coords_distance](#coords_distance) · [coords_extrema](#coords_extrema) · [coords_nearest](#coords_nearest) · [coords_permute](#coords_permute) · [coords_validate](#coords_validate) · [coords_vector](#coords_vector) · [cuboids_shape](#cuboids_shape) · [cuboids_solid](#cuboids_solid) · [frames](#frames) · [grid](#grid) · [maps](#maps) · [mesh_query](#mesh_query) · [mesh_surface](#mesh_surface) · [mesh_voxels](#mesh_voxels) · [obb_corners](#obb_corners) · [obb_fit](#obb_fit) · [obb_overlap](#obb_overlap) · [obb_relations](#obb_relations) · [obb_validate](#obb_validate) · [paths_clip](#paths_clip) · [paths_distance](#paths_distance) · [paths_intersect](#paths_intersect) · [paths_length](#paths_length) · [paths_membership](#paths_membership) · [paths_nearest](#paths_nearest) · [paths_project](#paths_project) · [paths_simplify](#paths_simplify) · [polys_boolean](#polys_boolean) · [polys_contains](#polys_contains) · [polys_measure](#polys_measure) · [polys_minimum](#polys_minimum) · [polys_overlap](#polys_overlap) · [polys_ring](#polys_ring) · [polys_validate](#polys_validate) · [pred](#pred) · [warp_path](#warp_path) · [warp_region](#warp_region) · [warp_spatial](#warp_spatial)

Median and MAD use the indicated clock. Wall is the median elapsed time.
Units/s counts the work units defined in each source. Open a scenario table
for full test times including fixtures and assertions.

### boxes_clip

[Benchmark](../../../modules/geo/benches/boxes_clip.cpp) · [Correctness tests](../../../modules/geo/tests/boxes_clip.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ClipDetections/4096` | CPU | 43.88 µs | 4.63 µs | 43.92 µs | 93,346,246 |
| `ClipDetections/65536` | CPU | 827.72 µs | 108.52 µs | 827.73 µs | 79,176,120 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Clip.RetainsAllPositionsAndSourceCoordinates` | 5.14 µs | 521.0 ns |
| `Clip.OffsetWindowAndExtremeExtents` | 3.82 µs | 410.0 ns |
| `Clip.RejectsInvalidWindowOrRow` | 13.56 µs | 491.0 ns |

</details>

### boxes_convert

[Benchmark](../../../modules/geo/benches/boxes_convert.cpp) · [Correctness tests](../../../modules/geo/tests/boxes_convert.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ConvertDetections/4096` | CPU | 22.78 µs | 674.2 ns | 22.77 µs | 179,845,987 |
| `ConvertDetections/65536` | CPU | 445.44 µs | 19.27 µs | 445.81 µs | 147,127,613 |

<details>
<summary>Debug scenarios (7)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Convert.AllSixDirectionsMatchKnownCoordinates` | 10.09 µs | 2.64 µs |
| `Convert.FractionalCoordinatesKeepTheirUnits` | 4.32 µs | 160.0 ns |
| `Convert.EmptyAndMismatchedBatches` | 9.76 µs | 441.0 ns |
| `Convert.PreservesInputAndGuardRows` | 23.126 ms | 549.11 µs |
| `Convert.RejectsInvalidRowsAndNonfiniteFields` | 42.72 µs | 1.75 µs |
| `Convert.DistinguishesOverflowAndCollapsedEdges` | 12.09 µs | 171.0 ns |
| `Convert.DirectCenterConversionPreservesSmallExtents` | 2.92 µs | 59.0 ns |

</details>

### boxes_measure

[Benchmark](../../../modules/geo/benches/boxes_measure.cpp) · [Correctness tests](../../../modules/geo/tests/boxes_measure.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `MeasureBoxes/64` | CPU | 643.3 ns | 108.7 ns | 643.2 ns | 99,488,944 |
| `MeasureBoxes/4096` | CPU | 37.68 µs | 3.12 µs | 37.67 µs | 108,715,548 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Measure.ExactFractionalSizesAndNegativeOrigin` | 4.40 µs | 240.0 ns |
| `Measure.DoesNotRequireRepresentableCorners` | 3.24 µs | 150.0 ns |
| `Measure.RejectsInvalidAndOutOfRangeMeasurements` | 16.20 µs | 481.0 ns |

</details>

### boxes_overlap

[Benchmark](../../../modules/geo/benches/boxes_overlap.cpp) · [Correctness tests](../../../modules/geo/tests/boxes_overlap.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ScoreProposals/4096` | CPU | 61.32 µs | 8.59 µs | 61.31 µs | 66,798,172 |
| `ScoreProposals/65536` | CPU | 997.71 µs | 144.60 µs | 997.91 µs | 65,686,704 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Overlap.IntersectionUnionAndIoU` | 4.67 µs | 281.0 ns |
| `Overlap.MatchesCellCountsForEveryRectangleOnThreeByThreeGrid` | 403.99 µs | 36.27 µs |
| `Overlap.AlignedAndOneToManyHaveIndependentLayouts` | 14.30 µs | 2.01 µs |
| `Overlap.DistinguishesIntermediateAndActualOverflow` | 9.15 µs | 180.0 ns |

</details>

### boxes_pairs

[Benchmark](../../../modules/geo/benches/boxes_pairs.cpp) · [Correctness tests](../../../modules/geo/tests/boxes_pairs.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `GatherOverlaps/4096` | CPU | 127.48 µs | 6.79 µs | 127.47 µs | 32,129,927 |
| `GatherOverlaps/65536` | CPU | 2.029 ms | 160.59 µs | 2.029 ms | 32,294,929 |

<details>
<summary>Debug scenarios (5)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Pairs.ReorderedAndRepeatedIndices` | 5.86 µs | 371.0 ns |
| `Pairs.ExplicitRectangularBlocksAndSlices` | 8.49 µs | 421.0 ns |
| `Pairs.EmptyAndIncorrectOutputSizes` | 9.38 µs | 410.0 ns |
| `Pairs.RejectsInvalidIndicesBeforeAccess` | 11.06 µs | 1.27 µs |
| `Pairs.SparseSelectionOnlyVisitsReferencedBoxes` | 2.343 ms | 68.33 µs |

</details>

### boxes_relations

[Benchmark](../../../modules/geo/benches/boxes_relations.cpp) · [Correctness tests](../../../modules/geo/tests/boxes_relations.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `FilterCenters/4096` | CPU | 28.29 µs | 2.68 µs | 28.29 µs | 144,772,600 |
| `FilterCenters/65536` | CPU | 494.54 µs | 25.91 µs | 494.54 µs | 132,520,047 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Relations.HalfOpenMembership` | 5.36 µs | 1.33 µs |
| `Relations.CornerEdgeAndGap` | 5.15 µs | 460.0 ns |
| `Relations.ContainmentAndPartialOverlap` | 3.82 µs | 501.0 ns |
| `Relations.RejectsInvalidGeometry` | 20.06 µs | 191.0 ns |

</details>

### boxes_scale

[Benchmark](../../../modules/geo/benches/boxes_scale.cpp) · [Correctness tests](../../../modules/geo/tests/boxes_scale.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `NormalizeBoxes/4096` | CPU | 35.99 µs | 1.78 µs | 35.99 µs | 113,800,827 |
| `NormalizeBoxes/65536` | CPU | 641.88 µs | 45.01 µs | 641.86 µs | 102,099,405 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Scale.NonSquareAllRepresentations` | 14.35 µs | 70.0 ns |
| `Scale.RejectsInvalidDimensionsAndLossOfExtent` | 36.78 µs | 6.87 µs |
| `Scale.RejectsOverlapBeforeWritingAndAcceptsAdjacentBuffers` | 17.73 µs | 360.0 ns |

</details>

### boxes_validate

[Benchmark](../../../modules/geo/benches/boxes_validate.cpp) · [Correctness tests](../../../modules/geo/tests/boxes_validate.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `CheckDetections/4096` | CPU | 12.56 µs | 1.13 µs | 12.56 µs | 326,010,173 |
| `CheckDetections/65536` | CPU | 201.41 µs | 2.56 µs | 201.39 µs | 325,391,058 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Validate.KeepsMalformedAndOutsideRowsDistinct` | 6.30 µs | 140.0 ns |
| `Validate.BoundsRespectEachRepresentationAndWindowOrigin` | 11.77 µs | 841.0 ns |
| `Validate.TinyPositiveExtentsAtAnExclusiveBoundaryAreOutside` | 3.11 µs | 291.0 ns |

</details>

### boxes_windows

[Benchmark](../../../modules/geo/benches/boxes_windows.cpp) · [Correctness tests](../../../modules/geo/tests/boxes_windows.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `TileVisibility/4096` | CPU | 32.21 µs | 4.14 µs | 32.20 µs | 127,178,390 |
| `TileVisibility/65536` | CPU | 738.98 µs | 157.26 µs | 738.97 µs | 88,684,629 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Windows.RetainsSourceSlotsAcrossDisjointCrops` | 9.12 µs | 891.0 ns |
| `Windows.SeparatesBoundaryFromHalfOpenMembership` | 2.77 µs | 50.0 ns |

</details>

### camera_lens

[Benchmark](../../../modules/geo/benches/camera_lens.cpp) · [Correctness tests](../../../modules/geo/tests/camera_lens.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `DistortBrownRays/4096` | CPU | 51.57 µs | 10.14 µs | 51.57 µs | 79,421,625 |
| `DistortBrownRays/65536` | CPU | 668.16 µs | 55.40 µs | 668.06 µs | 98,084,318 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Lens.BrownRadialAndTangentialControl` | 5.61 µs | 370.0 ns |
| `Lens.EquidistantAndPolynomialFisheye` | 15.88 µs | 221.0 ns |
| `Projection.ControlPointsResizeAndVisibility` | 22.40 µs | 71.0 ns |

</details>

### camera_stereo

[Benchmark](../../../modules/geo/benches/camera_stereo.cpp) · [Correctness tests](../../../modules/geo/tests/camera_stereo.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `DepthMillimeters/4096` | CPU | 23.10 µs | 1.30 µs | 23.11 µs | 177,310,437 |
| `DepthMillimeters/65536` | CPU | 361.31 µs | 17.90 µs | 361.29 µs | 181,384,564 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Depth.UnitScaleMissingAndDisparity` | 8.01 µs | 10.0 ns |
| `Depth.RetainsSparseInputRows` | 3.42 µs | 21.0 ns |
| `Stereo.KnownBaselineTriangulationAndResidual` | 13.48 µs | 61.0 ns |
| `Stereo.ObliqueBaselineAndRotatedRightCamera` | 5.19 µs | 80.0 ns |

</details>

### coords_distance

[Benchmark](../../../modules/geo/benches/coords_distance.cpp) · [Correctness tests](../../../modules/geo/tests/coords_distance.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `Measure3DOffsets/4096` | CPU | 44.09 µs | 538.2 ns | 44.08 µs | 92,906,015 |
| `Measure3DOffsets/65536` | CPU | 950.97 µs | 111.37 µs | 950.87 µs | 68,914,617 |

<details>
<summary>Debug scenarios (6)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Distance.KnownOffsetsInTwoAndThreeDimensions` | 3.44 µs | 1.0 ns |
| `Distance.AlignedMasksDistinguishMissingFromZero` | 5.77 µs | 10.0 ns |
| `Distance.SpatialAlignedAndReferenceRows` | 4.75 µs | 0.0 ns |
| `Distance.ExtremeFiniteNormsAndTrueOverflow` | 11.76 µs | 781.0 ns |
| `Distance.ValidatesBothSidesEvenAcrossGaps` | 24.21 µs | 51.0 ns |
| `Distance.MaskedSpatialRowsNeverEnterArithmetic` | 7.24 µs | 120.0 ns |

</details>

### coords_extrema

[Benchmark](../../../modules/geo/benches/coords_extrema.cpp) · [Correctness tests](../../../modules/geo/tests/coords_extrema.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `CloudExtrema/4096` | CPU | 16.37 µs | 1.79 µs | 16.37 µs | 250,194,635 |
| `CloudExtrema/65536` | CPU | 354.21 µs | 18.50 µs | 354.18 µs | 185,021,277 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Extrema.IndependentAxesRetainFirstOriginalIndices` | 4.07 µs | 50.0 ns |
| `Extrema.SpatialRangeStartsAfterGapAndAllowsFlatAxis` | 3.85 µs | 10.0 ns |
| `Extrema.EmptyAllMissingAndSingleton` | 3.26 µs | 20.0 ns |
| `Extrema.RejectsInvalidRowsAndMasks` | 15.55 µs | 60.0 ns |

</details>

### coords_nearest

[Benchmark](../../../modules/geo/benches/coords_nearest.cpp) · [Correctness tests](../../../modules/geo/tests/coords_nearest.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `NearestLandmark/4096` | CPU | 51.64 µs | 7.70 µs | 51.64 µs | 79,313,163 |
| `NearestLandmark/65536` | CPU | 748.72 µs | 142.19 µs | 748.66 µs | 87,530,638 |

<details>
<summary>Debug scenarios (7)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Nearest.SkipsMissingRowsAndKeepsFirstTie` | 4.20 µs | 50.0 ns |
| `Nearest.ZChangesWinnerAndDuplicatesKeepFirstIndex` | 4.11 µs | 30.0 ns |
| `Nearest.EmptyAndAllMissingHaveNoResult` | 2.90 µs | 0.0 ns |
| `Nearest.TinyAndHugeDistancesRemainDistinct` | 3.75 µs | 40.0 ns |
| `Nearest.RejectsInvalidRowsAfterExactMatch` | 16.05 µs | 21.0 ns |
| `Nearest.OverflowOnlyFailsWhenNoFiniteDistanceCanWin` | 7.36 µs | 20.0 ns |
| `Nearest.SlicedCandidatesPreserveGlobalIndexAcrossTies` | 5.76 µs | 90.0 ns |

</details>

### coords_permute

[Benchmark](../../../modules/geo/benches/coords_permute.cpp) · [Correctness tests](../../../modules/geo/tests/coords_permute.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ReverseLandmarks/4096` | CPU | 9.51 µs | 1.52 µs | 9.51 µs | 430,629,593 |
| `ReverseLandmarks/65536` | CPU | 213.95 µs | 49.90 µs | 213.93 µs | 306,313,611 |

<details>
<summary>Debug scenarios (5)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Permute.ThreeCycleCarriesMissingCoordinatesAndMask` | 13.64 µs | 100.0 ns |
| `Permute.SwappingLandmarksDoesNotReflectGeometry` | 4.51 µs | 61.0 ns |
| `Permute.RejectsDuplicatesAndOutOfRangeIndices` | 14.13 µs | 9.0 ns |
| `Permute.RequiresMatchingLengthsBeforeWriting` | 22.10 µs | 1.0 ns |
| `Permute.RejectsAliasingBeforeUsingMaskAsScratch` | 17.28 µs | 90.0 ns |

</details>

### coords_validate

[Benchmark](../../../modules/geo/benches/coords_validate.cpp) · [Correctness tests](../../../modules/geo/tests/coords_validate.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `CheckLandmarks/4096` | CPU | 2.68 µs | 237.9 ns | 2.68 µs | 1,528,757,145 |
| `CheckLandmarks/65536` | CPU | 47.48 µs | 1.98 µs | 47.47 µs | 1,380,352,035 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Validate.OriginMissingAndInvalidKeepTheirSlots` | 5.05 µs | 210.0 ns |
| `Validate.InspectsZAndAcceptsEmptyBatches` | 3.71 µs | 10.0 ns |
| `Validate.RejectsInvalidMaskAndOutputContracts` | 20.93 µs | 320.0 ns |
| `Validate.LargeBatchPreservesInputAndGuardRows` | 26.510 ms | 492.23 µs |

</details>

### coords_vector

[Benchmark](../../../modules/geo/benches/coords_vector.cpp) · [Correctness tests](../../../modules/geo/tests/coords_vector.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `DisplacementNorms/4096` | CPU | 68.35 µs | 8.01 µs | 68.35 µs | 59,926,380 |
| `DisplacementNorms/65536` | CPU | 1.194 ms | 186.69 µs | 1.193 ms | 54,907,012 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Vectors.PositionAndDisplacementHaveDistinctSemantics` | 7.63 µs | 190.0 ns |
| `Vectors.NormalizationHandlesExtremeScales` | 28.60 µs | 792.0 ns |
| `PresenceContract.RejectsInvalidFlagsAndIndices` | 10.44 µs | 471.0 ns |

</details>

### cuboids_shape

[Benchmark](../../../modules/geo/benches/cuboids_shape.cpp) · [Correctness tests](../../../modules/geo/tests/cuboids_shape.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `Volume3D/4096` | CPU | 43.09 µs | 7.54 µs | 43.08 µs | 95,048,849 |
| `Volume3D/65536` | CPU | 716.83 µs | 144.64 µs | 716.83 µs | 91,424,902 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Cuboid.FullExtentsBoundaryAndBatch` | 44.10 µs | 2.62 µs |
| `Cuboid.TiltChangesBothFootprintAndMembership` | 80.87 µs | 2.59 µs |
| `Cuboid.GeneralProjectionMatchesSumOfProjectedFaces` | 18.30 µs | 99.0 ns |

</details>

### cuboids_solid

[Benchmark](../../../modules/geo/benches/cuboids_solid.cpp) · [Correctness tests](../../../modules/geo/tests/cuboids_solid.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ClipHalfSolid/256` | CPU | 345.55 µs | 49.84 µs | 345.49 µs | 740,847 |
| `ClipHalfSolid/4096` | CPU | 4.551 ms | 476.72 µs | 4.551 ms | 900,078 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Solid.PlaneCapsAndContacts` | 52.00 µs | 141.0 ns |
| `Solid.AnalyticTiltAndCommonRigidMotion` | 180.54 µs | 611.0 ns |
| `Solid.ContactsContainmentAndScores` | 15.21 µs | 311.0 ns |
| `Solid.GeneralRotationsSymmetryAndIndependentSlices` | 45.515 ms | 465.85 µs |

</details>

### frames

[Benchmark](../../../modules/geo/benches/frames.cpp) · [Correctness tests](../../../modules/geo/tests/frames.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `BuildOrthonormalFrames/4096` | CPU | 420.22 µs | 22.95 µs | 420.17 µs | 9,747,275 |
| `BuildOrthonormalFrames/65536` | CPU | 7.087 ms | 429.27 µs | 7.087 ms | 9,247,485 |
| `TransformSensorBatch/262144/1` | CPU | 4.076 ms | 368.71 µs | 4.076 ms | 64,310,235 |
| `TransformSensorBatch/262144/100` | CPU | 4.902 ms | 150.45 µs | 4.903 ms | 53,475,392 |

<details>
<summary>Debug scenarios (5)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Rotation.OrthonormalColumnsAndHalfTurns` | 12.45 µs | 10.0 ns |
| `Pose.KnownLidarRigCameraChain` | 8.83 µs | 1.0 ns |
| `Pose.HandAndBatch` | 8.72 µs | 150.0 ns |
| `Pose.InterpolationRequiresComparableFramesAndTimes` | 7.89 µs | 10.0 ns |
| `Pose.DestinationScaleKeepsHandednessAndOverflowChecks` | 9.01 µs | 30.0 ns |

</details>

### grid

[Benchmark](../../../modules/geo/benches/grid.cpp) · [Correctness tests](../../../modules/geo/tests/grid.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `LocateVoxelBatch/4096` | CPU | 71.41 µs | 1.54 µs | 71.40 µs | 57,360,451 |
| `LocateVoxelBatch/65536` | CPU | 1.220 ms | 105.50 µs | 1.220 ms | 53,701,645 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Grid.HalfOpenBoundariesAndNegativeOrigin` | 8.15 µs | 190.0 ns |
| `Grid.RowMajorOrderAndLargeSparseIndices` | 13.68 µs | 110.0 ns |
| `Grid.OrientedSectionsPreservePhysicalSpacing` | 9.15 µs | 21.0 ns |

</details>

### maps

[Benchmark](../../../modules/geo/benches/maps.cpp) · [Correctness tests](../../../modules/geo/tests/maps.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `MapPixelCenters/4096` | CPU | 43.41 µs | 1.63 µs | 43.40 µs | 94,366,033 |
| `MapPixelCenters/65536` | CPU | 766.63 µs | 16.73 µs | 766.54 µs | 85,486,131 |

<details>
<summary>Debug scenarios (5)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Matrix.CompositionInApplicationOrderAndInverse` | 8.61 µs | 31.0 ns |
| `Matrix.HomogeneousSignAndBatch` | 12.26 µs | 181.0 ns |
| `Matrix.InvalidAndScaledInputs` | 15.65 µs | 150.0 ns |
| `Pixels.HalfPixelAndEdgeConventions` | 7.78 µs | 40.0 ns |
| `Pixels.ExactIntegerFitAndAsymmetricPadding` | 13.34 µs | 91.0 ns |

</details>

### mesh_query

[Benchmark](../../../modules/geo/benches/mesh_query.cpp) · [Correctness tests](../../../modules/geo/tests/mesh_query.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `CastSurfaceRays/4096` | CPU | 470.58 µs | 2.03 µs | 470.53 µs | 8,704,238 |
| `CastSurfaceRays/65536` | CPU | 7.765 ms | 264.31 µs | 7.765 ms | 8,439,958 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `SurfaceQuery.RayDistanceBoundaryAndMisses` | 15.33 µs | 561.0 ns |
| `SurfaceQuery.OrthogonalEdgeAndVertexProjections` | 12.43 µs | 470.0 ns |
| `SurfaceQuery.SpatialIndexKeepsFirstSourceFace` | 1.089 ms | 4.45 µs |

</details>

### mesh_surface

[Benchmark](../../../modules/geo/benches/mesh_surface.cpp) · [Correctness tests](../../../modules/geo/tests/mesh_surface.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `TriangleAreas/4096` | CPU | 123.38 µs | 4.83 µs | 123.36 µs | 33,198,989 |
| `TriangleAreas/65536` | CPU | 1.862 ms | 218.45 µs | 1.861 ms | 35,203,912 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Surface.PhysicalAreaAndWinding` | 13.62 µs | 251.0 ns |
| `Surface.InvalidIndexAndGeometry` | 27.51 µs | 782.0 ns |

</details>

### mesh_voxels

[Benchmark](../../../modules/geo/benches/mesh_voxels.cpp) · [Correctness tests](../../../modules/geo/tests/mesh_voxels.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `VoxelizeFaces/256` | CPU | 488.94 µs | 79.72 µs | 491.49 µs | 523,587 |
| `VoxelizeFaces/4096` | CPU | 7.180 ms | 373.66 µs | 7.208 ms | 570,488 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Voxels.ClosedCellsAndTriangleSeparation` | 61.02 µs | 221.0 ns |
| `Voxels.SparseOrientedGridRejectsWholeBlocks` | 30.81 µs | 170.0 ns |
| `Voxels.ObliquePlaneCutsOnlySevenCells` | 13.78 µs | 10.0 ns |

</details>

### obb_corners

[Benchmark](../../../modules/geo/benches/obb_corners.cpp) · [Correctness tests](../../../modules/geo/tests/obb_corners.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `OrientedCorners/4096` | CPU | 351.09 µs | 38.27 µs | 350.96 µs | 11,666,554 |
| `OrientedCorners/65536` | CPU | 5.793 ms | 816.00 µs | 5.793 ms | 11,313,712 |

<details>
<summary>Debug scenarios (6)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Corners.WidthFirstAndFourQuarterTurns` | 9.19 µs | 140.0 ns |
| `Corners.RotatedUnequalSidesMatchThreeFourFiveTriangle` | 3.65 µs | 20.0 ns |
| `Corners.AllCyclicOrdersAndBothWindingsRecoverTheSameBox` | 65.81 µs | 401.0 ns |
| `Corners.ExactRecognitionNeverRepairsOrFits` | 490.58 µs | 2.94 µs |
| `Corners.CheckRangeAndBatchContracts` | 19.63 µs | 1.18 µs |
| `Corners.LargeAnglesKeepTheRepresentedDirection` | 10.31 µs | 190.0 ns |

</details>

### obb_fit

[Benchmark](../../../modules/geo/benches/obb_fit.cpp) · [Correctness tests](../../../modules/geo/tests/obb_fit.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `FitPointCloud/4096` | CPU | 280.46 µs | 1.22 µs | 280.43 µs | 14,604,354 |
| `FitPointCloud/65536` | CPU | 4.496 ms | 104.23 µs | 4.496 ms | 14,576,179 |

<details>
<summary>Debug scenarios (5)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Fit.RotatedHullIgnoresRepeatedAndInteriorPoints` | 26.46 µs | 4.05 µs |
| `Fit.ExplicitlyLossyForConcavityHolesAndSeparatedParts` | 69.42 µs | 4.77 µs |
| `Fit.DegeneracyAndBadInputsHaveDistinctResults` | 38.49 µs | 1.31 µs |
| `Fit.LargeTranslationAndExponentRange` | 33.96 µs | 581.0 ns |
| `Fit.IndependentExhaustiveReferenceAndEnclosure` | 2.898 ms | 127.70 µs |

</details>

### obb_overlap

[Benchmark](../../../modules/geo/benches/obb_overlap.cpp) · [Correctness tests](../../../modules/geo/tests/obb_overlap.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `RotatedIoU/1024` | CPU | 681.69 µs | 48.70 µs | 681.64 µs | 1,502,147 |
| `RotatedIoU/16384` | CPU | 10.616 ms | 673.96 µs | 10.608 ms | 1,543,392 |

<details>
<summary>Debug scenarios (7)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Overlap.PerpendicularAndEquivalentRectangles` | 34.75 µs | 351.0 ns |
| `Overlap.RotatedSquaresAndFalseEnvelopeMatches` | 1.476 ms | 86.40 µs |
| `Overlap.OrderedBatchesAndReferenceReuse` | 73.16 µs | 1.35 µs |
| `Overlap.SparseSelectionAndCartesianBlocks` | 37.99 µs | 30.0 ns |
| `Overlap.TranslatedRotatedBoxesMatchAnalyticFormula` | 3.096 ms | 74.31 µs |
| `Overlap.TranslationCannotEraseDifferentWidths` | 68.58 µs | 902.0 ns |
| `Overlap.TiledScoresMatchGeneralPolygonOverlay` | 12.079 ms | 31.47 µs |

</details>

### obb_relations

[Benchmark](../../../modules/geo/benches/obb_relations.cpp) · [Correctness tests](../../../modules/geo/tests/obb_relations.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `OrientedEnvelopes/4096` | CPU | 390.54 µs | 58.55 µs | 390.52 µs | 10,487,936 |
| `OrientedEnvelopes/65536` | CPU | 5.608 ms | 498.97 µs | 5.608 ms | 11,687,131 |

<details>
<summary>Debug scenarios (5)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Relations.BoundsAndAreaUseDifferentAxes` | 33.16 µs | 109.0 ns |
| `Relations.MembershipExcludesEmptyPartsOfEnvelope` | 34.16 µs | 161.0 ns |
| `Relations.BatchedMembershipIncludesEdgesAndPreservesGuards` | 16.82 µs | 70.0 ns |
| `Relations.IntersectionCanHaveEightSides` | 175.22 µs | 80.0 ns |
| `Relations.CropReturnsActualPolygon` | 88.53 µs | 471.0 ns |

</details>

### obb_validate

[Benchmark](../../../modules/geo/benches/obb_validate.cpp) · [Correctness tests](../../../modules/geo/tests/obb_validate.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `CheckOrientedBoxes/4096` | CPU | 12.48 µs | 1.03 µs | 12.48 µs | 328,135,963 |
| `CheckOrientedBoxes/65536` | CPU | 253.74 µs | 52.02 µs | 253.71 µs | 258,276,246 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Validate.PerRowDiagnosticsPreserveOrder` | 13.57 µs | 20.0 ns |
| `Validate.AngleWrapAndSideSwap` | 4.22 µs | 40.0 ns |
| `Validate.SquaresAndNearlyEqualSidesHaveDifferentPeriods` | 5.99 µs | 201.0 ns |
| `Validate.BatchesProtectSourcesAndGuardSlots` | 11.03 µs | 59.0 ns |

</details>

### paths_clip

[Benchmark](../../../modules/geo/benches/paths_clip.cpp) · [Correctness tests](../../../modules/geo/tests/paths_clip.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ClipPolyline/4096` | CPU | 544.27 µs | 39.27 µs | 547.86 µs | 7,525,628 |
| `ClipPolyline/65536` | CPU | 9.198 ms | 535.71 µs | 9.197 ms | 7,125,076 |

<details>
<summary>Debug scenarios (6)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Clip.ExcursionSplitsPiecesWithOriginalParameters` | 7.96 µs | 361.0 ns |
| `Clip.TangencyRepeatsAndFaceContact` | 5.94 µs | 220.0 ns |
| `Clip.SpatialSlabAndSingletonAcrossGap` | 6.20 µs | 631.0 ns |
| `Clip.BoundsSizesAndEmptyPaths` | 13.54 µs | 1.02 µs |
| `Clip.InterpolatedCutsStayExactlyOnTheirDefiningFaces` | 942.71 µs | 67.03 µs |
| `Clip.NonDyadicCornerContactIsOneExactPosition` | 4.60 µs | 480.0 ns |

</details>

### paths_distance

[Benchmark](../../../modules/geo/benches/paths_distance.cpp) · [Correctness tests](../../../modules/geo/tests/paths_distance.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `SkewEdges/4096` | CPU | 3.186 ms | 414.60 µs | 3.186 ms | 1,285,697 |
| `SkewEdges/65536` | CPU | 47.460 ms | 3.929 ms | 47.475 ms | 1,380,859 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Distance.SkewInteriorAndBoundaryMinima` | 15.68 µs | 541.0 ns |
| `Distance.ParallelTiesAndReversedOverlap` | 29.67 µs | 3.48 µs |
| `Distance.PointSegmentsAndBatchErrors` | 29.27 µs | 3.20 µs |
| `Distance.SpatialAlignedQueriesUseAllCoordinates` | 37.98 µs | 5.89 µs |

</details>

### paths_intersect

[Benchmark](../../../modules/geo/benches/paths_intersect.cpp) · [Correctness tests](../../../modules/geo/tests/paths_intersect.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `IntersectEdges/4096` | CPU | 5.758 ms | 390.19 µs | 5.759 ms | 711,300 |
| `IntersectEdges/65536` | CPU | 107.174 ms | 10.384 ms | 107.185 ms | 611,490 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Intersect.ReversedOverlapAndEndpointContact` | 38.80 µs | 661.0 ns |
| `Intersect.ProperCrossingAndSpatialSkew` | 32.57 µs | 1.43 µs |
| `Intersect.PointSegmentsAndAlignedRows` | 35.23 µs | 1.92 µs |
| `Intersect.NearCancellationPreservesCrossing` | 17.64 µs | 160.0 ns |

</details>

### paths_length

[Benchmark](../../../modules/geo/benches/paths_length.cpp) · [Correctness tests](../../../modules/geo/tests/paths_length.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `PolylineLength/4096` | CPU | 51.46 µs | 4.75 µs | 51.45 µs | 79,596,176 |
| `PolylineLength/65536` | CPU | 784.55 µs | 149.74 µs | 785.49 µs | 83,533,289 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Length.GapsRestartPrefixesWithoutJoiningRuns` | 16.79 µs | 731.0 ns |
| `Length.SpatialOpenPathAndEmptyCases` | 8.34 µs | 80.0 ns |
| `Length.ShortEdgesSurviveAndOverflowIsExplicit` | 8.22 µs | 281.0 ns |
| `Length.LargeBatchPreservesSourceAndPrefixGuards` | 30.498 ms | 26.85 µs |

</details>

### paths_membership

[Benchmark](../../../modules/geo/benches/paths_membership.cpp) · [Correctness tests](../../../modules/geo/tests/paths_membership.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `EdgeMembership/4096` | CPU | 610.64 µs | 36.58 µs | 610.57 µs | 6,707,701 |
| `EdgeMembership/65536` | CPU | 10.252 ms | 596.18 µs | 10.252 ms | 6,392,682 |

<details>
<summary>Debug scenarios (1)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Membership.EndpointsAndPointSegments` | 14.73 µs | 561.0 ns |

</details>

### paths_nearest

[Benchmark](../../../modules/geo/benches/paths_nearest.cpp) · [Correctness tests](../../../modules/geo/tests/paths_nearest.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `NearestPathPoint/4096` | CPU | 355.36 µs | 45.75 µs | 355.35 µs | 11,526,501 |
| `NearestPathPoint/65536` | CPU | 5.806 ms | 787.43 µs | 5.808 ms | 11,288,071 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Nearest.EdgeProjectionAndJointTie` | 8.79 µs | 391.0 ns |
| `Nearest.GapCannotBecomeAnEdge` | 4.70 µs | 130.0 ns |
| `Nearest.RepeatedEndpointsAndInvalidTail` | 23.46 µs | 973.0 ns |

</details>

### paths_project

[Benchmark](../../../modules/geo/benches/paths_project.cpp) · [Correctness tests](../../../modules/geo/tests/paths_project.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ProjectPoints/4096` | CPU | 448.07 µs | 40.11 µs | 448.05 µs | 9,141,450 |
| `ProjectPoints/65536` | CPU | 6.945 ms | 756.82 µs | 6.945 ms | 9,436,277 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Project.SupportingLineAndSegmentHaveDifferentDomains` | 5.16 µs | 19.0 ns |
| `Project.SpatialAxisAndPointSegment` | 12.30 µs | 51.0 ns |
| `Project.ScaledDotProductsAndAlignedBatches` | 13.66 µs | 10.0 ns |

</details>

### paths_simplify

[Benchmark](../../../modules/geo/benches/paths_simplify.cpp) · [Correctness tests](../../../modules/geo/tests/paths_simplify.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `SimplifyPath/4096` | CPU | 220.59 µs | 1.94 µs | 220.73 µs | 18,568,168 |
| `SimplifyPath/65536` | CPU | 3.542 ms | 446.27 µs | 3.542 ms | 18,504,235 |

<details>
<summary>Debug scenarios (5)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Simplify.StrictToleranceAndFirstFarthestTie` | 9.77 µs | 170.0 ns |
| `Simplify.BacktrackingAndCoincidentEndpoints` | 7.26 µs | 300.0 ns |
| `Simplify.GapsAndSpatialDeviationsKeepSourceIndices` | 6.76 µs | 530.0 ns |
| `Simplify.EveryRemovedVertexRespectsItsOwnChord` | 16.80 µs | 480.0 ns |
| `Simplify.RejectsInvalidWorkspaceAndTolerance` | 29.67 µs | 3.23 µs |

</details>

### polys_boolean

[Benchmark](../../../modules/geo/benches/polys_boolean.cpp) · [Correctness tests](../../../modules/geo/tests/polys_boolean.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `SubtractHoles/256` | CPU | 6.193 ms | 390.48 µs | 6.193 ms | 41,337 |
| `SubtractHoles/4096` | CPU | 102.518 ms | 2.340 ms | 102.519 ms | 39,954 |

<details>
<summary>Debug scenarios (6)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Boolean.DifferenceCreatesHolesAndSeparatedParts` | 155.33 µs | 2.25 µs |
| `Boolean.TouchingEdgesAndPointsHaveNoSharedArea` | 202.31 µs | 862.0 ns |
| `Boolean.FractionalIntersectionPreservesSubpixelVertices` | 105.17 µs | 781.0 ns |
| `Boolean.EmptyOperandsAndMalformedShapes` | 110.65 µs | 300.0 ns |
| `Boolean.ClipSplitsConcaveRegionAndOpensHole` | 215.65 µs | 310.0 ns |
| `Boolean.IndependentCellMasksCheckAllFourOperations` | 786.27 µs | 1.03 µs |

</details>

### polys_contains

[Benchmark](../../../modules/geo/benches/polys_contains.cpp) · [Correctness tests](../../../modules/geo/tests/polys_contains.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `TestRegionWithHole/1024` | CPU | 5.464 ms | 93.62 µs | 5.465 ms | 187,394 |
| `TestRegionWithHole/16384` | CPU | 83.533 ms | 7.014 ms | 83.551 ms | 196,137 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Contains.OuterAndInnerBoundariesHaveExplicitSemantics` | 97.59 µs | 60.0 ns |
| `Contains.BatchKeepsGuardsAndRejectsBadQueries` | 44.57 µs | 361.0 ns |
| `Contains.PolygonCoverageChecksEdgesAndHoles` | 125.85 µs | 771.0 ns |
| `Contains.IslandInsideAHoleIsFilled` | 42.58 µs | 432.0 ns |

</details>

### polys_measure

[Benchmark](../../../modules/geo/benches/polys_measure.cpp) · [Correctness tests](../../../modules/geo/tests/polys_measure.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `RegionMoments/1024` | CPU | 4.028 ms | 525.70 µs | 4.028 ms | 254,211 |
| `RegionMoments/16384` | CPU | 68.917 ms | 4.945 ms | 68.934 ms | 237,734 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Measure.OffCenterHoleSubtractsAreaAndAddsPerimeter` | 40.92 µs | 30.0 ns |
| `Measure.DisconnectedCentroidIsAreaWeighted` | 14.97 µs | 1.0 ns |
| `Measure.EmptyAndUnrepresentableRegions` | 32.57 µs | 50.0 ns |
| `Measure.LargeOffsetPreservesFractionalCentroid` | 9.66 µs | 10.0 ns |

</details>

### polys_minimum

[Benchmark](../../../modules/geo/benches/polys_minimum.cpp) · [Correctness tests](../../../modules/geo/tests/polys_minimum.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `EncloseCloud/4096` | CPU | 318.07 µs | 35.52 µs | 318.05 µs | 12,877,758 |
| `EncloseCloud/65536` | CPU | 4.902 ms | 436.48 µs | 4.902 ms | 13,368,255 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Minimum.DiamondAndDegeneracies` | 34.82 µs | 250.0 ns |
| `Minimum.AllComponentsContribute` | 26.92 µs | 331.0 ns |

</details>

### polys_overlap

[Benchmark](../../../modules/geo/benches/polys_overlap.cpp) · [Correctness tests](../../../modules/geo/tests/polys_overlap.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `RegionIoU/256` | CPU | 10.938 ms | 915.96 µs | 10.944 ms | 23,404 |
| `RegionIoU/4096` | CPU | 163.875 ms | 8.197 ms | 165.528 ms | 24,995 |

<details>
<summary>Debug scenarios (6)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Overlap.EqualSubpixelRegionsHaveUnitScoreWithoutSnappingNearMatches` | 91.32 µs | 742.0 ns |
| `Overlap.AreasAndScoresAreSymmetric` | 141.23 µs | 521.0 ns |
| `Overlap.HolesAndDisconnectedComponents` | 153.17 µs | 240.0 ns |
| `Overlap.ZeroUnionIsUndefinedAndBadGeometryStillFails` | 41.55 µs | 211.0 ns |
| `Overlap.AlignedAndReferenceBatchesKeepOrderAndGuards` | 217.47 µs | 2.24 µs |
| `Overlap.ManyCandidatesMatchIndependentRectangleFormula` | 4.466 ms | 12.88 µs |

</details>

### polys_ring

[Benchmark](../../../modules/geo/benches/polys_ring.cpp) · [Correctness tests](../../../modules/geo/tests/polys_ring.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ContourWinding/4096` | CPU | 8.049 ms | 605.30 µs | 8.048 ms | 508,888 |
| `ContourWinding/65536` | CPU | 125.344 ms | 4.993 ms | 125.410 ms | 522,849 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Ring.OpenAndExplicitClosureHaveTheSameArea` | 51.65 µs | 201.0 ns |
| `Ring.ConcavityAndLargeCoordinateOffsets` | 19.24 µs | 201.0 ns |
| `Ring.DegenerateAndNonfiniteInput` | 24.73 µs | 20.0 ns |

</details>

### polys_validate

[Benchmark](../../../modules/geo/benches/polys_validate.cpp) · [Correctness tests](../../../modules/geo/tests/polys_validate.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `CheckHoleTopology/256` | CPU | 849.97 µs | 34.70 µs | 849.91 µs | 301,186 |
| `CheckHoleTopology/4096` | CPU | 14.592 ms | 1.174 ms | 14.592 ms | 280,706 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Validate.RingRolesAreExplicitAndInputIsPreserved` | 22.45 µs | 351.0 ns |
| `Validate.StructuralFailuresAreDistinct` | 6.97 µs | 160.0 ns |
| `Validate.SelfIntersectionHasDiagnosticAndNoImplicitRepair` | 39.34 µs | 1.00 µs |
| `Validate.RejectsInvalidHoleAndComponentRelationships` | 86.85 µs | 1.62 µs |

</details>

### pred

[Benchmark](../../../modules/geo/benches/pred.cpp) · [Correctness tests](../../../modules/geo/tests/pred.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `NearCollinearSigns/4096` | CPU | 941.68 µs | 46.19 µs | 941.65 µs | 4,349,684 |
| `NearCollinearSigns/65536` | CPU | 15.650 ms | 1.038 ms | 15.651 ms | 4,187,496 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Predicates.ExactSignsAcrossExponentRange` | 1.035 ms | 5.81 µs |
| `Predicates.IntegerReference` | 85.69 µs | 631.0 ns |
| `Predicates.AlignedOutputsAndGuards` | 17.71 µs | 20.0 ns |
| `Signs.DegenerateAndSignedVolumes` | 18.67 µs | 1.15 µs |

</details>

### warp_path

[Benchmark](../../../modules/geo/benches/warp_path.cpp) · [Correctness tests](../../../modules/geo/tests/warp_path.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ClipProjectivePath/4096` | CPU | 1.374 ms | 166.06 µs | 1.373 ms | 2,981,940 |
| `ClipProjectivePath/65536` | CPU | 21.096 ms | 3.977 ms | 21.096 ms | 3,106,562 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `WarpPath.ProjectiveClippingUsesSourceParameters` | 7.17 µs | 171.0 ns |
| `WarpPath.GapsSeparateRunsWithoutConnectingAcrossInfinity` | 13.61 µs | 20.0 ns |

</details>

### warp_region

[Benchmark](../../../modules/geo/benches/warp_region.cpp) · [Correctness tests](../../../modules/geo/tests/warp_region.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ShearRegions/4096` | CPU | 504.56 µs | 46.98 µs | 505.09 µs | 8,117,945 |
| `ShearRegions/65536` | CPU | 7.876 ms | 279.06 µs | 7.875 ms | 8,321,063 |

<details>
<summary>Debug scenarios (5)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `WarpRegion.ShearNeedsTheFullQuadrilateral` | 76.33 µs | 4.45 µs |
| `WarpRegion.TwelveObjectsKeepTheirSourceIndices` | 51.91 µs | 1.02 µs |
| `WarpRegion.OrientedBoxesAndQuarterTurns` | 97.33 µs | 3.85 µs |
| `WarpRegion.ReflectionKeepsHoleRolesAndObjectSlots` | 156.26 µs | 731.0 ns |
| `WarpRegion.HorizonCheckedPerConnectedComponent` | 50.41 µs | 471.0 ns |

</details>

### warp_spatial

[Benchmark](../../../modules/geo/benches/warp_spatial.cpp) · [Correctness tests](../../../modules/geo/tests/warp_spatial.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `TransformCuboids/4096` | CPU | 1.087 ms | 146.14 µs | 1.093 ms | 3,769,677 |
| `TransformCuboids/65536` | CPU | 18.917 ms | 1.471 ms | 18.916 ms | 3,464,385 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `WarpSpatial.ReflectedMillimetersPreserveAllEightPhysicalCorners` | 20.34 µs | 721.0 ns |
| `WarpSpatial.SegmentTranslationAndScale` | 2.56 µs | 70.0 ns |

</details>

[All reports](../README.md) · [Reproduce locally](../../../benches/README.md)

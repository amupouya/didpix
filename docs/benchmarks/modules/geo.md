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
| `ClipDetections/4096` | CPU | 51.21 µs | 1.23 µs | 51.29 µs | 79,988,937 |
| `ClipDetections/65536` | CPU | 1.001 ms | 50.39 µs | 1.002 ms | 65,483,051 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Clip.RetainsAllPositionsAndSourceCoordinates` | 5.10 µs | 31.0 ns |
| `Clip.OffsetWindowAndExtremeExtents` | 4.00 µs | 101.0 ns |
| `Clip.RejectsInvalidWindowOrRow` | 12.24 µs | 150.0 ns |

</details>

### boxes_convert

[Benchmark](../../../modules/geo/benches/boxes_convert.cpp) · [Correctness tests](../../../modules/geo/tests/boxes_convert.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ConvertDetections/4096` | CPU | 26.19 µs | 114.1 ns | 26.19 µs | 156,406,503 |
| `ConvertDetections/65536` | CPU | 562.59 µs | 14.77 µs | 562.59 µs | 116,489,385 |

<details>
<summary>Debug scenarios (7)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Convert.AllSixDirectionsMatchKnownCoordinates` | 10.36 µs | 130.0 ns |
| `Convert.FractionalCoordinatesKeepTheirUnits` | 3.69 µs | 101.0 ns |
| `Convert.EmptyAndMismatchedBatches` | 10.09 µs | 612.0 ns |
| `Convert.PreservesInputAndGuardRows` | 35.092 ms | 429.77 µs |
| `Convert.RejectsInvalidRowsAndNonfiniteFields` | 56.48 µs | 1.74 µs |
| `Convert.DistinguishesOverflowAndCollapsedEdges` | 17.23 µs | 310.0 ns |
| `Convert.DirectCenterConversionPreservesSmallExtents` | 3.75 µs | 191.0 ns |

</details>

### boxes_measure

[Benchmark](../../../modules/geo/benches/boxes_measure.cpp) · [Correctness tests](../../../modules/geo/tests/boxes_measure.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `MeasureBoxes/64` | CPU | 880.6 ns | 55.0 ns | 881.4 ns | 72,679,353 |
| `MeasureBoxes/4096` | CPU | 56.91 µs | 1.83 µs | 56.89 µs | 71,979,165 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Measure.ExactFractionalSizesAndNegativeOrigin` | 6.06 µs | 40.0 ns |
| `Measure.DoesNotRequireRepresentableCorners` | 4.55 µs | 39.0 ns |
| `Measure.RejectsInvalidAndOutOfRangeMeasurements` | 22.73 µs | 710.0 ns |

</details>

### boxes_overlap

[Benchmark](../../../modules/geo/benches/boxes_overlap.cpp) · [Correctness tests](../../../modules/geo/tests/boxes_overlap.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ScoreProposals/4096` | CPU | 82.27 µs | 2.25 µs | 82.26 µs | 49,788,321 |
| `ScoreProposals/65536` | CPU | 1.335 ms | 62.63 µs | 1.335 ms | 49,096,965 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Overlap.IntersectionUnionAndIoU` | 5.72 µs | 110.0 ns |
| `Overlap.MatchesCellCountsForEveryRectangleOnThreeByThreeGrid` | 660.65 µs | 9.69 µs |
| `Overlap.AlignedAndOneToManyHaveIndependentLayouts` | 19.37 µs | 2.07 µs |
| `Overlap.DistinguishesIntermediateAndActualOverflow` | 14.04 µs | 1.36 µs |

</details>

### boxes_pairs

[Benchmark](../../../modules/geo/benches/boxes_pairs.cpp) · [Correctness tests](../../../modules/geo/tests/boxes_pairs.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `GatherOverlaps/4096` | CPU | 163.02 µs | 8.64 µs | 163.00 µs | 25,126,384 |
| `GatherOverlaps/65536` | CPU | 2.521 ms | 21.20 µs | 2.521 ms | 25,994,254 |

<details>
<summary>Debug scenarios (5)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Pairs.ReorderedAndRepeatedIndices` | 7.92 µs | 681.0 ns |
| `Pairs.ExplicitRectangularBlocksAndSlices` | 13.74 µs | 230.0 ns |
| `Pairs.EmptyAndIncorrectOutputSizes` | 14.40 µs | 512.0 ns |
| `Pairs.RejectsInvalidIndicesBeforeAccess` | 13.91 µs | 1.61 µs |
| `Pairs.SparseSelectionOnlyVisitsReferencedBoxes` | 2.738 ms | 48.62 µs |

</details>

### boxes_relations

[Benchmark](../../../modules/geo/benches/boxes_relations.cpp) · [Correctness tests](../../../modules/geo/tests/boxes_relations.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `FilterCenters/4096` | CPU | 36.69 µs | 2.03 µs | 36.68 µs | 111,650,098 |
| `FilterCenters/65536` | CPU | 641.62 µs | 32.30 µs | 641.60 µs | 102,141,136 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Relations.HalfOpenMembership` | 6.96 µs | 632.0 ns |
| `Relations.CornerEdgeAndGap` | 6.01 µs | 190.0 ns |
| `Relations.ContainmentAndPartialOverlap` | 4.66 µs | 31.0 ns |
| `Relations.RejectsInvalidGeometry` | 25.05 µs | 952.0 ns |

</details>

### boxes_scale

[Benchmark](../../../modules/geo/benches/boxes_scale.cpp) · [Correctness tests](../../../modules/geo/tests/boxes_scale.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `NormalizeBoxes/4096` | CPU | 41.04 µs | 3.49 µs | 41.04 µs | 99,800,581 |
| `NormalizeBoxes/65536` | CPU | 631.92 µs | 73.92 µs | 631.95 µs | 103,709,469 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Scale.NonSquareAllRepresentations` | 12.87 µs | 321.0 ns |
| `Scale.RejectsInvalidDimensionsAndLossOfExtent` | 47.43 µs | 4.57 µs |
| `Scale.RejectsOverlapBeforeWritingAndAcceptsAdjacentBuffers` | 26.38 µs | 591.0 ns |

</details>

### boxes_validate

[Benchmark](../../../modules/geo/benches/boxes_validate.cpp) · [Correctness tests](../../../modules/geo/tests/boxes_validate.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `CheckDetections/4096` | CPU | 16.71 µs | 656.4 ns | 16.71 µs | 245,160,424 |
| `CheckDetections/65536` | CPU | 279.53 µs | 5.72 µs | 279.84 µs | 234,453,756 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Validate.KeepsMalformedAndOutsideRowsDistinct` | 8.09 µs | 511.0 ns |
| `Validate.BoundsRespectEachRepresentationAndWindowOrigin` | 17.26 µs | 591.0 ns |
| `Validate.TinyPositiveExtentsAtAnExclusiveBoundaryAreOutside` | 4.40 µs | 510.0 ns |

</details>

### boxes_windows

[Benchmark](../../../modules/geo/benches/boxes_windows.cpp) · [Correctness tests](../../../modules/geo/tests/boxes_windows.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `TileVisibility/4096` | CPU | 39.35 µs | 649.8 ns | 39.35 µs | 104,085,759 |
| `TileVisibility/65536` | CPU | 777.47 µs | 12.15 µs | 777.37 µs | 84,294,243 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Windows.RetainsSourceSlotsAcrossDisjointCrops` | 11.15 µs | 50.0 ns |
| `Windows.SeparatesBoundaryFromHalfOpenMembership` | 4.10 µs | 90.0 ns |

</details>

### camera_lens

[Benchmark](../../../modules/geo/benches/camera_lens.cpp) · [Correctness tests](../../../modules/geo/tests/camera_lens.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `DistortBrownRays/4096` | CPU | 56.10 µs | 1.41 µs | 56.10 µs | 73,006,910 |
| `DistortBrownRays/65536` | CPU | 911.06 µs | 33.03 µs | 910.99 µs | 71,933,654 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Lens.BrownRadialAndTangentialControl` | 7.93 µs | 130.0 ns |
| `Lens.EquidistantAndPolynomialFisheye` | 24.63 µs | 310.0 ns |
| `Projection.ControlPointsResizeAndVisibility` | 35.11 µs | 20.0 ns |

</details>

### camera_stereo

[Benchmark](../../../modules/geo/benches/camera_stereo.cpp) · [Correctness tests](../../../modules/geo/tests/camera_stereo.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `DepthMillimeters/4096` | CPU | 27.10 µs | 449.1 ns | 27.10 µs | 151,125,344 |
| `DepthMillimeters/65536` | CPU | 430.66 µs | 24.68 µs | 430.63 µs | 152,176,377 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Depth.UnitScaleMissingAndDisparity` | 11.96 µs | 311.0 ns |
| `Depth.RetainsSparseInputRows` | 4.62 µs | 31.0 ns |
| `Stereo.KnownBaselineTriangulationAndResidual` | 19.89 µs | 61.0 ns |
| `Stereo.ObliqueBaselineAndRotatedRightCamera` | 7.34 µs | 10.0 ns |

</details>

### coords_distance

[Benchmark](../../../modules/geo/benches/coords_distance.cpp) · [Correctness tests](../../../modules/geo/tests/coords_distance.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `Measure3DOffsets/4096` | CPU | 66.32 µs | 3.09 µs | 66.32 µs | 61,756,719 |
| `Measure3DOffsets/65536` | CPU | 1.075 ms | 37.32 µs | 1.075 ms | 60,958,550 |

<details>
<summary>Debug scenarios (6)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Distance.KnownOffsetsInTwoAndThreeDimensions` | 4.36 µs | 11.0 ns |
| `Distance.AlignedMasksDistinguishMissingFromZero` | 7.48 µs | 141.0 ns |
| `Distance.SpatialAlignedAndReferenceRows` | 6.54 µs | 39.0 ns |
| `Distance.ExtremeFiniteNormsAndTrueOverflow` | 15.46 µs | 151.0 ns |
| `Distance.ValidatesBothSidesEvenAcrossGaps` | 30.98 µs | 350.0 ns |
| `Distance.MaskedSpatialRowsNeverEnterArithmetic` | 9.29 µs | 310.0 ns |

</details>

### coords_extrema

[Benchmark](../../../modules/geo/benches/coords_extrema.cpp) · [Correctness tests](../../../modules/geo/tests/coords_extrema.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `CloudExtrema/4096` | CPU | 23.61 µs | 561.7 ns | 23.60 µs | 173,507,292 |
| `CloudExtrema/65536` | CPU | 379.15 µs | 13.48 µs | 379.11 µs | 172,850,421 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Extrema.IndependentAxesRetainFirstOriginalIndices` | 5.30 µs | 351.0 ns |
| `Extrema.SpatialRangeStartsAfterGapAndAllowsFlatAxis` | 4.94 µs | 150.0 ns |
| `Extrema.EmptyAllMissingAndSingleton` | 4.63 µs | 721.0 ns |
| `Extrema.RejectsInvalidRowsAndMasks` | 20.18 µs | 751.0 ns |

</details>

### coords_nearest

[Benchmark](../../../modules/geo/benches/coords_nearest.cpp) · [Correctness tests](../../../modules/geo/tests/coords_nearest.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `NearestLandmark/4096` | CPU | 60.33 µs | 475.5 ns | 60.33 µs | 67,887,756 |
| `NearestLandmark/65536` | CPU | 969.29 µs | 23.87 µs | 969.25 µs | 67,612,052 |

<details>
<summary>Debug scenarios (7)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Nearest.SkipsMissingRowsAndKeepsFirstTie` | 5.87 µs | 460.0 ns |
| `Nearest.ZChangesWinnerAndDuplicatesKeepFirstIndex` | 5.28 µs | 21.0 ns |
| `Nearest.EmptyAndAllMissingHaveNoResult` | 3.54 µs | 141.0 ns |
| `Nearest.TinyAndHugeDistancesRemainDistinct` | 4.85 µs | 90.0 ns |
| `Nearest.RejectsInvalidRowsAfterExactMatch` | 20.24 µs | 431.0 ns |
| `Nearest.OverflowOnlyFailsWhenNoFiniteDistanceCanWin` | 9.23 µs | 280.0 ns |
| `Nearest.SlicedCandidatesPreserveGlobalIndexAcrossTies` | 7.33 µs | 231.0 ns |

</details>

### coords_permute

[Benchmark](../../../modules/geo/benches/coords_permute.cpp) · [Correctness tests](../../../modules/geo/tests/coords_permute.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ReverseLandmarks/4096` | CPU | 12.47 µs | 755.6 ns | 12.46 µs | 328,576,290 |
| `ReverseLandmarks/65536` | CPU | 225.21 µs | 14.68 µs | 225.20 µs | 290,999,370 |

<details>
<summary>Debug scenarios (5)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Permute.ThreeCycleCarriesMissingCoordinatesAndMask` | 16.77 µs | 671.0 ns |
| `Permute.SwappingLandmarksDoesNotReflectGeometry` | 5.45 µs | 50.0 ns |
| `Permute.RejectsDuplicatesAndOutOfRangeIndices` | 18.23 µs | 411.0 ns |
| `Permute.RequiresMatchingLengthsBeforeWriting` | 28.07 µs | 251.0 ns |
| `Permute.RejectsAliasingBeforeUsingMaskAsScratch` | 21.68 µs | 190.0 ns |

</details>

### coords_validate

[Benchmark](../../../modules/geo/benches/coords_validate.cpp) · [Correctness tests](../../../modules/geo/tests/coords_validate.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `CheckLandmarks/4096` | CPU | 3.77 µs | 87.3 ns | 3.78 µs | 1,085,673,149 |
| `CheckLandmarks/65536` | CPU | 60.09 µs | 947.1 ns | 60.13 µs | 1,090,719,844 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Validate.OriginMissingAndInvalidKeepTheirSlots` | 6.39 µs | 150.0 ns |
| `Validate.InspectsZAndAcceptsEmptyBatches` | 4.54 µs | 160.0 ns |
| `Validate.RejectsInvalidMaskAndOutputContracts` | 27.99 µs | 2.24 µs |
| `Validate.LargeBatchPreservesInputAndGuardRows` | 34.197 ms | 252.58 µs |

</details>

### coords_vector

[Benchmark](../../../modules/geo/benches/coords_vector.cpp) · [Correctness tests](../../../modules/geo/tests/coords_vector.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `DisplacementNorms/4096` | CPU | 87.82 µs | 3.12 µs | 87.80 µs | 46,638,948 |
| `DisplacementNorms/65536` | CPU | 1.405 ms | 14.20 µs | 1.405 ms | 46,647,842 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Vectors.PositionAndDisplacementHaveDistinctSemantics` | 8.48 µs | 70.0 ns |
| `Vectors.NormalizationHandlesExtremeScales` | 36.10 µs | 271.0 ns |
| `PresenceContract.RejectsInvalidFlagsAndIndices` | 13.29 µs | 481.0 ns |

</details>

### cuboids_shape

[Benchmark](../../../modules/geo/benches/cuboids_shape.cpp) · [Correctness tests](../../../modules/geo/tests/cuboids_shape.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `Volume3D/4096` | CPU | 57.53 µs | 1.14 µs | 57.52 µs | 71,202,574 |
| `Volume3D/65536` | CPU | 941.48 µs | 15.21 µs | 941.49 µs | 69,609,592 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Cuboid.FullExtentsBoundaryAndBatch` | 41.65 µs | 1.16 µs |
| `Cuboid.TiltChangesBothFootprintAndMembership` | 84.19 µs | 1.04 µs |
| `Cuboid.GeneralProjectionMatchesSumOfProjectedFaces` | 21.12 µs | 40.0 ns |

</details>

### cuboids_solid

[Benchmark](../../../modules/geo/benches/cuboids_solid.cpp) · [Correctness tests](../../../modules/geo/tests/cuboids_solid.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ClipHalfSolid/256` | CPU | 390.37 µs | 7.69 µs | 390.36 µs | 655,792 |
| `ClipHalfSolid/4096` | CPU | 6.302 ms | 211.60 µs | 6.302 ms | 649,935 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Solid.PlaneCapsAndContacts` | 56.24 µs | 80.0 ns |
| `Solid.AnalyticTiltAndCommonRigidMotion` | 194.83 µs | 761.0 ns |
| `Solid.ContactsContainmentAndScores` | 16.39 µs | 20.0 ns |
| `Solid.GeneralRotationsSymmetryAndIndependentSlices` | 55.541 ms | 122.48 µs |

</details>

### frames

[Benchmark](../../../modules/geo/benches/frames.cpp) · [Correctness tests](../../../modules/geo/tests/frames.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `BuildOrthonormalFrames/4096` | CPU | 552.04 µs | 10.30 µs | 551.99 µs | 7,419,699 |
| `BuildOrthonormalFrames/65536` | CPU | 8.896 ms | 206.83 µs | 8.896 ms | 7,366,504 |
| `TransformSensorBatch/262144/1` | CPU | 5.197 ms | 276.14 µs | 5.197 ms | 50,442,961 |
| `TransformSensorBatch/262144/100` | CPU | 5.589 ms | 133.93 µs | 5.588 ms | 46,906,274 |

<details>
<summary>Debug scenarios (5)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Rotation.OrthonormalColumnsAndHalfTurns` | 17.78 µs | 69.0 ns |
| `Pose.KnownLidarRigCameraChain` | 11.84 µs | 230.0 ns |
| `Pose.HandAndBatch` | 11.72 µs | 30.0 ns |
| `Pose.InterpolationRequiresComparableFramesAndTimes` | 10.47 µs | 70.0 ns |
| `Pose.DestinationScaleKeepsHandednessAndOverflowChecks` | 11.84 µs | 49.0 ns |

</details>

### grid

[Benchmark](../../../modules/geo/benches/grid.cpp) · [Correctness tests](../../../modules/geo/tests/grid.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `LocateVoxelBatch/4096` | CPU | 98.24 µs | 4.01 µs | 98.23 µs | 41,695,064 |
| `LocateVoxelBatch/65536` | CPU | 1.629 ms | 54.95 µs | 1.629 ms | 40,235,677 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Grid.HalfOpenBoundariesAndNegativeOrigin` | 10.82 µs | 230.0 ns |
| `Grid.RowMajorOrderAndLargeSparseIndices` | 19.64 µs | 140.0 ns |
| `Grid.OrientedSectionsPreservePhysicalSpacing` | 12.56 µs | 190.0 ns |

</details>

### maps

[Benchmark](../../../modules/geo/benches/maps.cpp) · [Correctness tests](../../../modules/geo/tests/maps.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `MapPixelCenters/4096` | CPU | 70.07 µs | 2.08 µs | 70.12 µs | 58,457,813 |
| `MapPixelCenters/65536` | CPU | 1.126 ms | 42.47 µs | 1.126 ms | 58,223,532 |

<details>
<summary>Debug scenarios (5)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Matrix.CompositionInApplicationOrderAndInverse` | 13.99 µs | 90.0 ns |
| `Matrix.HomogeneousSignAndBatch` | 18.99 µs | 1.0 ns |
| `Matrix.InvalidAndScaledInputs` | 23.86 µs | 90.0 ns |
| `Pixels.HalfPixelAndEdgeConventions` | 12.12 µs | 60.0 ns |
| `Pixels.ExactIntegerFitAndAsymmetricPadding` | 21.98 µs | 39.0 ns |

</details>

### mesh_query

[Benchmark](../../../modules/geo/benches/mesh_query.cpp) · [Correctness tests](../../../modules/geo/tests/mesh_query.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `CastSurfaceRays/4096` | CPU | 604.18 µs | 31.34 µs | 604.19 µs | 6,779,403 |
| `CastSurfaceRays/65536` | CPU | 9.430 ms | 71.00 µs | 9.431 ms | 6,949,861 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `SurfaceQuery.RayDistanceBoundaryAndMisses` | 19.66 µs | 841.0 ns |
| `SurfaceQuery.OrthogonalEdgeAndVertexProjections` | 13.47 µs | 281.0 ns |
| `SurfaceQuery.SpatialIndexKeepsFirstSourceFace` | 1.457 ms | 75.14 µs |

</details>

### mesh_surface

[Benchmark](../../../modules/geo/benches/mesh_surface.cpp) · [Correctness tests](../../../modules/geo/tests/mesh_surface.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `TriangleAreas/4096` | CPU | 162.54 µs | 2.22 µs | 162.52 µs | 25,200,440 |
| `TriangleAreas/65536` | CPU | 2.571 ms | 125.35 µs | 2.571 ms | 25,485,620 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Surface.PhysicalAreaAndWinding` | 27.38 µs | 9.41 µs |
| `Surface.InvalidIndexAndGeometry` | 38.21 µs | 982.0 ns |

</details>

### mesh_voxels

[Benchmark](../../../modules/geo/benches/mesh_voxels.cpp) · [Correctness tests](../../../modules/geo/tests/mesh_voxels.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `VoxelizeFaces/256` | CPU | 624.83 µs | 11.46 µs | 625.71 µs | 409,711 |
| `VoxelizeFaces/4096` | CPU | 9.649 ms | 615.33 µs | 9.649 ms | 424,496 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Voxels.ClosedCellsAndTriangleSeparation` | 84.10 µs | 1.77 µs |
| `Voxels.SparseOrientedGridRejectsWholeBlocks` | 39.58 µs | 170.0 ns |
| `Voxels.ObliquePlaneCutsOnlySevenCells` | 17.95 µs | 511.0 ns |

</details>

### obb_corners

[Benchmark](../../../modules/geo/benches/obb_corners.cpp) · [Correctness tests](../../../modules/geo/tests/obb_corners.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `OrientedCorners/4096` | CPU | 583.49 µs | 46.66 µs | 583.44 µs | 7,019,821 |
| `OrientedCorners/65536` | CPU | 9.246 ms | 240.54 µs | 9.246 ms | 7,087,905 |

<details>
<summary>Debug scenarios (6)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Corners.WidthFirstAndFourQuarterTurns` | 12.90 µs | 370.0 ns |
| `Corners.RotatedUnequalSidesMatchThreeFourFiveTriangle` | 5.01 µs | 89.0 ns |
| `Corners.AllCyclicOrdersAndBothWindingsRecoverTheSameBox` | 94.96 µs | 9.81 µs |
| `Corners.ExactRecognitionNeverRepairsOrFits` | 731.00 µs | 4.45 µs |
| `Corners.CheckRangeAndBatchContracts` | 25.21 µs | 3.34 µs |
| `Corners.LargeAnglesKeepTheRepresentedDirection` | 14.28 µs | 662.0 ns |

</details>

### obb_fit

[Benchmark](../../../modules/geo/benches/obb_fit.cpp) · [Correctness tests](../../../modules/geo/tests/obb_fit.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `FitPointCloud/4096` | CPU | 403.45 µs | 14.37 µs | 403.52 µs | 10,152,462 |
| `FitPointCloud/65536` | CPU | 6.113 ms | 784.67 µs | 6.113 ms | 10,720,772 |

<details>
<summary>Debug scenarios (5)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Fit.RotatedHullIgnoresRepeatedAndInteriorPoints` | 30.84 µs | 2.27 µs |
| `Fit.ExplicitlyLossyForConcavityHolesAndSeparatedParts` | 83.21 µs | 3.02 µs |
| `Fit.DegeneracyAndBadInputsHaveDistinctResults` | 47.44 µs | 1.90 µs |
| `Fit.LargeTranslationAndExponentRange` | 43.49 µs | 1.35 µs |
| `Fit.IndependentExhaustiveReferenceAndEnclosure` | 3.386 ms | 41.82 µs |

</details>

### obb_overlap

[Benchmark](../../../modules/geo/benches/obb_overlap.cpp) · [Correctness tests](../../../modules/geo/tests/obb_overlap.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `RotatedIoU/1024` | CPU | 1.033 ms | 80.42 µs | 1.034 ms | 991,193 |
| `RotatedIoU/16384` | CPU | 15.170 ms | 157.19 µs | 15.172 ms | 1,080,014 |

<details>
<summary>Debug scenarios (7)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Overlap.PerpendicularAndEquivalentRectangles` | 40.21 µs | 2.83 µs |
| `Overlap.RotatedSquaresAndFalseEnvelopeMatches` | 1.822 ms | 13.91 µs |
| `Overlap.OrderedBatchesAndReferenceReuse` | 98.49 µs | 6.60 µs |
| `Overlap.SparseSelectionAndCartesianBlocks` | 57.48 µs | 622.0 ns |
| `Overlap.TranslatedRotatedBoxesMatchAnalyticFormula` | 3.909 ms | 6.21 µs |
| `Overlap.TranslationCannotEraseDifferentWidths` | 83.79 µs | 4.21 µs |
| `Overlap.TiledScoresMatchGeneralPolygonOverlay` | 16.015 ms | 215.86 µs |

</details>

### obb_relations

[Benchmark](../../../modules/geo/benches/obb_relations.cpp) · [Correctness tests](../../../modules/geo/tests/obb_relations.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `OrientedEnvelopes/4096` | CPU | 575.80 µs | 31.65 µs | 575.75 µs | 7,113,623 |
| `OrientedEnvelopes/65536` | CPU | 8.915 ms | 558.92 µs | 8.916 ms | 7,351,172 |

<details>
<summary>Debug scenarios (5)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Relations.BoundsAndAreaUseDifferentAxes` | 44.62 µs | 2.25 µs |
| `Relations.MembershipExcludesEmptyPartsOfEnvelope` | 44.32 µs | 69.0 ns |
| `Relations.BatchedMembershipIncludesEdgesAndPreservesGuards` | 20.98 µs | 621.0 ns |
| `Relations.IntersectionCanHaveEightSides` | 224.91 µs | 592.0 ns |
| `Relations.CropReturnsActualPolygon` | 109.73 µs | 481.0 ns |

</details>

### obb_validate

[Benchmark](../../../modules/geo/benches/obb_validate.cpp) · [Correctness tests](../../../modules/geo/tests/obb_validate.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `CheckOrientedBoxes/4096` | CPU | 16.97 µs | 1.20 µs | 16.97 µs | 241,359,741 |
| `CheckOrientedBoxes/65536` | CPU | 292.69 µs | 22.72 µs | 292.67 µs | 223,912,471 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Validate.PerRowDiagnosticsPreserveOrder` | 17.68 µs | 1.24 µs |
| `Validate.AngleWrapAndSideSwap` | 5.07 µs | 70.0 ns |
| `Validate.SquaresAndNearlyEqualSidesHaveDifferentPeriods` | 8.05 µs | 31.0 ns |
| `Validate.BatchesProtectSourcesAndGuardSlots` | 15.66 µs | 2.27 µs |

</details>

### paths_clip

[Benchmark](../../../modules/geo/benches/paths_clip.cpp) · [Correctness tests](../../../modules/geo/tests/paths_clip.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ClipPolyline/4096` | CPU | 661.72 µs | 3.10 µs | 661.67 µs | 6,189,949 |
| `ClipPolyline/65536` | CPU | 10.819 ms | 270.18 µs | 10.819 ms | 6,057,447 |

<details>
<summary>Debug scenarios (6)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Clip.ExcursionSplitsPiecesWithOriginalParameters` | 10.15 µs | 592.0 ns |
| `Clip.TangencyRepeatsAndFaceContact` | 8.54 µs | 471.0 ns |
| `Clip.SpatialSlabAndSingletonAcrossGap` | 7.79 µs | 530.0 ns |
| `Clip.BoundsSizesAndEmptyPaths` | 15.98 µs | 1.28 µs |
| `Clip.InterpolatedCutsStayExactlyOnTheirDefiningFaces` | 1.532 ms | 105.60 µs |
| `Clip.NonDyadicCornerContactIsOneExactPosition` | 5.41 µs | 221.0 ns |

</details>

### paths_distance

[Benchmark](../../../modules/geo/benches/paths_distance.cpp) · [Correctness tests](../../../modules/geo/tests/paths_distance.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `SkewEdges/4096` | CPU | 4.050 ms | 113.81 µs | 4.053 ms | 1,011,360 |
| `SkewEdges/65536` | CPU | 65.040 ms | 2.084 ms | 65.056 ms | 1,007,621 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Distance.SkewInteriorAndBoundaryMinima` | 18.85 µs | 1.97 µs |
| `Distance.ParallelTiesAndReversedOverlap` | 35.96 µs | 591.0 ns |
| `Distance.PointSegmentsAndBatchErrors` | 38.16 µs | 91.0 ns |
| `Distance.SpatialAlignedQueriesUseAllCoordinates` | 48.69 µs | 301.0 ns |

</details>

### paths_intersect

[Benchmark](../../../modules/geo/benches/paths_intersect.cpp) · [Correctness tests](../../../modules/geo/tests/paths_intersect.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `IntersectEdges/4096` | CPU | 8.520 ms | 322.12 µs | 8.520 ms | 480,773 |
| `IntersectEdges/65536` | CPU | 136.659 ms | 4.677 ms | 136.694 ms | 479,558 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Intersect.ReversedOverlapAndEndpointContact` | 50.01 µs | 511.0 ns |
| `Intersect.ProperCrossingAndSpatialSkew` | 42.76 µs | 150.0 ns |
| `Intersect.PointSegmentsAndAlignedRows` | 46.87 µs | 91.0 ns |
| `Intersect.NearCancellationPreservesCrossing` | 22.80 µs | 370.0 ns |

</details>

### paths_length

[Benchmark](../../../modules/geo/benches/paths_length.cpp) · [Correctness tests](../../../modules/geo/tests/paths_length.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `PolylineLength/4096` | CPU | 60.42 µs | 3.25 µs | 60.41 µs | 67,796,370 |
| `PolylineLength/65536` | CPU | 981.02 µs | 47.67 µs | 981.03 µs | 66,803,644 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Length.GapsRestartPrefixesWithoutJoiningRuns` | 21.61 µs | 61.0 ns |
| `Length.SpatialOpenPathAndEmptyCases` | 10.95 µs | 61.0 ns |
| `Length.ShortEdgesSurviveAndOverflowIsExplicit` | 10.66 µs | 842.0 ns |
| `Length.LargeBatchPreservesSourceAndPrefixGuards` | 47.722 ms | 2.266 ms |

</details>

### paths_membership

[Benchmark](../../../modules/geo/benches/paths_membership.cpp) · [Correctness tests](../../../modules/geo/tests/paths_membership.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `EdgeMembership/4096` | CPU | 846.56 µs | 46.72 µs | 846.49 µs | 4,838,391 |
| `EdgeMembership/65536` | CPU | 13.099 ms | 307.14 µs | 13.099 ms | 5,003,277 |

<details>
<summary>Debug scenarios (1)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Membership.EndpointsAndPointSegments` | 19.32 µs | 1.37 µs |

</details>

### paths_nearest

[Benchmark](../../../modules/geo/benches/paths_nearest.cpp) · [Correctness tests](../../../modules/geo/tests/paths_nearest.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `NearestPathPoint/4096` | CPU | 397.90 µs | 14.70 µs | 397.86 µs | 10,294,018 |
| `NearestPathPoint/65536` | CPU | 6.378 ms | 166.57 µs | 6.378 ms | 10,274,643 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Nearest.EdgeProjectionAndJointTie` | 11.90 µs | 381.0 ns |
| `Nearest.GapCannotBecomeAnEdge` | 6.52 µs | 351.0 ns |
| `Nearest.RepeatedEndpointsAndInvalidTail` | 30.08 µs | 130.0 ns |

</details>

### paths_project

[Benchmark](../../../modules/geo/benches/paths_project.cpp) · [Correctness tests](../../../modules/geo/tests/paths_project.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ProjectPoints/4096` | CPU | 518.71 µs | 3.51 µs | 518.66 µs | 7,896,529 |
| `ProjectPoints/65536` | CPU | 8.393 ms | 190.47 µs | 8.393 ms | 7,808,548 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Project.SupportingLineAndSegmentHaveDifferentDomains` | 6.65 µs | 1.0 ns |
| `Project.SpatialAxisAndPointSegment` | 16.20 µs | 952.0 ns |
| `Project.ScaledDotProductsAndAlignedBatches` | 17.66 µs | 110.0 ns |

</details>

### paths_simplify

[Benchmark](../../../modules/geo/benches/paths_simplify.cpp) · [Correctness tests](../../../modules/geo/tests/paths_simplify.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `SimplifyPath/4096` | CPU | 268.95 µs | 9.83 µs | 268.93 µs | 15,229,617 |
| `SimplifyPath/65536` | CPU | 4.409 ms | 57.08 µs | 4.409 ms | 14,864,162 |

<details>
<summary>Debug scenarios (5)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Simplify.StrictToleranceAndFirstFarthestTie` | 12.65 µs | 551.0 ns |
| `Simplify.BacktrackingAndCoincidentEndpoints` | 8.61 µs | 170.0 ns |
| `Simplify.GapsAndSpatialDeviationsKeepSourceIndices` | 9.20 µs | 1.44 µs |
| `Simplify.EveryRemovedVertexRespectsItsOwnChord` | 22.88 µs | 771.0 ns |
| `Simplify.RejectsInvalidWorkspaceAndTolerance` | 38.14 µs | 4.75 µs |

</details>

### polys_boolean

[Benchmark](../../../modules/geo/benches/polys_boolean.cpp) · [Correctness tests](../../../modules/geo/tests/polys_boolean.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `SubtractHoles/256` | CPU | 10.208 ms | 210.35 µs | 10.208 ms | 25,078 |
| `SubtractHoles/4096` | CPU | 163.563 ms | 2.687 ms | 163.613 ms | 25,042 |

<details>
<summary>Debug scenarios (6)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Boolean.DifferenceCreatesHolesAndSeparatedParts` | 198.66 µs | 791.0 ns |
| `Boolean.TouchingEdgesAndPointsHaveNoSharedArea` | 270.84 µs | 3.64 µs |
| `Boolean.FractionalIntersectionPreservesSubpixelVertices` | 132.02 µs | 681.0 ns |
| `Boolean.EmptyOperandsAndMalformedShapes` | 139.07 µs | 121.0 ns |
| `Boolean.ClipSplitsConcaveRegionAndOpensHole` | 285.10 µs | 2.54 µs |
| `Boolean.IndependentCellMasksCheckAllFourOperations` | 1.024 ms | 6.48 µs |

</details>

### polys_contains

[Benchmark](../../../modules/geo/benches/polys_contains.cpp) · [Correctness tests](../../../modules/geo/tests/polys_contains.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `TestRegionWithHole/1024` | CPU | 7.584 ms | 227.88 µs | 7.594 ms | 135,027 |
| `TestRegionWithHole/16384` | CPU | 125.536 ms | 6.385 ms | 125.567 ms | 130,512 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Contains.OuterAndInnerBoundariesHaveExplicitSemantics` | 123.84 µs | 892.0 ns |
| `Contains.BatchKeepsGuardsAndRejectsBadQueries` | 66.74 µs | 1.80 µs |
| `Contains.PolygonCoverageChecksEdgesAndHoles` | 169.65 µs | 9.10 µs |
| `Contains.IslandInsideAHoleIsFilled` | 54.56 µs | 1.71 µs |

</details>

### polys_measure

[Benchmark](../../../modules/geo/benches/polys_measure.cpp) · [Correctness tests](../../../modules/geo/tests/polys_measure.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `RegionMoments/1024` | CPU | 5.357 ms | 405.77 µs | 5.357 ms | 191,154 |
| `RegionMoments/16384` | CPU | 87.975 ms | 5.904 ms | 87.975 ms | 186,235 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Measure.OffCenterHoleSubtractsAreaAndAddsPerimeter` | 52.25 µs | 159.0 ns |
| `Measure.DisconnectedCentroidIsAreaWeighted` | 18.98 µs | 41.0 ns |
| `Measure.EmptyAndUnrepresentableRegions` | 43.76 µs | 140.0 ns |
| `Measure.LargeOffsetPreservesFractionalCentroid` | 12.28 µs | 10.0 ns |

</details>

### polys_minimum

[Benchmark](../../../modules/geo/benches/polys_minimum.cpp) · [Correctness tests](../../../modules/geo/tests/polys_minimum.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `EncloseCloud/4096` | CPU | 379.00 µs | 8.11 µs | 379.57 µs | 10,807,304 |
| `EncloseCloud/65536` | CPU | 6.198 ms | 174.23 µs | 6.198 ms | 10,573,593 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Minimum.DiamondAndDegeneracies` | 43.43 µs | 892.0 ns |
| `Minimum.AllComponentsContribute` | 33.59 µs | 91.0 ns |

</details>

### polys_overlap

[Benchmark](../../../modules/geo/benches/polys_overlap.cpp) · [Correctness tests](../../../modules/geo/tests/polys_overlap.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `RegionIoU/256` | CPU | 14.895 ms | 565.73 µs | 14.912 ms | 17,187 |
| `RegionIoU/4096` | CPU | 256.448 ms | 4.387 ms | 256.463 ms | 15,972 |

<details>
<summary>Debug scenarios (6)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Overlap.EqualSubpixelRegionsHaveUnitScoreWithoutSnappingNearMatches` | 111.96 µs | 671.0 ns |
| `Overlap.AreasAndScoresAreSymmetric` | 177.43 µs | 250.0 ns |
| `Overlap.HolesAndDisconnectedComponents` | 199.40 µs | 191.0 ns |
| `Overlap.ZeroUnionIsUndefinedAndBadGeometryStillFails` | 63.64 µs | 2.32 µs |
| `Overlap.AlignedAndReferenceBatchesKeepOrderAndGuards` | 279.54 µs | 371.0 ns |
| `Overlap.ManyCandidatesMatchIndependentRectangleFormula` | 6.035 ms | 7.04 µs |

</details>

### polys_ring

[Benchmark](../../../modules/geo/benches/polys_ring.cpp) · [Correctness tests](../../../modules/geo/tests/polys_ring.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ContourWinding/4096` | CPU | 10.728 ms | 77.42 µs | 10.731 ms | 381,798 |
| `ContourWinding/65536` | CPU | 172.689 ms | 3.188 ms | 172.721 ms | 379,504 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Ring.OpenAndExplicitClosureHaveTheSameArea` | 69.62 µs | 69.0 ns |
| `Ring.ConcavityAndLargeCoordinateOffsets` | 24.74 µs | 340.0 ns |
| `Ring.DegenerateAndNonfiniteInput` | 34.56 µs | 1.19 µs |

</details>

### polys_validate

[Benchmark](../../../modules/geo/benches/polys_validate.cpp) · [Correctness tests](../../../modules/geo/tests/polys_validate.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `CheckHoleTopology/256` | CPU | 1.336 ms | 8.54 µs | 1.336 ms | 191,554 |
| `CheckHoleTopology/4096` | CPU | 20.965 ms | 177.17 µs | 20.985 ms | 195,369 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Validate.RingRolesAreExplicitAndInputIsPreserved` | 27.82 µs | 430.0 ns |
| `Validate.StructuralFailuresAreDistinct` | 8.61 µs | 40.0 ns |
| `Validate.SelfIntersectionHasDiagnosticAndNoImplicitRepair` | 41.30 µs | 972.0 ns |
| `Validate.RejectsInvalidHoleAndComponentRelationships` | 112.71 µs | 651.0 ns |

</details>

### pred

[Benchmark](../../../modules/geo/benches/pred.cpp) · [Correctness tests](../../../modules/geo/tests/pred.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `NearCollinearSigns/4096` | CPU | 1.410 ms | 41.70 µs | 1.409 ms | 2,905,837 |
| `NearCollinearSigns/65536` | CPU | 22.499 ms | 591.56 µs | 22.500 ms | 2,912,794 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Predicates.ExactSignsAcrossExponentRange` | 1.766 ms | 8.32 µs |
| `Predicates.IntegerReference` | 148.63 µs | 251.0 ns |
| `Predicates.AlignedOutputsAndGuards` | 29.14 µs | 40.0 ns |
| `Signs.DegenerateAndSignedVolumes` | 31.08 µs | 431.0 ns |

</details>

### warp_path

[Benchmark](../../../modules/geo/benches/warp_path.cpp) · [Correctness tests](../../../modules/geo/tests/warp_path.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ClipProjectivePath/4096` | CPU | 1.691 ms | 76.15 µs | 1.691 ms | 2,421,765 |
| `ClipProjectivePath/65536` | CPU | 27.613 ms | 828.21 µs | 27.613 ms | 2,373,374 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `WarpPath.ProjectiveClippingUsesSourceParameters` | 10.91 µs | 141.0 ns |
| `WarpPath.GapsSeparateRunsWithoutConnectingAcrossInfinity` | 20.05 µs | 30.0 ns |

</details>

### warp_region

[Benchmark](../../../modules/geo/benches/warp_region.cpp) · [Correctness tests](../../../modules/geo/tests/warp_region.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ShearRegions/4096` | CPU | 656.77 µs | 5.28 µs | 656.69 µs | 6,236,585 |
| `ShearRegions/65536` | CPU | 10.432 ms | 34.24 µs | 10.432 ms | 6,282,352 |

<details>
<summary>Debug scenarios (5)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `WarpRegion.ShearNeedsTheFullQuadrilateral` | 97.03 µs | 2.42 µs |
| `WarpRegion.TwelveObjectsKeepTheirSourceIndices` | 68.38 µs | 531.0 ns |
| `WarpRegion.OrientedBoxesAndQuarterTurns` | 126.49 µs | 460.0 ns |
| `WarpRegion.ReflectionKeepsHoleRolesAndObjectSlots` | 194.91 µs | 7.22 µs |
| `WarpRegion.HorizonCheckedPerConnectedComponent` | 63.28 µs | 261.0 ns |

</details>

### warp_spatial

[Benchmark](../../../modules/geo/benches/warp_spatial.cpp) · [Correctness tests](../../../modules/geo/tests/warp_spatial.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `TransformCuboids/4096` | CPU | 1.174 ms | 23.27 µs | 1.174 ms | 3,487,779 |
| `TransformCuboids/65536` | CPU | 19.653 ms | 878.10 µs | 19.653 ms | 3,334,604 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `WarpSpatial.ReflectedMillimetersPreserveAllEightPhysicalCorners` | 29.09 µs | 1.70 µs |
| `WarpSpatial.SegmentTranslationAndScale` | 3.43 µs | 351.0 ns |

</details>

[All reports](../README.md) · [Reproduce locally](../../../benches/README.md)

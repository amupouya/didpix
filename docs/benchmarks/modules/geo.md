# geo · modules

<!-- current:start -->
[Current suite](../README.md#current-suite) · [Measurement method](../README.md#current-method)

## Current run

**49 file pairs · 100 kernel cases · 197 scenarios**. Open a file to see its results. CUDA marks cases taken from the GPU-enabled build.

<details>
<summary>boxes_clip.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../modules/geo/benches/boxes_clip.cpp) · [Tests](../../../modules/geo/tests/boxes_clip.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ClipDetections/4096` | cpu | 44.638 µs | 3.995 µs | 44.694 µs | 91,760,411.6 |
| `ClipDetections/65536` | cpu | 764.696 µs | 44.576 µs | 764.707 µs | 85,702,051.0 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Clip.RetainsAllPositionsAndSourceCoordinates` | 4.258 µs | 240.000 ns |
| `Clip.OffsetWindowAndExtremeExtents` | 3.156 µs | 101.000 ns |
| `Clip.RejectsInvalidWindowOrRow` | 10.199 µs | 550.000 ns |

</details>

<details>
<summary>boxes_convert.cpp · 2 kernels · 7 scenarios</summary>

[Benchmark](../../../modules/geo/benches/boxes_convert.cpp) · [Tests](../../../modules/geo/tests/boxes_convert.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ConvertDetections/4096` | cpu | 23.649 µs | 3.276 µs | 23.645 µs | 173,202,564.9 |
| `ConvertDetections/65536` | cpu | 499.063 µs | 51.051 µs | 499.045 µs | 131,318,027.2 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Convert.AllSixDirectionsMatchKnownCoordinates` | 8.176 µs | 110.000 ns |
| `Convert.FractionalCoordinatesKeepTheirUnits` | 2.886 µs | 141.000 ns |
| `Convert.EmptyAndMismatchedBatches` | 8.055 µs | 240.000 ns |
| `Convert.PreservesInputAndGuardRows` | 22.796 ms | 1.250 ms |
| `Convert.RejectsInvalidRowsAndNonfiniteFields` | 40.216 µs | 992.000 ns |
| `Convert.DistinguishesOverflowAndCollapsedEdges` | 12.163 µs | 70.000 ns |
| `Convert.DirectCenterConversionPreservesSmallExtents` | 2.855 µs | 140.000 ns |

</details>

<details>
<summary>boxes_measure.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../modules/geo/benches/boxes_measure.cpp) · [Tests](../../../modules/geo/tests/boxes_measure.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `MeasureBoxes/64` | cpu | 587.886 ns | 26.987 ns | 587.825 ns | 108,864,625.1 |
| `MeasureBoxes/4096` | cpu | 38.167 µs | 1.687 µs | 38.162 µs | 107,318,565.2 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Measure.ExactFractionalSizesAndNegativeOrigin` | 4.769 µs | 40.000 ns |
| `Measure.DoesNotRequireRepresentableCorners` | 3.176 µs | 0.000 ns |
| `Measure.RejectsInvalidAndOutOfRangeMeasurements` | 16.601 µs | 161.000 ns |

</details>

<details>
<summary>boxes_overlap.cpp · 2 kernels · 4 scenarios</summary>

[Benchmark](../../../modules/geo/benches/boxes_overlap.cpp) · [Tests](../../../modules/geo/tests/boxes_overlap.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ScoreProposals/4096` | cpu | 55.922 µs | 1.515 µs | 55.915 µs | 73,244,583.3 |
| `ScoreProposals/65536` | cpu | 1.007 ms | 106.390 µs | 1.007 ms | 65,112,011.1 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Overlap.IntersectionUnionAndIoU` | 4.409 µs | 100.000 ns |
| `Overlap.MatchesCellCountsForEveryRectangleOnThreeByThreeGrid` | 367.714 µs | 1.463 µs |
| `Overlap.AlignedAndOneToManyHaveIndependentLayouts` | 13.937 µs | 250.000 ns |
| `Overlap.DistinguishesIntermediateAndActualOverflow` | 10.149 µs | 972.000 ns |

</details>

<details>
<summary>boxes_pairs.cpp · 2 kernels · 5 scenarios</summary>

[Benchmark](../../../modules/geo/benches/boxes_pairs.cpp) · [Tests](../../../modules/geo/tests/boxes_pairs.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `GatherOverlaps/4096` | cpu | 106.646 µs | 10.063 µs | 106.635 µs | 38,407,582.8 |
| `GatherOverlaps/65536` | cpu | 1.687 ms | 119.532 µs | 1.686 ms | 38,858,658.4 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Pairs.ReorderedAndRepeatedIndices` | 6.152 µs | 321.000 ns |
| `Pairs.ExplicitRectangularBlocksAndSlices` | 9.498 µs | 551.000 ns |
| `Pairs.EmptyAndIncorrectOutputSizes` | 9.638 µs | 20.000 ns |
| `Pairs.RejectsInvalidIndicesBeforeAccess` | 9.437 µs | 551.000 ns |
| `Pairs.SparseSelectionOnlyVisitsReferencedBoxes` | 1.926 ms | 22.142 µs |

</details>

<details>
<summary>boxes_relations.cpp · 2 kernels · 4 scenarios</summary>

[Benchmark](../../../modules/geo/benches/boxes_relations.cpp) · [Tests](../../../modules/geo/tests/boxes_relations.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `FilterCenters/4096` | cpu | 28.090 µs | 4.387 µs | 28.086 µs | 145,818,321.6 |
| `FilterCenters/65536` | cpu | 580.151 µs | 45.739 µs | 581.051 µs | 112,963,751.6 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Relations.HalfOpenMembership` | 5.290 µs | 671.000 ns |
| `Relations.CornerEdgeAndGap` | 4.889 µs | 120.000 ns |
| `Relations.ContainmentAndPartialOverlap` | 3.878 µs | 131.000 ns |
| `Relations.RejectsInvalidGeometry` | 19.527 µs | 2.535 µs |

</details>

<details>
<summary>boxes_scale.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../modules/geo/benches/boxes_scale.cpp) · [Tests](../../../modules/geo/tests/boxes_scale.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `NormalizeBoxes/4096` | cpu | 36.819 µs | 3.421 µs | 36.815 µs | 111,247,284.8 |
| `NormalizeBoxes/65536` | cpu | 628.269 µs | 51.084 µs | 629.078 µs | 104,312,080.3 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Scale.NonSquareAllRepresentations` | 11.212 µs | 1.143 µs |
| `Scale.RejectsInvalidDimensionsAndLossOfExtent` | 32.191 µs | 20.000 ns |
| `Scale.RejectsOverlapBeforeWritingAndAcceptsAdjacentBuffers` | 18.264 µs | 90.000 ns |

</details>

<details>
<summary>boxes_validate.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../modules/geo/benches/boxes_validate.cpp) · [Tests](../../../modules/geo/tests/boxes_validate.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `CheckDetections/4096` | cpu | 12.568 µs | 1.189 µs | 12.582 µs | 325,904,059.3 |
| `CheckDetections/65536` | cpu | 221.492 µs | 10.630 µs | 221.799 µs | 295,884,706.7 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Validate.KeepsMalformedAndOutsideRowsDistinct` | 6.312 µs | 130.000 ns |
| `Validate.BoundsRespectEachRepresentationAndWindowOrigin` | 12.183 µs | 230.000 ns |
| `Validate.TinyPositiveExtentsAtAnExclusiveBoundaryAreOutside` | 3.297 µs | 252.000 ns |

</details>

<details>
<summary>boxes_windows.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../modules/geo/benches/boxes_windows.cpp) · [Tests](../../../modules/geo/tests/boxes_windows.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `TileVisibility/4096` | cpu | 33.051 µs | 1.948 µs | 33.048 µs | 123,928,389.8 |
| `TileVisibility/65536` | cpu | 659.152 µs | 23.230 µs | 659.103 µs | 99,424,668.6 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Windows.RetainsSourceSlotsAcrossDisjointCrops` | 10.309 µs | 1.734 µs |
| `Windows.SeparatesBoundaryFromHalfOpenMembership` | 3.407 µs | 231.000 ns |

</details>

<details>
<summary>camera_lens.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../modules/geo/benches/camera_lens.cpp) · [Tests](../../../modules/geo/tests/camera_lens.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `DistortBrownRays/4096` | cpu | 46.589 µs | 3.105 µs | 46.586 µs | 87,917,639.6 |
| `DistortBrownRays/65536` | cpu | 726.295 µs | 31.420 µs | 726.256 µs | 90,233,348.8 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Lens.BrownRadialAndTangentialControl` | 6.302 µs | 140.000 ns |
| `Lens.EquidistantAndPolynomialFisheye` | 18.164 µs | 79.000 ns |
| `Projection.ControlPointsResizeAndVisibility` | 25.508 µs | 140.000 ns |

</details>

<details>
<summary>camera_stereo.cpp · 2 kernels · 4 scenarios</summary>

[Benchmark](../../../modules/geo/benches/camera_stereo.cpp) · [Tests](../../../modules/geo/tests/camera_stereo.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `DepthMillimeters/4096` | cpu | 23.089 µs | 518.911 ns | 23.088 µs | 177,398,876.2 |
| `DepthMillimeters/65536` | cpu | 363.096 µs | 10.012 µs | 363.062 µs | 180,492,306.6 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Depth.UnitScaleMissingAndDisparity` | 8.827 µs | 90.000 ns |
| `Depth.RetainsSparseInputRows` | 3.828 µs | 131.000 ns |
| `Stereo.KnownBaselineTriangulationAndResidual` | 14.958 µs | 321.000 ns |
| `Stereo.ObliqueBaselineAndRotatedRightCamera` | 6.002 µs | 111.000 ns |

</details>

<details>
<summary>coords_distance.cpp · 2 kernels · 6 scenarios</summary>

[Benchmark](../../../modules/geo/benches/coords_distance.cpp) · [Tests](../../../modules/geo/tests/coords_distance.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `Measure3DOffsets/4096` | cpu | 51.482 µs | 5.903 µs | 51.477 µs | 79,561,065.6 |
| `Measure3DOffsets/65536` | cpu | 904.168 µs | 80.394 µs | 904.187 µs | 72,482,068.7 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Distance.KnownOffsetsInTwoAndThreeDimensions` | 2.895 µs | 100.000 ns |
| `Distance.AlignedMasksDistinguishMissingFromZero` | 5.200 µs | 60.000 ns |
| `Distance.SpatialAlignedAndReferenceRows` | 3.937 µs | 20.000 ns |
| `Distance.ExtremeFiniteNormsAndTrueOverflow` | 9.669 µs | 369.000 ns |
| `Distance.ValidatesBothSidesEvenAcrossGaps` | 20.519 µs | 100.000 ns |
| `Distance.MaskedSpatialRowsNeverEnterArithmetic` | 6.152 µs | 20.000 ns |

</details>

<details>
<summary>coords_extrema.cpp · 2 kernels · 4 scenarios</summary>

[Benchmark](../../../modules/geo/benches/coords_extrema.cpp) · [Tests](../../../modules/geo/tests/coords_extrema.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `CloudExtrema/4096` | cpu | 18.236 µs | 578.643 ns | 18.234 µs | 224,606,031.4 |
| `CloudExtrema/65536` | cpu | 273.293 µs | 16.535 µs | 273.545 µs | 239,800,909.9 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Extrema.IndependentAxesRetainFirstOriginalIndices` | 3.426 µs | 10.000 ns |
| `Extrema.SpatialRangeStartsAfterGapAndAllowsFlatAxis` | 3.327 µs | 40.000 ns |
| `Extrema.EmptyAllMissingAndSingleton` | 2.715 µs | 10.000 ns |
| `Extrema.RejectsInvalidRowsAndMasks` | 13.606 µs | 40.000 ns |

</details>

<details>
<summary>coords_nearest.cpp · 2 kernels · 7 scenarios</summary>

[Benchmark](../../../modules/geo/benches/coords_nearest.cpp) · [Tests](../../../modules/geo/tests/coords_nearest.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `NearestLandmark/4096` | cpu | 53.608 µs | 4.407 µs | 53.603 µs | 76,406,284.4 |
| `NearestLandmark/65536` | cpu | 912.938 µs | 19.661 µs | 913.894 µs | 71,785,783.7 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Nearest.SkipsMissingRowsAndKeepsFirstTie` | 3.917 µs | 150.000 ns |
| `Nearest.ZChangesWinnerAndDuplicatesKeepFirstIndex` | 3.556 µs | 10.000 ns |
| `Nearest.EmptyAndAllMissingHaveNoResult` | 2.484 µs | 30.000 ns |
| `Nearest.TinyAndHugeDistancesRemainDistinct` | 3.286 µs | 20.000 ns |
| `Nearest.RejectsInvalidRowsAfterExactMatch` | 13.666 µs | 70.000 ns |
| `Nearest.OverflowOnlyFailsWhenNoFiniteDistanceCanWin` | 6.462 µs | 100.000 ns |
| `Nearest.SlicedCandidatesPreserveGlobalIndexAcrossTies` | 4.999 µs | 0.000 ns |

</details>

<details>
<summary>coords_permute.cpp · 2 kernels · 5 scenarios</summary>

[Benchmark](../../../modules/geo/benches/coords_permute.cpp) · [Tests](../../../modules/geo/tests/coords_permute.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ReverseLandmarks/4096` | cpu | 10.136 µs | 212.953 ns | 10.135 µs | 404,122,717.1 |
| `ReverseLandmarks/65536` | cpu | 202.026 µs | 55.363 µs | 202.041 µs | 324,394,072.8 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Permute.ThreeCycleCarriesMissingCoordinatesAndMask` | 12.002 µs | 130.000 ns |
| `Permute.SwappingLandmarksDoesNotReflectGeometry` | 3.767 µs | 60.000 ns |
| `Permute.RejectsDuplicatesAndOutOfRangeIndices` | 12.263 µs | 30.000 ns |
| `Permute.RequiresMatchingLengthsBeforeWriting` | 18.635 µs | 90.000 ns |
| `Permute.RejectsAliasingBeforeUsingMaskAsScratch` | 14.437 µs | 20.000 ns |

</details>

<details>
<summary>coords_validate.cpp · 2 kernels · 4 scenarios</summary>

[Benchmark](../../../modules/geo/benches/coords_validate.cpp) · [Tests](../../../modules/geo/tests/coords_validate.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `CheckLandmarks/4096` | cpu | 2.560 µs | 77.105 ns | 2.562 µs | 1,600,008,365.2 |
| `CheckLandmarks/65536` | cpu | 46.001 µs | 1.722 µs | 45.996 µs | 1,424,655,990.6 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Validate.OriginMissingAndInvalidKeepTheirSlots` | 4.088 µs | 90.000 ns |
| `Validate.InspectsZAndAcceptsEmptyBatches` | 2.996 µs | 10.000 ns |
| `Validate.RejectsInvalidMaskAndOutputContracts` | 17.673 µs | 211.000 ns |
| `Validate.LargeBatchPreservesInputAndGuardRows` | 20.536 ms | 127.020 µs |

</details>

<details>
<summary>coords_vector.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../modules/geo/benches/coords_vector.cpp) · [Tests](../../../modules/geo/tests/coords_vector.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `DisplacementNorms/4096` | cpu | 69.113 µs | 3.442 µs | 69.108 µs | 59,264,936.6 |
| `DisplacementNorms/65536` | cpu | 1.198 ms | 99.541 µs | 1.198 ms | 54,726,169.6 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Vectors.PositionAndDisplacementHaveDistinctSemantics` | 6.873 µs | 30.000 ns |
| `Vectors.NormalizationHandlesExtremeScales` | 25.298 µs | 412.000 ns |
| `PresenceContract.RejectsInvalidFlagsAndIndices` | 8.506 µs | 381.000 ns |

</details>

<details>
<summary>cuboids_shape.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../modules/geo/benches/cuboids_shape.cpp) · [Tests](../../../modules/geo/tests/cuboids_shape.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `Volume3D/4096` | cpu | 48.549 µs | 1.019 µs | 48.545 µs | 84,368,462.1 |
| `Volume3D/65536` | cpu | 858.774 µs | 68.153 µs | 858.788 µs | 76,313,432.3 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Cuboid.FullExtentsBoundaryAndBatch` | 35.477 µs | 330.000 ns |
| `Cuboid.TiltChangesBothFootprintAndMembership` | 73.619 µs | 1.583 µs |
| `Cuboid.GeneralProjectionMatchesSumOfProjectedFaces` | 16.762 µs | 20.000 ns |

</details>

<details>
<summary>cuboids_solid.cpp · 2 kernels · 4 scenarios</summary>

[Benchmark](../../../modules/geo/benches/cuboids_solid.cpp) · [Tests](../../../modules/geo/tests/cuboids_solid.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ClipHalfSolid/256` | cpu | 299.481 µs | 11.243 µs | 299.467 µs | 854,810.9 |
| `ClipHalfSolid/4096` | cpu | 4.989 ms | 209.307 µs | 4.989 ms | 821,010.7 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Solid.PlaneCapsAndContacts` | 46.658 µs | 561.000 ns |
| `Solid.AnalyticTiltAndCommonRigidMotion` | 157.206 µs | 221.000 ns |
| `Solid.ContactsContainmentAndScores` | 13.385 µs | 10.000 ns |
| `Solid.GeneralRotationsSymmetryAndIndependentSlices` | 44.248 ms | 293.505 µs |

</details>

<details>
<summary>frames.cpp · 4 kernels · 5 scenarios</summary>

[Benchmark](../../../modules/geo/benches/frames.cpp) · [Tests](../../../modules/geo/tests/frames.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `BuildOrthonormalFrames/4096` | cpu | 485.332 µs | 43.056 µs | 485.294 µs | 8,439,592.1 |
| `BuildOrthonormalFrames/65536` | cpu | 7.329 ms | 441.300 µs | 7.329 ms | 8,942,294.3 |
| `TransformSensorBatch/262144/1` | cpu | 4.487 ms | 315.701 µs | 4.487 ms | 58,422,501.7 |
| `TransformSensorBatch/262144/100` | cpu | 4.913 ms | 251.466 µs | 4.913 ms | 53,353,154.1 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Rotation.OrthonormalColumnsAndHalfTurns` | 11.642 µs | 0.000 ns |
| `Pose.KnownLidarRigCameraChain` | 8.165 µs | 70.000 ns |
| `Pose.HandAndBatch` | 7.985 µs | 10.000 ns |
| `Pose.InterpolationRequiresComparableFramesAndTimes` | 7.244 µs | 100.000 ns |
| `Pose.DestinationScaleKeepsHandednessAndOverflowChecks` | 8.186 µs | 11.000 ns |

</details>

<details>
<summary>grid.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../modules/geo/benches/grid.cpp) · [Tests](../../../modules/geo/tests/grid.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `LocateVoxelBatch/4096` | cpu | 73.869 µs | 479.383 ns | 73.863 µs | 55,449,404.7 |
| `LocateVoxelBatch/65536` | cpu | 1.294 ms | 46.313 µs | 1.294 ms | 50,631,683.1 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Grid.HalfOpenBoundariesAndNegativeOrigin` | 7.905 µs | 80.000 ns |
| `Grid.RowMajorOrderAndLargeSparseIndices` | 13.596 µs | 60.000 ns |
| `Grid.OrientedSectionsPreservePhysicalSpacing` | 9.127 µs | 60.000 ns |

</details>

<details>
<summary>maps.cpp · 2 kernels · 5 scenarios</summary>

[Benchmark](../../../modules/geo/benches/maps.cpp) · [Tests](../../../modules/geo/tests/maps.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `MapPixelCenters/4096` | cpu | 60.349 µs | 10.241 µs | 60.343 µs | 67,872,083.8 |
| `MapPixelCenters/65536` | cpu | 700.071 µs | 118.249 µs | 700.044 µs | 93,613,372.0 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Matrix.CompositionInApplicationOrderAndInverse` | 10.149 µs | 40.000 ns |
| `Matrix.HomogeneousSignAndBatch` | 13.886 µs | 9.000 ns |
| `Matrix.InvalidAndScaledInputs` | 17.273 µs | 40.000 ns |
| `Pixels.HalfPixelAndEdgeConventions` | 8.846 µs | 11.000 ns |
| `Pixels.ExactIntegerFitAndAsymmetricPadding` | 15.689 µs | 29.000 ns |

</details>

<details>
<summary>mesh_query.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../modules/geo/benches/mesh_query.cpp) · [Tests](../../../modules/geo/tests/mesh_query.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `CastSurfaceRays/4096` | cpu | 487.197 µs | 14.326 µs | 487.172 µs | 8,407,274.7 |
| `CastSurfaceRays/65536` | cpu | 8.154 ms | 674.012 µs | 8.154 ms | 8,037,228.6 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `SurfaceQuery.RayDistanceBoundaryAndMisses` | 15.279 µs | 50.000 ns |
| `SurfaceQuery.OrthogonalEdgeAndVertexProjections` | 10.339 µs | 1.000 ns |
| `SurfaceQuery.SpatialIndexKeepsFirstSourceFace` | 1.092 ms | 7.294 µs |

</details>

<details>
<summary>mesh_surface.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../modules/geo/benches/mesh_surface.cpp) · [Tests](../../../modules/geo/tests/mesh_surface.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `TriangleAreas/4096` | cpu | 122.508 µs | 11.874 µs | 122.491 µs | 33,434,624.0 |
| `TriangleAreas/65536` | cpu | 2.122 ms | 375.454 µs | 2.122 ms | 30,878,124.3 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Surface.PhysicalAreaAndWinding` | 13.105 µs | 150.000 ns |
| `Surface.InvalidIndexAndGeometry` | 25.017 µs | 360.000 ns |

</details>

<details>
<summary>mesh_voxels.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../modules/geo/benches/mesh_voxels.cpp) · [Tests](../../../modules/geo/tests/mesh_voxels.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `VoxelizeFaces/256` | cpu | 427.815 µs | 63.979 µs | 428.251 µs | 598,389.4 |
| `VoxelizeFaces/4096` | cpu | 7.479 ms | 87.049 µs | 7.479 ms | 547,702.0 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Voxels.ClosedCellsAndTriangleSeparation` | 51.608 µs | 241.000 ns |
| `Voxels.SparseOrientedGridRejectsWholeBlocks` | 24.126 µs | 180.000 ns |
| `Voxels.ObliquePlaneCutsOnlySevenCells` | 13.766 µs | 410.000 ns |

</details>

<details>
<summary>obb_corners.cpp · 2 kernels · 6 scenarios</summary>

[Benchmark](../../../modules/geo/benches/obb_corners.cpp) · [Tests](../../../modules/geo/tests/obb_corners.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `OrientedCorners/4096` | cpu | 344.660 µs | 17.663 µs | 344.966 µs | 11,884,190.6 |
| `OrientedCorners/65536` | cpu | 5.334 ms | 490.542 µs | 5.334 ms | 12,286,122.5 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Corners.WidthFirstAndFourQuarterTurns` | 10.420 µs | 982.000 ns |
| `Corners.RotatedUnequalSidesMatchThreeFourFiveTriangle` | 4.178 µs | 501.000 ns |
| `Corners.AllCyclicOrdersAndBothWindingsRecoverTheSameBox` | 76.204 µs | 10.389 µs |
| `Corners.ExactRecognitionNeverRepairsOrFits` | 571.739 µs | 14.858 µs |
| `Corners.CheckRangeAndBatchContracts` | 19.567 µs | 2.014 µs |
| `Corners.LargeAnglesKeepTheRepresentedDirection` | 11.201 µs | 471.000 ns |

</details>

<details>
<summary>obb_fit.cpp · 2 kernels · 5 scenarios</summary>

[Benchmark](../../../modules/geo/benches/obb_fit.cpp) · [Tests](../../../modules/geo/tests/obb_fit.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `FitPointCloud/4096` | cpu | 273.871 µs | 11.086 µs | 274.181 µs | 14,955,964.0 |
| `FitPointCloud/65536` | cpu | 4.560 ms | 82.473 µs | 4.561 ms | 14,370,678.7 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Fit.RotatedHullIgnoresRepeatedAndInteriorPoints` | 25.408 µs | 2.054 µs |
| `Fit.ExplicitlyLossyForConcavityHolesAndSeparatedParts` | 75.422 µs | 4.829 µs |
| `Fit.DegeneracyAndBadInputsHaveDistinctResults` | 38.442 µs | 1.092 µs |
| `Fit.LargeTranslationAndExponentRange` | 33.914 µs | 561.000 ns |
| `Fit.IndependentExhaustiveReferenceAndEnclosure` | 3.100 ms | 32.762 µs |

</details>

<details>
<summary>obb_overlap.cpp · 2 kernels · 7 scenarios</summary>

[Benchmark](../../../modules/geo/benches/obb_overlap.cpp) · [Tests](../../../modules/geo/tests/obb_overlap.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `RotatedIoU/1024` | cpu | 635.945 µs | 35.387 µs | 635.855 µs | 1,610,201.6 |
| `RotatedIoU/16384` | cpu | 10.304 ms | 385.129 µs | 10.304 ms | 1,590,102.1 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Overlap.PerpendicularAndEquivalentRectangles` | 36.690 µs | 6.974 µs |
| `Overlap.RotatedSquaresAndFalseEnvelopeMatches` | 1.432 ms | 143.982 µs |
| `Overlap.OrderedBatchesAndReferenceReuse` | 73.970 µs | 5.210 µs |
| `Overlap.SparseSelectionAndCartesianBlocks` | 38.001 µs | 150.000 ns |
| `Overlap.TranslatedRotatedBoxesMatchAnalyticFormula` | 3.632 ms | 135.176 µs |
| `Overlap.TranslationCannotEraseDifferentWidths` | 66.345 µs | 10.539 µs |
| `Overlap.TiledScoresMatchGeneralPolygonOverlay` | 13.160 ms | 582.298 µs |

</details>

<details>
<summary>obb_relations.cpp · 2 kernels · 5 scenarios</summary>

[Benchmark](../../../modules/geo/benches/obb_relations.cpp) · [Tests](../../../modules/geo/tests/obb_relations.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `OrientedEnvelopes/4096` | cpu | 315.538 µs | 22.703 µs | 315.520 µs | 12,981,008.2 |
| `OrientedEnvelopes/65536` | cpu | 5.376 ms | 450.380 µs | 5.376 ms | 12,189,385.6 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Relations.BoundsAndAreaUseDifferentAxes` | 36.900 µs | 772.000 ns |
| `Relations.MembershipExcludesEmptyPartsOfEnvelope` | 39.435 µs | 4.970 µs |
| `Relations.BatchedMembershipIncludesEdgesAndPreservesGuards` | 17.884 µs | 1.002 µs |
| `Relations.IntersectionCanHaveEightSides` | 195.710 µs | 18.916 µs |
| `Relations.CropReturnsActualPolygon` | 95.680 µs | 8.175 µs |

</details>

<details>
<summary>obb_validate.cpp · 2 kernels · 4 scenarios</summary>

[Benchmark](../../../modules/geo/benches/obb_validate.cpp) · [Tests](../../../modules/geo/tests/obb_validate.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `CheckOrientedBoxes/4096` | cpu | 11.705 µs | 750.970 ns | 11.704 µs | 349,944,328.8 |
| `CheckOrientedBoxes/65536` | cpu | 210.141 µs | 16.409 µs | 210.121 µs | 311,867,237.7 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Validate.PerRowDiagnosticsPreserveOrder` | 14.677 µs | 490.000 ns |
| `Validate.AngleWrapAndSideSwap` | 4.699 µs | 50.000 ns |
| `Validate.SquaresAndNearlyEqualSidesHaveDifferentPeriods` | 6.983 µs | 992.000 ns |
| `Validate.BatchesProtectSourcesAndGuardSlots` | 11.421 µs | 540.000 ns |

</details>

<details>
<summary>paths_clip.cpp · 2 kernels · 6 scenarios</summary>

[Benchmark](../../../modules/geo/benches/paths_clip.cpp) · [Tests](../../../modules/geo/tests/paths_clip.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ClipPolyline/4096` | cpu | 538.942 µs | 11.179 µs | 539.290 µs | 7,600,078.1 |
| `ClipPolyline/65536` | cpu | 7.883 ms | 158.999 µs | 7.893 ms | 8,313,755.5 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Clip.ExcursionSplitsPiecesWithOriginalParameters` | 9.789 µs | 761.000 ns |
| `Clip.TangencyRepeatsAndFaceContact` | 7.023 µs | 301.000 ns |
| `Clip.SpatialSlabAndSingletonAcrossGap` | 7.194 µs | 80.000 ns |
| `Clip.BoundsSizesAndEmptyPaths` | 15.229 µs | 2.345 µs |
| `Clip.InterpolatedCutsStayExactlyOnTheirDefiningFaces` | 1.061 ms | 29.906 µs |
| `Clip.NonDyadicCornerContactIsOneExactPosition` | 4.538 µs | 59.000 ns |

</details>

<details>
<summary>paths_distance.cpp · 2 kernels · 4 scenarios</summary>

[Benchmark](../../../modules/geo/benches/paths_distance.cpp) · [Tests](../../../modules/geo/tests/paths_distance.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `SkewEdges/4096` | cpu | 2.753 ms | 28.858 µs | 2.754 ms | 1,487,880.0 |
| `SkewEdges/65536` | cpu | 48.152 ms | 7.545 ms | 48.199 ms | 1,361,013.1 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Distance.SkewInteriorAndBoundaryMinima` | 15.900 µs | 1.853 µs |
| `Distance.ParallelTiesAndReversedOverlap` | 29.325 µs | 610.000 ns |
| `Distance.PointSegmentsAndBatchErrors` | 29.926 µs | 390.000 ns |
| `Distance.SpatialAlignedQueriesUseAllCoordinates` | 37.591 µs | 40.000 ns |

</details>

<details>
<summary>paths_intersect.cpp · 2 kernels · 4 scenarios</summary>

[Benchmark](../../../modules/geo/benches/paths_intersect.cpp) · [Tests](../../../modules/geo/tests/paths_intersect.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `IntersectEdges/4096` | cpu | 5.910 ms | 648.192 µs | 5.909 ms | 693,083.7 |
| `IntersectEdges/65536` | cpu | 99.877 ms | 4.467 ms | 99.888 ms | 656,167.0 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Intersect.ReversedOverlapAndEndpointContact` | 38.382 µs | 332.000 ns |
| `Intersect.ProperCrossingAndSpatialSkew` | 32.662 µs | 180.000 ns |
| `Intersect.PointSegmentsAndAlignedRows` | 36.789 µs | 401.000 ns |
| `Intersect.NearCancellationPreservesCrossing` | 17.833 µs | 170.000 ns |

</details>

<details>
<summary>paths_length.cpp · 2 kernels · 4 scenarios</summary>

[Benchmark](../../../modules/geo/benches/paths_length.cpp) · [Tests](../../../modules/geo/tests/paths_length.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `PolylineLength/4096` | cpu | 48.293 µs | 4.087 µs | 48.338 µs | 84,815,368.6 |
| `PolylineLength/65536` | cpu | 680.849 µs | 51.842 µs | 680.802 µs | 96,256,263.5 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Length.GapsRestartPrefixesWithoutJoiningRuns` | 16.471 µs | 150.000 ns |
| `Length.SpatialOpenPathAndEmptyCases` | 8.616 µs | 71.000 ns |
| `Length.ShortEdgesSurviveAndOverflowIsExplicit` | 8.225 µs | 51.000 ns |
| `Length.LargeBatchPreservesSourceAndPrefixGuards` | 33.747 ms | 526.315 µs |

</details>

<details>
<summary>paths_membership.cpp · 2 kernels · 1 scenarios</summary>

[Benchmark](../../../modules/geo/benches/paths_membership.cpp) · [Tests](../../../modules/geo/tests/paths_membership.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `EdgeMembership/4096` | cpu | 546.249 µs | 39.772 µs | 546.185 µs | 7,498,414.5 |
| `EdgeMembership/65536` | cpu | 8.850 ms | 378.206 µs | 8.850 ms | 7,405,073.5 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Membership.EndpointsAndPointSegments` | 16.331 µs | 20.000 ns |

</details>

<details>
<summary>paths_nearest.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../modules/geo/benches/paths_nearest.cpp) · [Tests](../../../modules/geo/tests/paths_nearest.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `NearestPathPoint/4096` | cpu | 294.079 µs | 35.009 µs | 294.063 µs | 13,928,242.2 |
| `NearestPathPoint/65536` | cpu | 4.404 ms | 214.807 µs | 4.404 ms | 14,880,366.8 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Nearest.EdgeProjectionAndJointTie` | 9.388 µs | 19.000 ns |
| `Nearest.GapCannotBecomeAnEdge` | 5.460 µs | 271.000 ns |
| `Nearest.RepeatedEndpointsAndInvalidTail` | 24.707 µs | 451.000 ns |

</details>

<details>
<summary>paths_project.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../modules/geo/benches/paths_project.cpp) · [Tests](../../../modules/geo/tests/paths_project.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ProjectPoints/4096` | cpu | 363.035 µs | 21.072 µs | 363.016 µs | 11,282,662.8 |
| `ProjectPoints/65536` | cpu | 6.065 ms | 468.935 µs | 6.063 ms | 10,805,887.4 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Project.SupportingLineAndSegmentHaveDifferentDomains` | 6.051 µs | 51.000 ns |
| `Project.SpatialAxisAndPointSegment` | 13.846 µs | 811.000 ns |
| `Project.ScaledDotProductsAndAlignedBatches` | 15.489 µs | 1.452 µs |

</details>

<details>
<summary>paths_simplify.cpp · 2 kernels · 5 scenarios</summary>

[Benchmark](../../../modules/geo/benches/paths_simplify.cpp) · [Tests](../../../modules/geo/tests/paths_simplify.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `SimplifyPath/4096` | cpu | 203.093 µs | 5.819 µs | 203.081 µs | 20,168,054.1 |
| `SimplifyPath/65536` | cpu | 3.158 ms | 84.197 µs | 3.161 ms | 20,750,972.7 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Simplify.StrictToleranceAndFirstFarthestTie` | 11.211 µs | 1.282 µs |
| `Simplify.BacktrackingAndCoincidentEndpoints` | 7.314 µs | 942.000 ns |
| `Simplify.GapsAndSpatialDeviationsKeepSourceIndices` | 6.963 µs | 882.000 ns |
| `Simplify.EveryRemovedVertexRespectsItsOwnChord` | 16.831 µs | 831.000 ns |
| `Simplify.RejectsInvalidWorkspaceAndTolerance` | 28.223 µs | 2.375 µs |

</details>

<details>
<summary>polys_boolean.cpp · 2 kernels · 6 scenarios</summary>

[Benchmark](../../../modules/geo/benches/polys_boolean.cpp) · [Tests](../../../modules/geo/tests/polys_boolean.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `SubtractHoles/256` | cpu | 5.595 ms | 183.081 µs | 5.595 ms | 45,753.0 |
| `SubtractHoles/4096` | cpu | 100.744 ms | 5.090 ms | 100.774 ms | 40,657.7 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Boolean.DifferenceCreatesHolesAndSeparatedParts` | 194.447 µs | 13.466 µs |
| `Boolean.TouchingEdgesAndPointsHaveNoSharedArea` | 221.408 µs | 6.823 µs |
| `Boolean.FractionalIntersectionPreservesSubpixelVertices` | 134.935 µs | 16.811 µs |
| `Boolean.EmptyOperandsAndMalformedShapes` | 124.605 µs | 8.846 µs |
| `Boolean.ClipSplitsConcaveRegionAndOpensHole` | 250.813 µs | 5.500 µs |
| `Boolean.IndependentCellMasksCheckAllFourOperations` | 829.636 µs | 3.456 µs |

</details>

<details>
<summary>polys_contains.cpp · 2 kernels · 4 scenarios</summary>

[Benchmark](../../../modules/geo/benches/polys_contains.cpp) · [Tests](../../../modules/geo/tests/polys_contains.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `TestRegionWithHole/1024` | cpu | 5.390 ms | 220.501 µs | 5.390 ms | 189,986.5 |
| `TestRegionWithHole/16384` | cpu | 83.557 ms | 7.886 ms | 83.558 ms | 196,081.4 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Contains.OuterAndInnerBoundariesHaveExplicitSemantics` | 113.644 µs | 802.000 ns |
| `Contains.BatchKeepsGuardsAndRejectsBadQueries` | 45.766 µs | 410.000 ns |
| `Contains.PolygonCoverageChecksEdgesAndHoles` | 134.534 µs | 701.000 ns |
| `Contains.IslandInsideAHoleIsFilled` | 43.612 µs | 109.000 ns |

</details>

<details>
<summary>polys_measure.cpp · 2 kernels · 4 scenarios</summary>

[Benchmark](../../../modules/geo/benches/polys_measure.cpp) · [Tests](../../../modules/geo/tests/polys_measure.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `RegionMoments/1024` | cpu | 3.822 ms | 210.356 µs | 3.822 ms | 267,931.4 |
| `RegionMoments/16384` | cpu | 59.880 ms | 1.710 ms | 59.881 ms | 273,611.8 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Measure.OffCenterHoleSubtractsAreaAndAddsPerimeter` | 43.492 µs | 20.000 ns |
| `Measure.DisconnectedCentroidIsAreaWeighted` | 15.950 µs | 60.000 ns |
| `Measure.EmptyAndUnrepresentableRegions` | 33.433 µs | 241.000 ns |
| `Measure.LargeOffsetPreservesFractionalCentroid` | 9.869 µs | 60.000 ns |

</details>

<details>
<summary>polys_minimum.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../modules/geo/benches/polys_minimum.cpp) · [Tests](../../../modules/geo/tests/polys_minimum.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `EncloseCloud/4096` | cpu | 277.984 µs | 18.755 µs | 277.962 µs | 14,734,672.5 |
| `EncloseCloud/65536` | cpu | 4.536 ms | 151.175 µs | 4.535 ms | 14,449,215.7 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Minimum.DiamondAndDegeneracies` | 36.639 µs | 2.044 µs |
| `Minimum.AllComponentsContribute` | 29.536 µs | 561.000 ns |

</details>

<details>
<summary>polys_overlap.cpp · 2 kernels · 6 scenarios</summary>

[Benchmark](../../../modules/geo/benches/polys_overlap.cpp) · [Tests](../../../modules/geo/tests/polys_overlap.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `RegionIoU/256` | cpu | 9.987 ms | 331.863 µs | 9.987 ms | 25,632.8 |
| `RegionIoU/4096` | cpu | 153.470 ms | 2.654 ms | 153.483 ms | 26,689.2 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Overlap.EqualSubpixelRegionsHaveUnitScoreWithoutSnappingNearMatches` | 96.462 µs | 1.042 µs |
| `Overlap.AreasAndScoresAreSymmetric` | 149.292 µs | 2.164 µs |
| `Overlap.HolesAndDisconnectedComponents` | 162.817 µs | 50.000 ns |
| `Overlap.ZeroUnionIsUndefinedAndBadGeometryStillFails` | 43.492 µs | 251.000 ns |
| `Overlap.AlignedAndReferenceBatchesKeepOrderAndGuards` | 238.380 µs | 531.000 ns |
| `Overlap.ManyCandidatesMatchIndependentRectangleFormula` | 4.758 ms | 52.179 µs |

</details>

<details>
<summary>polys_ring.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../modules/geo/benches/polys_ring.cpp) · [Tests](../../../modules/geo/tests/polys_ring.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ContourWinding/4096` | cpu | 7.565 ms | 220.710 µs | 7.566 ms | 541,423.8 |
| `ContourWinding/65536` | cpu | 118.081 ms | 1.143 ms | 118.091 ms | 555,011.1 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Ring.OpenAndExplicitClosureHaveTheSameArea` | 48.983 µs | 6.082 µs |
| `Ring.ConcavityAndLargeCoordinateOffsets` | 21.381 µs | 962.000 ns |
| `Ring.DegenerateAndNonfiniteInput` | 26.020 µs | 361.000 ns |

</details>

<details>
<summary>polys_validate.cpp · 2 kernels · 4 scenarios</summary>

[Benchmark](../../../modules/geo/benches/polys_validate.cpp) · [Tests](../../../modules/geo/tests/polys_validate.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `CheckHoleTopology/256` | cpu | 924.319 µs | 15.882 µs | 924.249 µs | 276,960.7 |
| `CheckHoleTopology/4096` | cpu | 13.741 ms | 464.423 µs | 13.741 ms | 298,095.3 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Validate.RingRolesAreExplicitAndInputIsPreserved` | 22.312 µs | 811.000 ns |
| `Validate.StructuralFailuresAreDistinct` | 7.504 µs | 100.000 ns |
| `Validate.SelfIntersectionHasDiagnosticAndNoImplicitRepair` | 33.333 µs | 360.000 ns |
| `Validate.RejectsInvalidHoleAndComponentRelationships` | 91.793 µs | 4.879 µs |

</details>

<details>
<summary>pred.cpp · 2 kernels · 4 scenarios</summary>

[Benchmark](../../../modules/geo/benches/pred.cpp) · [Tests](../../../modules/geo/tests/pred.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `NearCollinearSigns/4096` | cpu | 934.275 µs | 14.621 µs | 934.796 µs | 4,384,146.3 |
| `NearCollinearSigns/65536` | cpu | 14.845 ms | 46.488 µs | 14.844 ms | 4,414,682.7 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Predicates.ExactSignsAcrossExponentRange` | 1.279 ms | 7.844 µs |
| `Predicates.IntegerReference` | 104.237 µs | 391.000 ns |
| `Predicates.AlignedOutputsAndGuards` | 19.216 µs | 461.000 ns |
| `Signs.DegenerateAndSignedVolumes` | 20.138 µs | 331.000 ns |

</details>

<details>
<summary>warp_path.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../modules/geo/benches/warp_path.cpp) · [Tests](../../../modules/geo/tests/warp_path.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ClipProjectivePath/4096` | cpu | 1.224 ms | 14.884 µs | 1.224 ms | 3,346,777.4 |
| `ClipProjectivePath/65536` | cpu | 20.582 ms | 930.991 µs | 20.617 ms | 3,184,113.0 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `WarpPath.ProjectiveClippingUsesSourceParameters` | 8.677 µs | 340.000 ns |
| `WarpPath.GapsSeparateRunsWithoutConnectingAcrossInfinity` | 14.347 µs | 50.000 ns |

</details>

<details>
<summary>warp_region.cpp · 2 kernels · 5 scenarios</summary>

[Benchmark](../../../modules/geo/benches/warp_region.cpp) · [Tests](../../../modules/geo/tests/warp_region.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ShearRegions/4096` | cpu | 415.076 µs | 21.008 µs | 415.058 µs | 9,868,069.2 |
| `ShearRegions/65536` | cpu | 6.837 ms | 766.331 µs | 6.837 ms | 9,585,640.0 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `WarpRegion.ShearNeedsTheFullQuadrilateral` | 79.300 µs | 3.877 µs |
| `WarpRegion.TwelveObjectsKeepTheirSourceIndices` | 69.461 µs | 3.336 µs |
| `WarpRegion.OrientedBoxesAndQuarterTurns` | 107.112 µs | 4.859 µs |
| `WarpRegion.ReflectionKeepsHoleRolesAndObjectSlots` | 168.588 µs | 20.929 µs |
| `WarpRegion.HorizonCheckedPerConnectedComponent` | 51.928 µs | 1.643 µs |

</details>

<details>
<summary>warp_spatial.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../modules/geo/benches/warp_spatial.cpp) · [Tests](../../../modules/geo/tests/warp_spatial.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `TransformCuboids/4096` | cpu | 984.537 µs | 42.636 µs | 984.576 µs | 4,160,330.1 |
| `TransformCuboids/65536` | cpu | 16.696 ms | 1.071 ms | 16.696 ms | 3,925,270.8 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `WarpSpatial.ReflectedMillimetersPreserveAllEightPhysicalCorners` | 20.900 µs | 261.000 ns |
| `WarpSpatial.SegmentTranslationAndScale` | 2.675 µs | 20.000 ns |

</details>

## Earlier measurements
<!-- current:end -->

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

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
| `ClipDetections/4096` | cpu | 42.075 µs | 1.806 µs | 42.069 µs | 97,349,636.7 |
| `ClipDetections/65536` | cpu | 818.025 µs | 47.654 µs | 817.993 µs | 80,114,885.1 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Clip.RetainsAllPositionsAndSourceCoordinates` | 5.040 µs | 321.000 ns |
| `Clip.OffsetWindowAndExtremeExtents` | 4.067 µs | 400.000 ns |
| `Clip.RejectsInvalidWindowOrRow` | 12.884 µs | 632.000 ns |

</details>

<details>
<summary>boxes_convert.cpp · 2 kernels · 7 scenarios</summary>

[Benchmark](../../../modules/geo/benches/boxes_convert.cpp) · [Tests](../../../modules/geo/tests/boxes_convert.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ConvertDetections/4096` | cpu | 21.210 µs | 2.247 µs | 21.208 µs | 193,118,643.9 |
| `ConvertDetections/65536` | cpu | 438.644 µs | 21.575 µs | 438.604 µs | 149,405,867.2 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Convert.AllSixDirectionsMatchKnownCoordinates` | 10.370 µs | 721.000 ns |
| `Convert.FractionalCoordinatesKeepTheirUnits` | 4.097 µs | 111.000 ns |
| `Convert.EmptyAndMismatchedBatches` | 9.498 µs | 591.000 ns |
| `Convert.PreservesInputAndGuardRows` | 28.103 ms | 633.355 µs |
| `Convert.RejectsInvalidRowsAndNonfiniteFields` | 48.231 µs | 4.358 µs |
| `Convert.DistinguishesOverflowAndCollapsedEdges` | 17.773 µs | 1.783 µs |
| `Convert.DirectCenterConversionPreservesSmallExtents` | 3.817 µs | 462.000 ns |

</details>

<details>
<summary>boxes_measure.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../modules/geo/benches/boxes_measure.cpp) · [Tests](../../../modules/geo/tests/boxes_measure.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `MeasureBoxes/64` | cpu | 644.487 ns | 46.953 ns | 644.379 ns | 99,303,733.6 |
| `MeasureBoxes/4096` | cpu | 44.832 µs | 4.495 µs | 44.825 µs | 91,363,985.8 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Measure.ExactFractionalSizesAndNegativeOrigin` | 5.240 µs | 581.000 ns |
| `Measure.DoesNotRequireRepresentableCorners` | 4.058 µs | 311.000 ns |
| `Measure.RejectsInvalidAndOutOfRangeMeasurements` | 20.098 µs | 1.813 µs |

</details>

<details>
<summary>boxes_overlap.cpp · 2 kernels · 4 scenarios</summary>

[Benchmark](../../../modules/geo/benches/boxes_overlap.cpp) · [Tests](../../../modules/geo/tests/boxes_overlap.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ScoreProposals/4096` | cpu | 67.983 µs | 6.467 µs | 67.976 µs | 60,249,995.1 |
| `ScoreProposals/65536` | cpu | 1.189 ms | 52.288 µs | 1.189 ms | 55,120,777.5 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Overlap.IntersectionUnionAndIoU` | 5.421 µs | 752.000 ns |
| `Overlap.MatchesCellCountsForEveryRectangleOnThreeByThreeGrid` | 545.490 µs | 23.885 µs |
| `Overlap.AlignedAndOneToManyHaveIndependentLayouts` | 20.238 µs | 1.212 µs |
| `Overlap.DistinguishesIntermediateAndActualOverflow` | 11.763 µs | 121.000 ns |

</details>

<details>
<summary>boxes_pairs.cpp · 2 kernels · 5 scenarios</summary>

[Benchmark](../../../modules/geo/benches/boxes_pairs.cpp) · [Tests](../../../modules/geo/tests/boxes_pairs.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `GatherOverlaps/4096` | cpu | 121.613 µs | 9.328 µs | 121.602 µs | 33,680,559.4 |
| `GatherOverlaps/65536` | cpu | 1.806 ms | 65.089 µs | 1.806 ms | 36,295,355.0 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Pairs.ReorderedAndRepeatedIndices` | 6.813 µs | 351.000 ns |
| `Pairs.ExplicitRectangularBlocksAndSlices` | 11.392 µs | 140.000 ns |
| `Pairs.EmptyAndIncorrectOutputSizes` | 11.482 µs | 251.000 ns |
| `Pairs.RejectsInvalidIndicesBeforeAccess` | 11.131 µs | 281.000 ns |
| `Pairs.SparseSelectionOnlyVisitsReferencedBoxes` | 2.881 ms | 26.459 µs |

</details>

<details>
<summary>boxes_relations.cpp · 2 kernels · 4 scenarios</summary>

[Benchmark](../../../modules/geo/benches/boxes_relations.cpp) · [Tests](../../../modules/geo/tests/boxes_relations.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `FilterCenters/4096` | cpu | 28.825 µs | 2.675 µs | 28.822 µs | 142,097,053.1 |
| `FilterCenters/65536` | cpu | 493.374 µs | 21.090 µs | 493.372 µs | 132,832,392.1 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Relations.HalfOpenMembership` | 7.434 µs | 420.000 ns |
| `Relations.CornerEdgeAndGap` | 6.171 µs | 69.000 ns |
| `Relations.ContainmentAndPartialOverlap` | 4.929 µs | 340.000 ns |
| `Relations.RejectsInvalidGeometry` | 25.318 µs | 2.796 µs |

</details>

<details>
<summary>boxes_scale.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../modules/geo/benches/boxes_scale.cpp) · [Tests](../../../modules/geo/tests/boxes_scale.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `NormalizeBoxes/4096` | cpu | 37.947 µs | 1.261 µs | 37.944 µs | 107,940,573.2 |
| `NormalizeBoxes/65536` | cpu | 637.377 µs | 11.394 µs | 637.357 µs | 102,821,465.2 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Scale.NonSquareAllRepresentations` | 13.506 µs | 1.143 µs |
| `Scale.RejectsInvalidDimensionsAndLossOfExtent` | 45.707 µs | 6.804 µs |
| `Scale.RejectsOverlapBeforeWritingAndAcceptsAdjacentBuffers` | 25.488 µs | 2.404 µs |

</details>

<details>
<summary>boxes_validate.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../modules/geo/benches/boxes_validate.cpp) · [Tests](../../../modules/geo/tests/boxes_validate.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `CheckDetections/4096` | cpu | 13.352 µs | 511.163 ns | 13.350 µs | 306,776,701.5 |
| `CheckDetections/65536` | cpu | 220.276 µs | 6.986 µs | 220.255 µs | 297,518,102.8 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Validate.KeepsMalformedAndOutsideRowsDistinct` | 8.636 µs | 541.000 ns |
| `Validate.BoundsRespectEachRepresentationAndWindowOrigin` | 19.177 µs | 2.174 µs |
| `Validate.TinyPositiveExtentsAtAnExclusiveBoundaryAreOutside` | 4.609 µs | 501.000 ns |

</details>

<details>
<summary>boxes_windows.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../modules/geo/benches/boxes_windows.cpp) · [Tests](../../../modules/geo/tests/boxes_windows.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `TileVisibility/4096` | cpu | 37.712 µs | 4.105 µs | 37.707 µs | 108,611,913.4 |
| `TileVisibility/65536` | cpu | 696.464 µs | 26.846 µs | 696.399 µs | 94,098,228.5 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Windows.RetainsSourceSlotsAcrossDisjointCrops` | 10.661 µs | 162.000 ns |
| `Windows.SeparatesBoundaryFromHalfOpenMembership` | 3.737 µs | 250.000 ns |

</details>

<details>
<summary>camera_lens.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../modules/geo/benches/camera_lens.cpp) · [Tests](../../../modules/geo/tests/camera_lens.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `DistortBrownRays/4096` | cpu | 48.923 µs | 2.223 µs | 48.916 µs | 83,723,246.2 |
| `DistortBrownRays/65536` | cpu | 743.379 µs | 37.744 µs | 743.305 µs | 88,159,581.6 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Lens.BrownRadialAndTangentialControl` | 7.104 µs | 29.000 ns |
| `Lens.EquidistantAndPolynomialFisheye` | 20.729 µs | 501.000 ns |
| `Projection.ControlPointsResizeAndVisibility` | 29.185 µs | 20.000 ns |

</details>

<details>
<summary>camera_stereo.cpp · 2 kernels · 4 scenarios</summary>

[Benchmark](../../../modules/geo/benches/camera_stereo.cpp) · [Tests](../../../modules/geo/tests/camera_stereo.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `DepthMillimeters/4096` | cpu | 24.356 µs | 108.692 ns | 24.350 µs | 168,172,322.3 |
| `DepthMillimeters/65536` | cpu | 391.663 µs | 15.113 µs | 391.882 µs | 167,327,422.2 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Depth.UnitScaleMissingAndDisparity` | 9.989 µs | 0.000 ns |
| `Depth.RetainsSparseInputRows` | 4.449 µs | 81.000 ns |
| `Stereo.KnownBaselineTriangulationAndResidual` | 17.172 µs | 20.000 ns |
| `Stereo.ObliqueBaselineAndRotatedRightCamera` | 6.763 µs | 20.000 ns |

</details>

<details>
<summary>coords_distance.cpp · 2 kernels · 6 scenarios</summary>

[Benchmark](../../../modules/geo/benches/coords_distance.cpp) · [Tests](../../../modules/geo/tests/coords_distance.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `Measure3DOffsets/4096` | cpu | 62.765 µs | 16.813 µs | 62.781 µs | 65,259,223.9 |
| `Measure3DOffsets/65536` | cpu | 924.829 µs | 178.118 µs | 924.783 µs | 70,862,856.8 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Distance.KnownOffsetsInTwoAndThreeDimensions` | 3.126 µs | 60.000 ns |
| `Distance.AlignedMasksDistinguishMissingFromZero` | 5.711 µs | 291.000 ns |
| `Distance.SpatialAlignedAndReferenceRows` | 4.408 µs | 130.000 ns |
| `Distance.ExtremeFiniteNormsAndTrueOverflow` | 12.434 µs | 170.000 ns |
| `Distance.ValidatesBothSidesEvenAcrossGaps` | 26.330 µs | 1.392 µs |
| `Distance.MaskedSpatialRowsNeverEnterArithmetic` | 9.237 µs | 2.074 µs |

</details>

<details>
<summary>coords_extrema.cpp · 2 kernels · 4 scenarios</summary>

[Benchmark](../../../modules/geo/benches/coords_extrema.cpp) · [Tests](../../../modules/geo/tests/coords_extrema.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `CloudExtrema/4096` | cpu | 19.467 µs | 3.723 µs | 19.483 µs | 210,406,176.9 |
| `CloudExtrema/65536` | cpu | 285.975 µs | 21.088 µs | 285.952 µs | 229,166,521.0 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Extrema.IndependentAxesRetainFirstOriginalIndices` | 5.080 µs | 511.000 ns |
| `Extrema.SpatialRangeStartsAfterGapAndAllowsFlatAxis` | 3.537 µs | 20.000 ns |
| `Extrema.EmptyAllMissingAndSingleton` | 3.096 µs | 160.000 ns |
| `Extrema.RejectsInvalidRowsAndMasks` | 14.788 µs | 801.000 ns |

</details>

<details>
<summary>coords_nearest.cpp · 2 kernels · 7 scenarios</summary>

[Benchmark](../../../modules/geo/benches/coords_nearest.cpp) · [Tests](../../../modules/geo/tests/coords_nearest.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `NearestLandmark/4096` | cpu | 48.012 µs | 3.064 µs | 48.006 µs | 85,311,434.4 |
| `NearestLandmark/65536` | cpu | 812.497 µs | 157.767 µs | 813.073 µs | 80,659,940.5 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Nearest.SkipsMissingRowsAndKeepsFirstTie` | 3.937 µs | 60.000 ns |
| `Nearest.ZChangesWinnerAndDuplicatesKeepFirstIndex` | 3.978 µs | 120.000 ns |
| `Nearest.EmptyAndAllMissingHaveNoResult` | 2.685 µs | 140.000 ns |
| `Nearest.TinyAndHugeDistancesRemainDistinct` | 3.466 µs | 0.000 ns |
| `Nearest.RejectsInvalidRowsAfterExactMatch` | 14.737 µs | 140.000 ns |
| `Nearest.OverflowOnlyFailsWhenNoFiniteDistanceCanWin` | 8.045 µs | 1.353 µs |
| `Nearest.SlicedCandidatesPreserveGlobalIndexAcrossTies` | 7.514 µs | 2.405 µs |

</details>

<details>
<summary>coords_permute.cpp · 2 kernels · 5 scenarios</summary>

[Benchmark](../../../modules/geo/benches/coords_permute.cpp) · [Tests](../../../modules/geo/tests/coords_permute.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ReverseLandmarks/4096` | cpu | 8.884 µs | 302.970 ns | 8.883 µs | 461,068,333.1 |
| `ReverseLandmarks/65536` | cpu | 219.021 µs | 30.973 µs | 218.812 µs | 299,221,934.5 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Permute.ThreeCycleCarriesMissingCoordinatesAndMask` | 13.716 µs | 1.363 µs |
| `Permute.SwappingLandmarksDoesNotReflectGeometry` | 4.017 µs | 60.000 ns |
| `Permute.RejectsDuplicatesAndOutOfRangeIndices` | 13.445 µs | 401.000 ns |
| `Permute.RequiresMatchingLengthsBeforeWriting` | 20.859 µs | 511.000 ns |
| `Permute.RejectsAliasingBeforeUsingMaskAsScratch` | 16.141 µs | 301.000 ns |

</details>

<details>
<summary>coords_validate.cpp · 2 kernels · 4 scenarios</summary>

[Benchmark](../../../modules/geo/benches/coords_validate.cpp) · [Tests](../../../modules/geo/tests/coords_validate.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `CheckLandmarks/4096` | cpu | 2.798 µs | 166.022 ns | 2.800 µs | 1,464,019,189.8 |
| `CheckLandmarks/65536` | cpu | 49.414 µs | 1.220 µs | 49.410 µs | 1,326,256,736.0 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Validate.OriginMissingAndInvalidKeepTheirSlots` | 4.498 µs | 170.000 ns |
| `Validate.InspectsZAndAcceptsEmptyBatches` | 3.316 µs | 110.000 ns |
| `Validate.RejectsInvalidMaskAndOutputContracts` | 19.407 µs | 441.000 ns |
| `Validate.LargeBatchPreservesInputAndGuardRows` | 27.667 ms | 1.787 ms |

</details>

<details>
<summary>coords_vector.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../modules/geo/benches/coords_vector.cpp) · [Tests](../../../modules/geo/tests/coords_vector.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `DisplacementNorms/4096` | cpu | 67.099 µs | 16.641 µs | 67.175 µs | 61,043,879.4 |
| `DisplacementNorms/65536` | cpu | 1.277 ms | 303.082 µs | 1.277 ms | 51,313,085.2 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Vectors.PositionAndDisplacementHaveDistinctSemantics` | 7.053 µs | 591.000 ns |
| `Vectors.NormalizationHandlesExtremeScales` | 27.001 µs | 521.000 ns |
| `PresenceContract.RejectsInvalidFlagsAndIndices` | 10.560 µs | 551.000 ns |

</details>

<details>
<summary>cuboids_shape.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../modules/geo/benches/cuboids_shape.cpp) · [Tests](../../../modules/geo/tests/cuboids_shape.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `Volume3D/4096` | cpu | 48.436 µs | 12.276 µs | 48.432 µs | 84,564,704.5 |
| `Volume3D/65536` | cpu | 857.933 µs | 58.502 µs | 857.902 µs | 76,388,287.6 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Cuboid.FullExtentsBoundaryAndBatch` | 40.858 µs | 703.000 ns |
| `Cuboid.TiltChangesBothFootprintAndMembership` | 88.247 µs | 932.000 ns |
| `Cuboid.GeneralProjectionMatchesSumOfProjectedFaces` | 22.021 µs | 2.053 µs |

</details>

<details>
<summary>cuboids_solid.cpp · 2 kernels · 4 scenarios</summary>

[Benchmark](../../../modules/geo/benches/cuboids_solid.cpp) · [Tests](../../../modules/geo/tests/cuboids_solid.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ClipHalfSolid/256` | cpu | 313.947 µs | 15.763 µs | 325.458 µs | 815,424.5 |
| `ClipHalfSolid/4096` | cpu | 5.165 ms | 191.496 µs | 5.165 ms | 793,032.5 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Solid.PlaneCapsAndContacts` | 61.586 µs | 4.839 µs |
| `Solid.AnalyticTiltAndCommonRigidMotion` | 199.546 µs | 7.764 µs |
| `Solid.ContactsContainmentAndScores` | 19.316 µs | 852.000 ns |
| `Solid.GeneralRotationsSymmetryAndIndependentSlices` | 50.769 ms | 439.791 µs |

</details>

<details>
<summary>frames.cpp · 4 kernels · 5 scenarios</summary>

[Benchmark](../../../modules/geo/benches/frames.cpp) · [Tests](../../../modules/geo/tests/frames.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `BuildOrthonormalFrames/4096` | cpu | 564.437 µs | 126.344 µs | 564.414 µs | 7,256,793.6 |
| `BuildOrthonormalFrames/65536` | cpu | 6.940 ms | 385.164 µs | 6.940 ms | 9,443,688.3 |
| `TransformSensorBatch/262144/1` | cpu | 4.388 ms | 39.222 µs | 4.388 ms | 59,740,778.6 |
| `TransformSensorBatch/262144/100` | cpu | 5.106 ms | 168.133 µs | 5.106 ms | 51,341,533.5 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Rotation.OrthonormalColumnsAndHalfTurns` | 21.481 µs | 1.894 µs |
| `Pose.KnownLidarRigCameraChain` | 13.937 µs | 100.000 ns |
| `Pose.HandAndBatch` | 12.975 µs | 270.000 ns |
| `Pose.InterpolationRequiresComparableFramesAndTimes` | 11.461 µs | 90.000 ns |
| `Pose.DestinationScaleKeepsHandednessAndOverflowChecks` | 12.704 µs | 290.000 ns |

</details>

<details>
<summary>grid.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../modules/geo/benches/grid.cpp) · [Tests](../../../modules/geo/tests/grid.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `LocateVoxelBatch/4096` | cpu | 77.152 µs | 2.545 µs | 77.212 µs | 53,090,106.1 |
| `LocateVoxelBatch/65536` | cpu | 1.268 ms | 21.287 µs | 1.268 ms | 51,672,991.4 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Grid.HalfOpenBoundariesAndNegativeOrigin` | 11.952 µs | 250.000 ns |
| `Grid.RowMajorOrderAndLargeSparseIndices` | 19.887 µs | 2.434 µs |
| `Grid.OrientedSectionsPreservePhysicalSpacing` | 13.516 µs | 361.000 ns |

</details>

<details>
<summary>maps.cpp · 2 kernels · 5 scenarios</summary>

[Benchmark](../../../modules/geo/benches/maps.cpp) · [Tests](../../../modules/geo/tests/maps.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `MapPixelCenters/4096` | cpu | 45.389 µs | 2.055 µs | 45.386 µs | 90,241,997.7 |
| `MapPixelCenters/65536` | cpu | 953.631 µs | 119.233 µs | 953.555 µs | 68,722,579.2 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Matrix.CompositionInApplicationOrderAndInverse` | 15.299 µs | 491.000 ns |
| `Matrix.HomogeneousSignAndBatch` | 23.785 µs | 2.154 µs |
| `Matrix.InvalidAndScaledInputs` | 28.244 µs | 1.734 µs |
| `Pixels.HalfPixelAndEdgeConventions` | 14.427 µs | 1.913 µs |
| `Pixels.ExactIntegerFitAndAsymmetricPadding` | 22.532 µs | 1.072 µs |

</details>

<details>
<summary>mesh_query.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../modules/geo/benches/mesh_query.cpp) · [Tests](../../../modules/geo/tests/mesh_query.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `CastSurfaceRays/4096` | cpu | 553.412 µs | 27.918 µs | 553.392 µs | 7,401,362.9 |
| `CastSurfaceRays/65536` | cpu | 8.187 ms | 174.123 µs | 8.187 ms | 8,004,399.4 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `SurfaceQuery.RayDistanceBoundaryAndMisses` | 19.567 µs | 291.000 ns |
| `SurfaceQuery.OrthogonalEdgeAndVertexProjections` | 14.697 µs | 1.813 µs |
| `SurfaceQuery.SpatialIndexKeepsFirstSourceFace` | 1.291 ms | 4.979 µs |

</details>

<details>
<summary>mesh_surface.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../modules/geo/benches/mesh_surface.cpp) · [Tests](../../../modules/geo/tests/mesh_surface.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `TriangleAreas/4096` | cpu | 135.131 µs | 19.383 µs | 135.117 µs | 30,311,242.1 |
| `TriangleAreas/65536` | cpu | 2.009 ms | 265.138 µs | 2.008 ms | 32,628,186.6 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Surface.PhysicalAreaAndWinding` | 20.108 µs | 1.693 µs |
| `Surface.InvalidIndexAndGeometry` | 35.657 µs | 671.000 ns |

</details>

<details>
<summary>mesh_voxels.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../modules/geo/benches/mesh_voxels.cpp) · [Tests](../../../modules/geo/tests/mesh_voxels.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `VoxelizeFaces/256` | cpu | 402.301 µs | 13.337 µs | 402.266 µs | 636,339.7 |
| `VoxelizeFaces/4096` | cpu | 6.729 ms | 568.141 µs | 6.729 ms | 608,719.4 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Voxels.ClosedCellsAndTriangleSeparation` | 71.565 µs | 922.000 ns |
| `Voxels.SparseOrientedGridRejectsWholeBlocks` | 32.822 µs | 111.000 ns |
| `Voxels.ObliquePlaneCutsOnlySevenCells` | 15.540 µs | 291.000 ns |

</details>

<details>
<summary>obb_corners.cpp · 2 kernels · 6 scenarios</summary>

[Benchmark](../../../modules/geo/benches/obb_corners.cpp) · [Tests](../../../modules/geo/tests/obb_corners.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `OrientedCorners/4096` | cpu | 377.874 µs | 28.224 µs | 377.827 µs | 10,839,597.5 |
| `OrientedCorners/65536` | cpu | 6.119 ms | 266.274 µs | 6.124 ms | 10,710,538.5 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Corners.WidthFirstAndFourQuarterTurns` | 11.863 µs | 41.000 ns |
| `Corners.RotatedUnequalSidesMatchThreeFourFiveTriangle` | 4.859 µs | 11.000 ns |
| `Corners.AllCyclicOrdersAndBothWindingsRecoverTheSameBox` | 87.275 µs | 30.000 ns |
| `Corners.ExactRecognitionNeverRepairsOrFits` | 647.382 µs | 9.347 µs |
| `Corners.CheckRangeAndBatchContracts` | 23.284 µs | 190.000 ns |
| `Corners.LargeAnglesKeepTheRepresentedDirection` | 13.586 µs | 210.000 ns |

</details>

<details>
<summary>obb_fit.cpp · 2 kernels · 5 scenarios</summary>

[Benchmark](../../../modules/geo/benches/obb_fit.cpp) · [Tests](../../../modules/geo/tests/obb_fit.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `FitPointCloud/4096` | cpu | 277.706 µs | 10.459 µs | 277.688 µs | 14,749,426.8 |
| `FitPointCloud/65536` | cpu | 4.795 ms | 110.171 µs | 4.794 ms | 13,668,776.2 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Fit.RotatedHullIgnoresRepeatedAndInteriorPoints` | 39.875 µs | 2.905 µs |
| `Fit.ExplicitlyLossyForConcavityHolesAndSeparatedParts` | 87.275 µs | 2.085 µs |
| `Fit.DegeneracyAndBadInputsHaveDistinctResults` | 48.632 µs | 321.000 ns |
| `Fit.LargeTranslationAndExponentRange` | 43.502 µs | 130.000 ns |
| `Fit.IndependentExhaustiveReferenceAndEnclosure` | 3.745 ms | 83.758 µs |

</details>

<details>
<summary>obb_overlap.cpp · 2 kernels · 7 scenarios</summary>

[Benchmark](../../../modules/geo/benches/obb_overlap.cpp) · [Tests](../../../modules/geo/tests/obb_overlap.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `RotatedIoU/1024` | cpu | 700.575 µs | 13.972 µs | 700.509 µs | 1,461,655.6 |
| `RotatedIoU/16384` | cpu | 10.754 ms | 412.916 µs | 10.761 ms | 1,523,493.1 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Overlap.PerpendicularAndEquivalentRectangles` | 39.915 µs | 711.000 ns |
| `Overlap.RotatedSquaresAndFalseEnvelopeMatches` | 1.738 ms | 114.867 µs |
| `Overlap.OrderedBatchesAndReferenceReuse` | 93.797 µs | 14.767 µs |
| `Overlap.SparseSelectionAndCartesianBlocks` | 49.643 µs | 8.977 µs |
| `Overlap.TranslatedRotatedBoxesMatchAnalyticFormula` | 4.101 ms | 500.275 µs |
| `Overlap.TranslationCannotEraseDifferentWidths` | 77.366 µs | 1.833 µs |
| `Overlap.TiledScoresMatchGeneralPolygonOverlay` | 16.386 ms | 163.679 µs |

</details>

<details>
<summary>obb_relations.cpp · 2 kernels · 5 scenarios</summary>

[Benchmark](../../../modules/geo/benches/obb_relations.cpp) · [Tests](../../../modules/geo/tests/obb_relations.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `OrientedEnvelopes/4096` | cpu | 348.474 µs | 20.505 µs | 348.448 µs | 11,754,107.7 |
| `OrientedEnvelopes/65536` | cpu | 5.593 ms | 244.306 µs | 5.599 ms | 11,716,884.6 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Relations.BoundsAndAreaUseDifferentAxes` | 40.646 µs | 5.961 µs |
| `Relations.MembershipExcludesEmptyPartsOfEnvelope` | 49.003 µs | 12.374 µs |
| `Relations.BatchedMembershipIncludesEdgesAndPreservesGuards` | 21.581 µs | 3.908 µs |
| `Relations.IntersectionCanHaveEightSides` | 233.891 µs | 19.507 µs |
| `Relations.CropReturnsActualPolygon` | 114.466 µs | 8.657 µs |

</details>

<details>
<summary>obb_validate.cpp · 2 kernels · 4 scenarios</summary>

[Benchmark](../../../modules/geo/benches/obb_validate.cpp) · [Tests](../../../modules/geo/tests/obb_validate.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `CheckOrientedBoxes/4096` | cpu | 13.853 µs | 1.175 µs | 13.851 µs | 295,682,112.2 |
| `CheckOrientedBoxes/65536` | cpu | 262.622 µs | 9.974 µs | 262.608 µs | 249,545,362.8 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Validate.PerRowDiagnosticsPreserveOrder` | 19.497 µs | 1.012 µs |
| `Validate.AngleWrapAndSideSwap` | 6.122 µs | 39.000 ns |
| `Validate.SquaresAndNearlyEqualSidesHaveDifferentPeriods` | 9.458 µs | 100.000 ns |
| `Validate.BatchesProtectSourcesAndGuardSlots` | 15.359 µs | 962.000 ns |

</details>

<details>
<summary>paths_clip.cpp · 2 kernels · 6 scenarios</summary>

[Benchmark](../../../modules/geo/benches/paths_clip.cpp) · [Tests](../../../modules/geo/tests/paths_clip.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ClipPolyline/4096` | cpu | 545.908 µs | 30.091 µs | 545.879 µs | 7,503,092.2 |
| `ClipPolyline/65536` | cpu | 8.977 ms | 494.590 µs | 8.977 ms | 7,300,107.1 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Clip.ExcursionSplitsPiecesWithOriginalParameters` | 9.208 µs | 542.000 ns |
| `Clip.TangencyRepeatsAndFaceContact` | 6.853 µs | 621.000 ns |
| `Clip.SpatialSlabAndSingletonAcrossGap` | 6.973 µs | 601.000 ns |
| `Clip.BoundsSizesAndEmptyPaths` | 15.529 µs | 1.062 µs |
| `Clip.InterpolatedCutsStayExactlyOnTheirDefiningFaces` | 1.256 ms | 150.283 µs |
| `Clip.NonDyadicCornerContactIsOneExactPosition` | 6.231 µs | 440.000 ns |

</details>

<details>
<summary>paths_distance.cpp · 2 kernels · 4 scenarios</summary>

[Benchmark](../../../modules/geo/benches/paths_distance.cpp) · [Tests](../../../modules/geo/tests/paths_distance.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `SkewEdges/4096` | cpu | 2.960 ms | 158.955 µs | 2.959 ms | 1,384,015.8 |
| `SkewEdges/65536` | cpu | 47.724 ms | 1.293 ms | 47.724 ms | 1,373,237.7 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Distance.SkewInteriorAndBoundaryMinima` | 17.834 µs | 922.000 ns |
| `Distance.ParallelTiesAndReversedOverlap` | 33.554 µs | 3.728 µs |
| `Distance.PointSegmentsAndBatchErrors` | 34.716 µs | 1.553 µs |
| `Distance.SpatialAlignedQueriesUseAllCoordinates` | 47.259 µs | 3.807 µs |

</details>

<details>
<summary>paths_intersect.cpp · 2 kernels · 4 scenarios</summary>

[Benchmark](../../../modules/geo/benches/paths_intersect.cpp) · [Tests](../../../modules/geo/tests/paths_intersect.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `IntersectEdges/4096` | cpu | 6.132 ms | 234.558 µs | 6.132 ms | 667,948.6 |
| `IntersectEdges/65536` | cpu | 99.316 ms | 2.213 ms | 99.330 ms | 659,875.4 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Intersect.ReversedOverlapAndEndpointContact` | 43.813 µs | 20.000 ns |
| `Intersect.ProperCrossingAndSpatialSkew` | 44.504 µs | 3.196 µs |
| `Intersect.PointSegmentsAndAlignedRows` | 47.269 µs | 5.440 µs |
| `Intersect.NearCancellationPreservesCrossing` | 20.389 µs | 120.000 ns |

</details>

<details>
<summary>paths_length.cpp · 2 kernels · 4 scenarios</summary>

[Benchmark](../../../modules/geo/benches/paths_length.cpp) · [Tests](../../../modules/geo/tests/paths_length.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `PolylineLength/4096` | cpu | 48.658 µs | 4.705 µs | 48.654 µs | 84,179,302.5 |
| `PolylineLength/65536` | cpu | 780.963 µs | 37.447 µs | 780.952 µs | 83,916,954.4 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Length.GapsRestartPrefixesWithoutJoiningRuns` | 18.716 µs | 422.000 ns |
| `Length.SpatialOpenPathAndEmptyCases` | 10.530 µs | 821.000 ns |
| `Length.ShortEdgesSurviveAndOverflowIsExplicit` | 9.558 µs | 150.000 ns |
| `Length.LargeBatchPreservesSourceAndPrefixGuards` | 42.375 ms | 1.645 ms |

</details>

<details>
<summary>paths_membership.cpp · 2 kernels · 1 scenarios</summary>

[Benchmark](../../../modules/geo/benches/paths_membership.cpp) · [Tests](../../../modules/geo/tests/paths_membership.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `EdgeMembership/4096` | cpu | 600.403 µs | 6.989 µs | 600.335 µs | 6,822,081.6 |
| `EdgeMembership/65536` | cpu | 9.424 ms | 159.680 µs | 9.423 ms | 6,954,376.2 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Membership.EndpointsAndPointSegments` | 23.124 µs | 470.000 ns |

</details>

<details>
<summary>paths_nearest.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../modules/geo/benches/paths_nearest.cpp) · [Tests](../../../modules/geo/tests/paths_nearest.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `NearestPathPoint/4096` | cpu | 312.058 µs | 5.752 µs | 312.037 µs | 13,125,775.6 |
| `NearestPathPoint/65536` | cpu | 5.164 ms | 692.975 µs | 5.164 ms | 12,691,865.1 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Nearest.EdgeProjectionAndJointTie` | 13.125 µs | 1.633 µs |
| `Nearest.GapCannotBecomeAnEdge` | 7.204 µs | 501.000 ns |
| `Nearest.RepeatedEndpointsAndInvalidTail` | 36.810 µs | 831.000 ns |

</details>

<details>
<summary>paths_project.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../modules/geo/benches/paths_project.cpp) · [Tests](../../../modules/geo/tests/paths_project.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ProjectPoints/4096` | cpu | 414.924 µs | 40.654 µs | 414.860 µs | 9,871,681.1 |
| `ProjectPoints/65536` | cpu | 6.271 ms | 425.276 µs | 6.271 ms | 10,450,480.3 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Project.SupportingLineAndSegmentHaveDifferentDomains` | 8.086 µs | 1.231 µs |
| `Project.SpatialAxisAndPointSegment` | 22.162 µs | 400.000 ns |
| `Project.ScaledDotProductsAndAlignedBatches` | 23.013 µs | 1.113 µs |

</details>

<details>
<summary>paths_simplify.cpp · 2 kernels · 5 scenarios</summary>

[Benchmark](../../../modules/geo/benches/paths_simplify.cpp) · [Tests](../../../modules/geo/tests/paths_simplify.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `SimplifyPath/4096` | cpu | 216.933 µs | 12.269 µs | 216.914 µs | 18,881,390.6 |
| `SimplifyPath/65536` | cpu | 3.509 ms | 176.632 µs | 3.509 ms | 18,676,776.2 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Simplify.StrictToleranceAndFirstFarthestTie` | 15.098 µs | 2.875 µs |
| `Simplify.BacktrackingAndCoincidentEndpoints` | 11.081 µs | 631.000 ns |
| `Simplify.GapsAndSpatialDeviationsKeepSourceIndices` | 10.520 µs | 2.755 µs |
| `Simplify.EveryRemovedVertexRespectsItsOwnChord` | 27.152 µs | 7.866 µs |
| `Simplify.RejectsInvalidWorkspaceAndTolerance` | 39.695 µs | 6.703 µs |

</details>

<details>
<summary>polys_boolean.cpp · 2 kernels · 6 scenarios</summary>

[Benchmark](../../../modules/geo/benches/polys_boolean.cpp) · [Tests](../../../modules/geo/tests/polys_boolean.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `SubtractHoles/256` | cpu | 6.316 ms | 131.247 µs | 6.316 ms | 40,530.7 |
| `SubtractHoles/4096` | cpu | 101.261 ms | 3.955 ms | 101.261 ms | 40,450.0 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Boolean.DifferenceCreatesHolesAndSeparatedParts` | 224.433 µs | 24.887 µs |
| `Boolean.TouchingEdgesAndPointsHaveNoSharedArea` | 295.568 µs | 9.067 µs |
| `Boolean.FractionalIntersectionPreservesSubpixelVertices` | 143.661 µs | 23.464 µs |
| `Boolean.EmptyOperandsAndMalformedShapes` | 166.223 µs | 12.503 µs |
| `Boolean.ClipSplitsConcaveRegionAndOpensHole` | 324.262 µs | 19.387 µs |
| `Boolean.IndependentCellMasksCheckAllFourOperations` | 1.095 ms | 13.416 µs |

</details>

<details>
<summary>polys_contains.cpp · 2 kernels · 4 scenarios</summary>

[Benchmark](../../../modules/geo/benches/polys_contains.cpp) · [Tests](../../../modules/geo/tests/polys_contains.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `TestRegionWithHole/1024` | cpu | 5.417 ms | 328.461 µs | 5.417 ms | 189,050.1 |
| `TestRegionWithHole/16384` | cpu | 93.096 ms | 5.347 ms | 93.097 ms | 175,989.7 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Contains.OuterAndInnerBoundariesHaveExplicitSemantics` | 151.586 µs | 741.000 ns |
| `Contains.BatchKeepsGuardsAndRejectsBadQueries` | 64.211 µs | 9.557 µs |
| `Contains.PolygonCoverageChecksEdgesAndHoles` | 187.885 µs | 190.000 ns |
| `Contains.IslandInsideAHoleIsFilled` | 66.426 µs | 17.544 µs |

</details>

<details>
<summary>polys_measure.cpp · 2 kernels · 4 scenarios</summary>

[Benchmark](../../../modules/geo/benches/polys_measure.cpp) · [Tests](../../../modules/geo/tests/polys_measure.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `RegionMoments/1024` | cpu | 4.454 ms | 287.095 µs | 4.454 ms | 229,891.7 |
| `RegionMoments/16384` | cpu | 74.180 ms | 8.295 ms | 74.181 ms | 220,868.5 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Measure.OffCenterHoleSubtractsAreaAndAddsPerimeter` | 84.009 µs | 9.397 µs |
| `Measure.DisconnectedCentroidIsAreaWeighted` | 21.831 µs | 4.618 µs |
| `Measure.EmptyAndUnrepresentableRegions` | 45.335 µs | 9.258 µs |
| `Measure.LargeOffsetPreservesFractionalCentroid` | 10.831 µs | 241.000 ns |

</details>

<details>
<summary>polys_minimum.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../modules/geo/benches/polys_minimum.cpp) · [Tests](../../../modules/geo/tests/polys_minimum.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `EncloseCloud/4096` | cpu | 311.636 µs | 32.528 µs | 311.626 µs | 13,143,551.9 |
| `EncloseCloud/65536` | cpu | 4.763 ms | 98.032 µs | 4.763 ms | 13,759,679.2 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Minimum.DiamondAndDegeneracies` | 40.566 µs | 1.382 µs |
| `Minimum.AllComponentsContribute` | 33.172 µs | 2.224 µs |

</details>

<details>
<summary>polys_overlap.cpp · 2 kernels · 6 scenarios</summary>

[Benchmark](../../../modules/geo/benches/polys_overlap.cpp) · [Tests](../../../modules/geo/tests/polys_overlap.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `RegionIoU/256` | cpu | 10.660 ms | 256.883 µs | 10.660 ms | 24,014.8 |
| `RegionIoU/4096` | cpu | 169.411 ms | 3.081 ms | 169.431 ms | 24,177.9 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Overlap.EqualSubpixelRegionsHaveUnitScoreWithoutSnappingNearMatches` | 117.983 µs | 4.488 µs |
| `Overlap.AreasAndScoresAreSymmetric` | 165.533 µs | 5.892 µs |
| `Overlap.HolesAndDisconnectedComponents` | 202.683 µs | 11.401 µs |
| `Overlap.ZeroUnionIsUndefinedAndBadGeometryStillFails` | 51.246 µs | 3.095 µs |
| `Overlap.AlignedAndReferenceBatchesKeepOrderAndGuards` | 258.168 µs | 3.848 µs |
| `Overlap.ManyCandidatesMatchIndependentRectangleFormula` | 6.180 ms | 299.054 µs |

</details>

<details>
<summary>polys_ring.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../modules/geo/benches/polys_ring.cpp) · [Tests](../../../modules/geo/tests/polys_ring.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ContourWinding/4096` | cpu | 8.334 ms | 79.294 µs | 8.335 ms | 491,461.6 |
| `ContourWinding/65536` | cpu | 131.014 ms | 3.729 ms | 131.015 ms | 500,219.5 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Ring.OpenAndExplicitClosureHaveTheSameArea` | 66.326 µs | 1.242 µs |
| `Ring.ConcavityAndLargeCoordinateOffsets` | 25.047 µs | 2.405 µs |
| `Ring.DegenerateAndNonfiniteInput` | 32.651 µs | 2.376 µs |

</details>

<details>
<summary>polys_validate.cpp · 2 kernels · 4 scenarios</summary>

[Benchmark](../../../modules/geo/benches/polys_validate.cpp) · [Tests](../../../modules/geo/tests/polys_validate.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `CheckHoleTopology/256` | cpu | 988.478 µs | 68.469 µs | 988.497 µs | 258,984.1 |
| `CheckHoleTopology/4096` | cpu | 15.153 ms | 1.098 ms | 15.153 ms | 270,303.7 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Validate.RingRolesAreExplicitAndInputIsPreserved` | 30.658 µs | 5.912 µs |
| `Validate.StructuralFailuresAreDistinct` | 9.888 µs | 2.175 µs |
| `Validate.SelfIntersectionHasDiagnosticAndNoImplicitRepair` | 57.679 µs | 5.510 µs |
| `Validate.RejectsInvalidHoleAndComponentRelationships` | 151.055 µs | 9.087 µs |

</details>

<details>
<summary>pred.cpp · 2 kernels · 4 scenarios</summary>

[Benchmark](../../../modules/geo/benches/pred.cpp) · [Tests](../../../modules/geo/tests/pred.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `NearCollinearSigns/4096` | cpu | 1.052 ms | 48.099 µs | 1.051 ms | 3,895,209.3 |
| `NearCollinearSigns/65536` | cpu | 16.656 ms | 275.147 µs | 16.656 ms | 3,934,668.0 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Predicates.ExactSignsAcrossExponentRange` | 1.908 ms | 48.401 µs |
| `Predicates.IntegerReference` | 154.461 µs | 2.846 µs |
| `Predicates.AlignedOutputsAndGuards` | 39.404 µs | 1.153 µs |
| `Signs.DegenerateAndSignedVolumes` | 31.840 µs | 2.003 µs |

</details>

<details>
<summary>warp_path.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../modules/geo/benches/warp_path.cpp) · [Tests](../../../modules/geo/tests/warp_path.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ClipProjectivePath/4096` | cpu | 1.283 ms | 14.201 µs | 1.284 ms | 3,192,966.6 |
| `ClipProjectivePath/65536` | cpu | 20.510 ms | 107.402 µs | 20.510 ms | 3,195,372.6 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `WarpPath.ProjectiveClippingUsesSourceParameters` | 9.127 µs | 621.000 ns |
| `WarpPath.GapsSeparateRunsWithoutConnectingAcrossInfinity` | 17.112 µs | 371.000 ns |

</details>

<details>
<summary>warp_region.cpp · 2 kernels · 5 scenarios</summary>

[Benchmark](../../../modules/geo/benches/warp_region.cpp) · [Tests](../../../modules/geo/tests/warp_region.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ShearRegions/4096` | cpu | 420.587 µs | 56.918 µs | 420.909 µs | 9,738,766.6 |
| `ShearRegions/65536` | cpu | 7.374 ms | 357.516 µs | 7.374 ms | 8,887,043.9 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `WarpRegion.ShearNeedsTheFullQuadrilateral` | 111.090 µs | 12.443 µs |
| `WarpRegion.TwelveObjectsKeepTheirSourceIndices` | 64.892 µs | 871.000 ns |
| `WarpRegion.OrientedBoxesAndQuarterTurns` | 108.946 µs | 3.346 µs |
| `WarpRegion.ReflectionKeepsHoleRolesAndObjectSlots` | 181.472 µs | 6.892 µs |
| `WarpRegion.HorizonCheckedPerConnectedComponent` | 58.781 µs | 601.000 ns |

</details>

<details>
<summary>warp_spatial.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../modules/geo/benches/warp_spatial.cpp) · [Tests](../../../modules/geo/tests/warp_spatial.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `TransformCuboids/4096` | cpu | 966.543 µs | 62.347 µs | 966.470 µs | 4,237,783.5 |
| `TransformCuboids/65536` | cpu | 16.579 ms | 237.987 µs | 16.580 ms | 3,952,897.9 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `WarpSpatial.ReflectedMillimetersPreserveAllEightPhysicalCorners` | 25.157 µs | 1.542 µs |
| `WarpSpatial.SegmentTranslationAndScale` | 3.186 µs | 150.000 ns |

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

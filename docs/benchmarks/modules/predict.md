# predict · modules

<!-- current:start -->
[Current suite](../README.md#current-suite) · [Measurement method](../README.md#current-method)

## Current run

**17 file pairs · 48 kernel cases · 67 scenarios**. Open a file to see its results. CUDA marks cases taken from the GPU-enabled build.

<details>
<summary>batch.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../modules/predict/benches/batch.cpp) · [Tests](../../../modules/predict/tests/batch.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `BorrowDetections/256` | cpu | 1.111 ms | 81.330 µs | 1.163 ms | 58,995,924.2 |
| `BorrowDetections/4096` | cpu | 18.052 ms | 2.189 ms | 18.798 ms | 58,087,552.9 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Batch.TwoImagesKeepIdentitiesIncludingEmptyResults` | 51.587 µs | 3.316 µs |
| `Batch.QuantizedHeadHonorsScratchAndBatchLimit` | 59.792 µs | 2.043 µs |
| `Batch.OnnxHeadFeedsNamedDecoderWithDynamicBatch` | 923.664 µs | 40.808 µs |

</details>

<details>
<summary>classify.cpp · 3 kernels · 2 scenarios</summary>

[Benchmark](../../../modules/predict/benches/classify.cpp) · [Tests](../../../modules/predict/tests/classify.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ClassifyPoints/262144/0` | cpu | 41.420 ms | 819.172 µs | 44.176 ms | 6,328,871.7 |
| `ClassifyPoints/262144/1` | cpu | 39.421 ms | 3.265 ms | 41.251 ms | 6,649,875.1 |
| `ClassifyPoints/1048576/0` | cpu | 177.490 ms | 14.406 ms | 195.149 ms | 5,907,815.9 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Classify.TransposeRetainsSparseSourceIdsAndFiltersBackground` | 29.536 µs | 90.000 ns |
| `Classify.EmptyAndIncompleteMatrices` | 19.467 µs | 171.000 ns |

</details>

<details>
<summary>contract.cpp · 4 kernels · 3 scenarios</summary>

[Benchmark](../../../modules/predict/benches/contract.cpp) · [Tests](../../../modules/predict/tests/contract.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `UnpackChannels/262144` | cpu | 2.418 ms | 123.484 µs | 2.617 ms | 216,818,726.6 |
| `UnpackChannels/4194304` | cpu | 36.332 ms | 2.823 ms | 39.970 ms | 230,889,269.9 |
| `MapPorts/256` | cpu | 75.200 µs | 2.565 µs | 77.222 µs | 3,404,247.5 |
| `MapPorts/8192` | cpu | 5.982 ms | 601.478 µs | 6.143 ms | 1,369,332.4 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Contract.RequiresBothSidesAndRejectsConflictingLayouts` | 38.443 µs | 512.000 ns |
| `Contract.DequantizesSeparateChannelsAndChecksCapacity` | 19.066 µs | 451.000 ns |
| `Contract.ResolveReorderedPortsWithinEachNamespaceOnly` | 67.287 µs | 972.000 ns |

</details>

<details>
<summary>detect.cpp · 3 kernels · 3 scenarios</summary>

[Benchmark](../../../modules/predict/benches/detect.cpp) · [Tests](../../../modules/predict/tests/detect.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `DecodeCandidates/8400/1` | cpu | 4.334 ms | 334.462 µs | 4.646 ms | 1,938,006.0 |
| `DecodeCandidates/134400/1` | cpu | 67.718 ms | 7.236 ms | 73.410 ms | 1,984,695.4 |
| `DecodeCandidates/134400/0` | cpu | 60.891 ms | 1.836 ms | 62.525 ms | 2,207,228.3 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Detect.FeatureMajorNormalizedCentersAndWeightedScores` | 31.359 µs | 371.000 ns |
| `Detect.RotatedFinalOutputChecksClassAndGeometry` | 26.600 µs | 10.000 ns |
| `Detect.FinalTransposedRowsCheckChannelsBeforeSkippingPadding` | 31.900 µs | 20.000 ns |

</details>

<details>
<summary>local.cpp · 2 kernels · 5 scenarios</summary>

[Benchmark](../../../modules/predict/benches/local.cpp) · [Tests](../../../modules/predict/tests/local.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ElementLabels/10000/real_time` | wall | 622.983 µs | 213.050 µs | 622.983 µs | 16,051,808.6 |
| `ElementLabels/1000000/real_time` | wall | 81.691 ms | 15.085 ms | 81.691 ms | 12,241,295.8 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `LocalTest.PackedClassificationAndExplicitTextVectors` | 1.757 ms | 127.169 µs |
| `LocalTest.ProfilesAndBudgetsFailBeforeReadingPixels` | 908.204 µs | 58.580 µs |
| `LocalTest.SparseImageAndVolumeMasksKeepDifferentAxes` | 1.530 ms | 51.136 µs |
| `LocalTest.SourceElementIdsJointsAndMetricCuboids` | 2.547 ms | 258.027 µs |
| `LocalTest.HundredRefinementsShareOneRealEncoding` | 8.412 ms | 376.992 µs |

</details>

<details>
<summary>map.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../modules/predict/benches/map.cpp) · [Tests](../../../modules/predict/tests/map.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `RestoreCrops/16384` | cpu | 2.384 ms | 358.894 µs | 2.572 ms | 6,872,794.6 |
| `RestoreCrops/131072` | cpu | 19.058 ms | 1.327 ms | 19.824 ms | 6,877,383.4 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Map.CropThenLetterboxRejectsPaddingAndRetainsEdgeBox` | 38.362 µs | 2.344 µs |
| `Map.RotatedAreaSurvivesWithoutEnvelopeInflation` | 22.112 µs | 852.000 ns |

</details>

<details>
<summary>nms.cpp · 9 kernels · 11 scenarios</summary>

[Benchmark](../../../modules/predict/benches/nms.cpp) · [Tests](../../../modules/predict/tests/nms.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `SuppressDuplicates/64` | cpu | 3.663 µs | 372.061 ns | 3.774 µs | 17,472,865.4 |
| `SuppressDuplicates/4096` | cpu | 231.636 µs | 4.316 µs | 237.959 µs | 17,682,936.6 |
| `UnsortedDuplicates/64` | cpu | 4.146 µs | 655.283 ns | 4.736 µs | 15,438,339.0 |
| `UnsortedDuplicates/4096` | cpu | 582.762 µs | 98.858 µs | 592.401 µs | 7,028,594.4 |
| `Mosaic/1024/1` | cpu | 274.939 µs | 40.501 µs | 303.992 µs | 3,724,466.9 |
| `Mosaic/4096/4` | cpu | 3.443 ms | 349.173 µs | 3.563 ms | 4,757,974.6 |
| `Mosaic/32768/1` | cpu | 18.574 ms | 4.529 ms | 18.594 ms | 1,764,181.8 |
| `VoteBoxes/4096` | cpu | 422.641 µs | 80.670 µs | 428.025 µs | 19,382,871.3 |
| `VoteBoxes/65536` | cpu | 10.074 ms | 2.013 ms | 10.338 ms | 13,011,366.7 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Nms.RetuningKeepsOriginalIndicesAndRejectsMissingEvidence` | 44.884 µs | 40.000 ns |
| `Nms.SeamMergesPartialDuplicateAndPreservesNeighbor` | 10.821 µs | 161.000 ns |
| `Nms.StrictThresholdTiesClassAndResourceLimits` | 19.838 µs | 291.000 ns |
| `Nms.RotatedOutlinesDoNotUseEnvelopeIoU` | 140.505 µs | 1.142 µs |
| `Nms.SparseTiesAndWitnessesUseTheOriginalRows` | 31.149 µs | 150.000 ns |
| `Nms.SparseNonmonotoneScoresSelectEarliestHighestRow` | 16.130 µs | 742.000 ns |
| `Nms.SpatialIndexPreservesEveryWitnessAcrossScalesSeamsTiesAndSkips` | 123.448 ms | 6.529 ms |
| `Nms.UnitThresholdNeverSuppressesEvenIdenticalBoxes` | 2.933 ms | 10.410 µs |
| `Nms.LargeAndSmallSurvivorsCompeteInOriginalOrder` | 202.402 µs | 9.738 µs |
| `Nms.BoxVotesPreserveRankAndUseOnlySameClassWitnesses` | 16.361 µs | 842.000 ns |
| `Nms.BoxVotesRejectBrokenWitnessesAndRespectZeroWeight` | 61.105 µs | 1.242 µs |

</details>

<details>
<summary>payload.cpp · 2 kernels · 8 scenarios</summary>

[Benchmark](../../../modules/predict/benches/payload.cpp) · [Tests](../../../modules/predict/tests/payload.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `RetainSparseMask/8192` | cpu | 907.529 µs | 9.253 µs | 916.969 µs | 9,026,711.0 |
| `RetainSparseMask/131072` | cpu | 15.275 ms | 1.618 ms | 15.377 ms | 8,580,617.2 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Payload.ExactRegionIncludesHolesAndRejectsSubstitution` | 279.498 µs | 24.326 µs |
| `Payload.CorrectingAnOrientedBoxPreservesTheOriginalAndNegativeCoverage` | 178.016 µs | 3.025 µs |
| `Payload.MaskSemanticsAreNotInterchangeable` | 611.615 µs | 8.727 µs |
| `Payload.OriginalPointAndMeshIdsAndCalibratedCuboidsSurvive` | 450.360 µs | 5.901 µs |
| `Payload.ClassificationSkeletonAndTrackDoNotInventGeometry` | 465.349 µs | 462.000 ns |
| `Payload.ExtendingAnExistingTrackRetainsTheLockedHumanAnchor` | 130.607 µs | 692.000 ns |
| `Payload.OverlappingPanopticCellsFailBeforePublication` | 48.341 µs | 90.000 ns |
| `Payload.RefusesStaleMissingAndUnboundedInputs` | 44.434 µs | 130.000 ns |

</details>

<details>
<summary>prompt.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../modules/predict/benches/prompt.cpp) · [Tests](../../../modules/predict/tests/prompt.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `GuideClicks/256` | cpu | 4.237 ms | 561.964 µs | 4.237 ms | 15,466,274.8 |
| `GuideClicks/4096` | cpu | 69.333 ms | 7.914 ms | 69.461 ms | 15,123,800.8 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Prompt.ClickPolarityAndBoxFollowCrop` | 27.772 µs | 500.000 ns |
| `Prompt.ReuseRequiresAllThreeKeysAndFailedReplacementPreservesValue` | 17.263 µs | 361.000 ns |

</details>

<details>
<summary>proposal.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../modules/predict/benches/proposal.cpp) · [Tests](../../../modules/predict/tests/proposal.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `DeliverUniqueEvidence/8192` | cpu | 2.524 ms | 564.309 µs | 3.068 ms | 3,245,145.3 |
| `DeliverUniqueEvidence/131072` | cpu | 51.750 ms | 1.480 ms | 53.407 ms | 2,532,803.0 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Proposal.RegionSurvivesItsSourceAndUsesVersionOneWireIdentity` | 47.209 µs | 10.000 ns |
| `Proposal.ClassAndExactPayloadArePartOfRepeatEvidence` | 33.493 µs | 60.000 ns |
| `Proposal.StalePromptsCannotReplaceEdits` | 26.771 µs | 30.000 ns |

</details>

<details>
<summary>run.cpp · 2 kernels · 7 scenarios</summary>

[Benchmark](../../../modules/predict/benches/run.cpp) · [Tests](../../../modules/predict/tests/run.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `RunPrepared/256/real_time` | wall | 4.749 ms | 1.212 ms | 4.749 ms | 1,725,036.2 |
| `RunPrepared/2048/real_time` | wall | 39.759 ms | 6.234 ms | 39.759 ms | 1,648,329.0 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `QuantizedRun.ChannelFirstInputAndFieldFirstOutputUseIndependentScales` | 1.067 ms | 6.573 µs |
| `Run.OneDispatchKeepsNegativeImagesAndOptionalBoundaries` | 932.079 µs | 7.865 µs |
| `Run.RestoresCroppedPixelsToTheFullFrame` | 904.337 µs | 2.144 µs |
| `Run.NearestResizeUsesTheRecordedPixelEdgeMap` | 909.486 µs | 3.406 µs |
| `Run.SavedProfilesUseTheSameDetectorRulesWithoutDispatch` | 829.816 µs | 51.717 µs |
| `Run.RejectsAmbiguityAndBudgetsBeforeDispatch` | 973.908 µs | 87.294 µs |
| `Run.RejectNonadjacentDuplicatesWithoutReorderingValidRequests` | 950.844 µs | 21.149 µs |

</details>

<details>
<summary>sam.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../modules/predict/benches/sam.cpp) · [Tests](../../../modules/predict/tests/sam.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `SamClickHistory/1/real_time` | wall | 173.801 µs | 24.601 µs | 173.801 µs | 23,567,147.0 |
| `SamClickHistory/256/real_time` | wall | 7.023 ms | 1.474 ms | 7.023 ms | 149,305,307.2 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Sam.RoundedCanvasAndSourceCoordinates` | 7.404 µs | 762.000 ns |
| `Sam.RejectsInvalidGeometryAndClickHistory` | 106.301 µs | 6.973 µs |

</details>

<details>
<summary>score.cpp · 3 kernels · 4 scenarios</summary>

[Benchmark](../../../modules/predict/benches/score.cpp) · [Tests](../../../modules/predict/tests/score.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `RankClasses/80/1/65536` | cpu | 62.459 ms | 8.319 ms | 62.460 ms | 83,940,684.4 |
| `RankClasses/1000/1/8192` | cpu | 95.765 ms | 16.192 ms | 96.664 ms | 85,542,595.5 |
| `RankClasses/1000/5/8192` | cpu | 129.342 ms | 29.576 ms | 130.925 ms | 63,335,848.4 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Score.BackgroundParticipatesInSoftmaxAndTiesKeepChannelOrder` | 23.264 µs | 150.000 ns |
| `Score.StrideThresholdObjectnessAndBadData` | 27.361 µs | 210.000 ns |
| `Score.WideStridedSoftmaxKeepsTheExactWinnerBeyondTheWorkspace` | 1.973 ms | 60.545 µs |
| `Score.ZeroWeightTiesRetainFirstAllowedLabelAndRejectInvalidBackground` | 38.853 µs | 892.000 ns |

</details>

<details>
<summary>segment.cpp · 4 kernels · 4 scenarios</summary>

[Benchmark](../../../modules/predict/benches/segment.cpp) · [Tests](../../../modules/predict/tests/segment.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `RestoreSparse/512` | cpu | 790.672 ns | 69.650 ns | 797.702 ns | 331,545,672,495.2 |
| `RestoreSparse/2048` | cpu | 2.755 µs | 435.087 ns | 2.783 µs | 1,522,345,040,191.9 |
| `ThresholdVolume/4` | cpu | 15.030 ms | 2.384 ms | 15.197 ms | 69,763,460.8 |
| `ThresholdVolume/32` | cpu | 136.110 ms | 22.528 ms | 137.136 ms | 61,631,076.2 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Segment.LogitsProduceMaximalRunsOnEachPlane` | 14.437 µs | 80.000 ns |
| `Segment.PrototypeMixAndWindowRestoreExcludeCroppedPixels` | 21.641 µs | 60.000 ns |
| `Segment.IdentityWindowsClipSparseRunsInSourceSpace` | 26.971 µs | 131.000 ns |
| `Segment.IdentityPathWithDifferentGridStillSamplesPixelCenters` | 11.953 µs | 40.000 ns |

</details>

<details>
<summary>spatial.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../modules/predict/benches/spatial.cpp) · [Tests](../../../modules/predict/tests/spatial.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `RestoreCuboids/8192` | cpu | 2.862 ms | 296.167 µs | 2.866 ms | 2,861,961.2 |
| `RestoreCuboids/131072` | cpu | 54.903 ms | 1.952 ms | 56.855 ms | 2,387,320.9 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Spatial.MissingJointAndPaddedLocationPreserveIds` | 13.516 µs | 321.000 ns |
| `Spatial.BottomAnchorAndMetricConversion` | 24.055 µs | 360.000 ns |
| `Spatial.RelativeDepthStaysRelative` | 14.668 µs | 371.000 ns |

</details>

<details>
<summary>tiles.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../modules/predict/benches/tiles.cpp) · [Tests](../../../modules/predict/tests/tiles.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `PlanWindows/64` | cpu | 21.190 µs | 2.112 µs | 22.139 µs | 193,302,885.7 |
| `PlanWindows/1024` | cpu | 5.982 ms | 90.660 µs | 5.982 ms | 175,289,137.9 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Tiles.AnchorsLastCropAndClampsOversizedDimensions` | 22.672 µs | 129.000 ns |
| `Tiles.TiledDispatchKeepsOrderAndOnlySubmitsTheShortTail` | 944.873 µs | 24.907 µs |

</details>

<details>
<summary>track.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../modules/predict/benches/track.cpp) · [Tests](../../../modules/predict/tests/track.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `TrackAdjacentFrames/32/real_time` | wall | 1.646 ms | 246.328 µs | 1.646 ms | 2,488,063.9 |
| `TrackAdjacentFrames/512/real_time` | wall | 454.701 ms | 154.084 ms | 454.701 ms | 144,129.8 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Tracker.KeepsUniqueMatchesAtThresholdAndBreaksAtGaps` | 15.269 µs | 261.000 ns |
| `Tracker.NeverCopiesAnIdentityAcrossATie` | 10.460 µs | 360.000 ns |
| `Tracker.FailurePreservesPriorFrame` | 40.787 µs | 351.000 ns |

</details>

## Earlier measurements
<!-- current:end -->

[All reports](../README.md) · [Method](../README.md#method) · [Tutorial](../../tutor/predictions.md) · [Component](../../../modules/predict)

**12 file pairs · 37 Release cases · 43 Debug scenarios**

Head decoding, thresholding, coordinate restoration and suppression. The COCO atlas uses real box shapes with synthetic scores and positions.

## Measurements

[batch](#batch) · [classify](#classify) · [contract](#contract) · [detect](#detect) · [map](#map) · [nms](#nms) · [prompt](#prompt) · [proposal](#proposal) · [run](#run) · [score](#score) · [segment](#segment) · [spatial](#spatial)

Median and MAD use the indicated clock. Wall is the median elapsed time.
Units/s counts the work units defined in each source. Open a scenario table
for full test times including fixtures and assertions.

### batch

[Benchmark](../../../modules/predict/benches/batch.cpp) · [Correctness tests](../../../modules/predict/tests/batch.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `BorrowDetections/256` | CPU | 671.73 µs | 58.75 µs | 671.55 µs | 97,563,609 |
| `BorrowDetections/4096` | CPU | 12.759 ms | 1.368 ms | 12.759 ms | 82,180,358 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Batch.TwoImagesKeepIdentitiesIncludingEmptyResults` | 42.50 µs | 3.64 µs |
| `Batch.QuantizedHeadHonorsScratchAndBatchLimit` | 47.71 µs | 1.41 µs |
| `Batch.OnnxHeadFeedsNamedDecoderWithDynamicBatch` | 646.75 µs | 31.05 µs |

</details>

### classify

[Benchmark](../../../modules/predict/benches/classify.cpp) · [Correctness tests](../../../modules/predict/tests/classify.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ClassifyPoints/262144/0` | CPU | 26.020 ms | 1.962 ms | 26.020 ms | 10,074,643 |
| `ClassifyPoints/262144/1` | CPU | 25.949 ms | 2.336 ms | 25.948 ms | 10,102,202 |
| `ClassifyPoints/1048576/0` | CPU | 128.885 ms | 8.303 ms | 128.901 ms | 8,135,771 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Classify.TransposeRetainsSparseSourceIdsAndFiltersBackground` | 23.86 µs | 360.0 ns |
| `Classify.EmptyAndIncompleteMatrices` | 15.80 µs | 391.0 ns |

</details>

### contract

[Benchmark](../../../modules/predict/benches/contract.cpp) · [Correctness tests](../../../modules/predict/tests/contract.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `UnpackChannels/262144` | CPU | 1.856 ms | 16.50 µs | 1.855 ms | 282,552,103 |
| `UnpackChannels/4194304` | CPU | 31.720 ms | 472.58 µs | 31.720 ms | 264,457,983 |
| `MapPorts/256` | CPU | 46.48 µs | 787.9 ns | 46.47 µs | 5,508,056 |
| `MapPorts/8192` | CPU | 2.496 ms | 44.45 µs | 2.496 ms | 3,281,578 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Contract.RequiresBothSidesAndRejectsConflictingLayouts` | 28.47 µs | 191.0 ns |
| `Contract.DequantizesSeparateChannelsAndChecksCapacity` | 14.01 µs | 60.0 ns |
| `Contract.ResolveReorderedPortsWithinEachNamespaceOnly` | 50.34 µs | 411.0 ns |

</details>

### detect

[Benchmark](../../../modules/predict/benches/detect.cpp) · [Correctness tests](../../../modules/predict/tests/detect.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `DecodeCandidates/8400/1` | CPU | 2.346 ms | 56.31 µs | 2.346 ms | 3,579,992 |
| `DecodeCandidates/134400/1` | CPU | 48.467 ms | 433.70 µs | 48.494 ms | 2,773,008 |
| `DecodeCandidates/134400/0` | CPU | 37.074 ms | 3.206 ms | 37.074 ms | 3,625,144 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Detect.FeatureMajorNormalizedCentersAndWeightedScores` | 23.13 µs | 151.0 ns |
| `Detect.RotatedFinalOutputChecksClassAndGeometry` | 20.11 µs | 310.0 ns |
| `Detect.FinalTransposedRowsCheckChannelsBeforeSkippingPadding` | 23.56 µs | 209.0 ns |

</details>

### map

[Benchmark](../../../modules/predict/benches/map.cpp) · [Correctness tests](../../../modules/predict/tests/map.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `RestoreCrops/16384` | CPU | 1.608 ms | 237.77 µs | 1.608 ms | 10,187,321 |
| `RestoreCrops/131072` | CPU | 13.926 ms | 1.754 ms | 13.927 ms | 9,411,797 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Map.CropThenLetterboxRejectsPaddingAndRetainsEdgeBox` | 31.31 µs | 191.0 ns |
| `Map.RotatedAreaSurvivesWithoutEnvelopeInflation` | 16.47 µs | 581.0 ns |

</details>

### nms

[Benchmark](../../../modules/predict/benches/nms.cpp) · [Correctness tests](../../../modules/predict/tests/nms.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `SuppressDuplicates/64` | CPU | 2.63 µs | 61.6 ns | 2.63 µs | 24,351,561 |
| `SuppressDuplicates/4096` | CPU | 163.68 µs | 8.22 µs | 163.68 µs | 25,023,924 |
| `UnsortedDuplicates/64` | CPU | 2.95 µs | 278.8 ns | 2.95 µs | 21,660,745 |
| `UnsortedDuplicates/4096` | CPU | 449.58 µs | 43.82 µs | 449.47 µs | 9,110,646 |
| `Mosaic/1024/1` | CPU | 195.90 µs | 12.18 µs | 195.85 µs | 5,227,119 |
| `Mosaic/4096/4` | CPU | 2.237 ms | 101.78 µs | 2.241 ms | 7,323,683 |
| `Mosaic/32768/1` | CPU | 11.190 ms | 2.365 ms | 11.207 ms | 2,928,286 |
| `CocoAtlas` | CPU | 35.253 ms | 4.176 ms | 35.254 ms | 1,030,695 |

<details>
<summary>Debug scenarios (8)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Nms.SeamMergesPartialDuplicateAndPreservesNeighbor` | 11.96 µs | 1.43 µs |
| `Nms.StrictThresholdTiesClassAndResourceLimits` | 35.35 µs | 2.30 µs |
| `Nms.RotatedOutlinesDoNotUseEnvelopeIoU` | 169.28 µs | 943.0 ns |
| `Nms.SparseTiesAndWitnessesUseTheOriginalRows` | 32.62 µs | 1.91 µs |
| `Nms.SparseNonmonotoneScoresSelectEarliestHighestRow` | 16.85 µs | 601.0 ns |
| `Nms.SpatialIndexPreservesEveryWitnessAcrossScalesSeamsTiesAndSkips` | 128.319 ms | 1.382 ms |
| `Nms.UnitThresholdNeverSuppressesEvenIdenticalBoxes` | 3.501 ms | 74.39 µs |
| `Nms.LargeAndSmallSurvivorsCompeteInOriginalOrder` | 235.90 µs | 10.22 µs |

</details>

### prompt

[Benchmark](../../../modules/predict/benches/prompt.cpp) · [Correctness tests](../../../modules/predict/tests/prompt.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `GuideClicks/256` | CPU | 3.346 ms | 326.80 µs | 3.345 ms | 19,587,777 |
| `GuideClicks/4096` | CPU | 51.213 ms | 952.07 µs | 51.226 ms | 20,474,645 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Prompt.ClickPolarityAndBoxFollowCrop` | 25.82 µs | 511.0 ns |
| `Prompt.ReuseRequiresAllThreeKeysAndFailedReplacementPreservesValue` | 15.12 µs | 251.0 ns |

</details>

### proposal

[Benchmark](../../../modules/predict/benches/proposal.cpp) · [Correctness tests](../../../modules/predict/tests/proposal.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `DeliverUniqueEvidence/8192` | CPU | 1.675 ms | 161.34 µs | 1.675 ms | 4,890,489 |
| `DeliverUniqueEvidence/131072` | CPU | 33.868 ms | 1.730 ms | 33.869 ms | 3,870,046 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Proposal.ClassAndExactPayloadArePartOfRepeatEvidence` | 32.52 µs | 1.85 µs |
| `Proposal.StalePromptsCannotReplaceEdits` | 22.39 µs | 751.0 ns |

</details>

### run

[Benchmark](../../../modules/predict/benches/run.cpp) · [Correctness tests](../../../modules/predict/tests/run.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `RunPrepared/256/real_time` | WALL | 3.239 ms | 117.99 µs | 3.239 ms | 2,528,982 |
| `RunPrepared/2048/real_time` | WALL | 26.883 ms | 906.97 µs | 26.883 ms | 2,437,841 |

<details>
<summary>Debug scenarios (7)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `QuantizedRun.ChannelFirstInputAndFieldFirstOutputUseIndependentScales` | 934.21 µs | 51.95 µs |
| `Run.OneDispatchKeepsNegativeImagesAndOptionalBoundaries` | 759.77 µs | 59.58 µs |
| `Run.RestoresCroppedPixelsToTheFullFrame` | 788.45 µs | 27.57 µs |
| `Run.NearestResizeUsesTheRecordedPixelEdgeMap` | 736.34 µs | 8.16 µs |
| `Run.SavedProfilesUseTheSameDetectorRulesWithoutDispatch` | 703.29 µs | 791.0 ns |
| `Run.RejectsAmbiguityAndBudgetsBeforeDispatch` | 900.78 µs | 33.15 µs |
| `Run.RejectNonadjacentDuplicatesWithoutReorderingValidRequests` | 850.40 µs | 15.38 µs |

</details>

### score

[Benchmark](../../../modules/predict/benches/score.cpp) · [Correctness tests](../../../modules/predict/tests/score.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `RankClasses/80/1/65536` | CPU | 52.134 ms | 6.649 ms | 52.134 ms | 100,565,520 |
| `RankClasses/1000/1/8192` | CPU | 75.310 ms | 2.843 ms | 75.311 ms | 108,776,444 |
| `RankClasses/1000/5/8192` | CPU | 90.667 ms | 4.101 ms | 90.668 ms | 90,352,585 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Score.BackgroundParticipatesInSoftmaxAndTiesKeepChannelOrder` | 17.04 µs | 882.0 ns |
| `Score.StrideThresholdObjectnessAndBadData` | 20.12 µs | 581.0 ns |
| `Score.WideStridedSoftmaxKeepsTheExactWinnerBeyondTheWorkspace` | 1.468 ms | 81.88 µs |
| `Score.ZeroWeightTiesRetainFirstAllowedLabelAndRejectInvalidBackground` | 18.14 µs | 1.47 µs |

</details>

### segment

[Benchmark](../../../modules/predict/benches/segment.cpp) · [Correctness tests](../../../modules/predict/tests/segment.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `RestoreSparse/512` | CPU | 734.0 ns | 46.0 ns | 734.0 ns | 357,142,664,615 |
| `RestoreSparse/2048` | CPU | 2.25 µs | 35.0 ns | 2.25 µs | 1,860,751,472,922 |
| `ThresholdVolume/4` | CPU | 12.950 ms | 1.281 ms | 12.950 ms | 80,973,271 |
| `ThresholdVolume/32` | CPU | 93.013 ms | 6.350 ms | 93.033 ms | 90,187,087 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Segment.LogitsProduceMaximalRunsOnEachPlane` | 12.66 µs | 41.0 ns |
| `Segment.PrototypeMixAndWindowRestoreExcludeCroppedPixels` | 20.17 µs | 280.0 ns |
| `Segment.IdentityWindowsClipSparseRunsInSourceSpace` | 24.24 µs | 281.0 ns |
| `Segment.IdentityPathWithDifferentGridStillSamplesPixelCenters` | 12.10 µs | 180.0 ns |

</details>

### spatial

[Benchmark](../../../modules/predict/benches/spatial.cpp) · [Correctness tests](../../../modules/predict/tests/spatial.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `RestoreCuboids/8192` | CPU | 2.217 ms | 94.87 µs | 2.219 ms | 3,694,943 |
| `RestoreCuboids/131072` | CPU | 41.396 ms | 3.505 ms | 41.397 ms | 3,166,276 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Spatial.MissingJointAndPaddedLocationPreserveIds` | 11.13 µs | 210.0 ns |
| `Spatial.BottomAnchorAndMetricConversion` | 19.88 µs | 30.0 ns |
| `Spatial.RelativeDepthStaysRelative` | 11.33 µs | 191.0 ns |

</details>

[All reports](../README.md) · [Reproduce locally](../../../benches/README.md)

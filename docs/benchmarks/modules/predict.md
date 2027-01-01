# predict · modules

<!-- current:start -->
[Current suite](../README.md#current-suite) · [Measurement method](../README.md#current-method)

## Current run

**17 file pairs · 52 kernel cases · 68 scenarios**. Open a file to see its results. CUDA marks cases taken from the GPU-enabled build.

<details>
<summary>batch.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../modules/predict/benches/batch.cpp) · [Tests](../../../modules/predict/tests/batch.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `BorrowDetections/256` | cpu | 728.620 µs | 82.050 µs | 728.526 µs | 89,945,398.6 |
| `BorrowDetections/4096` | cpu | 11.373 ms | 1.222 ms | 11.373 ms | 92,198,464.9 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Batch.TwoImagesKeepIdentitiesIncludingEmptyResults` | 36.629 µs | 4.648 µs |
| `Batch.QuantizedHeadHonorsScratchAndBatchLimit` | 44.134 µs | 1.744 µs |
| `Batch.OnnxHeadFeedsNamedDecoderWithDynamicBatch` | 500.715 µs | 80.221 µs |

</details>

<details>
<summary>classify.cpp · 3 kernels · 2 scenarios</summary>

[Benchmark](../../../modules/predict/benches/classify.cpp) · [Tests](../../../modules/predict/tests/classify.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ClassifyPoints/262144/0` | cpu | 26.737 ms | 891.485 µs | 26.737 ms | 9,804,535.0 |
| `ClassifyPoints/262144/1` | cpu | 27.623 ms | 1.570 ms | 27.622 ms | 9,490,189.7 |
| `ClassifyPoints/1048576/0` | cpu | 131.676 ms | 10.673 ms | 131.714 ms | 7,963,301.4 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Classify.TransposeRetainsSparseSourceIdsAndFiltersBackground` | 21.991 µs | 530.000 ns |
| `Classify.EmptyAndIncompleteMatrices` | 14.488 µs | 161.000 ns |

</details>

<details>
<summary>contract.cpp · 6 kernels · 3 scenarios</summary>

[Benchmark](../../../modules/predict/benches/contract.cpp) · [Tests](../../../modules/predict/tests/contract.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `UnpackChannels/262144` | cpu | 1.721 ms | 52.755 µs | 1.721 ms | 304,562,500.6 |
| `UnpackChannels/4194304` | cpu | 28.289 ms | 1.502 ms | 28.289 ms | 296,529,631.7 |
| `UnpackRaw/131072` | cpu | 615.812 µs | 7.332 µs | 615.822 µs | 1,702,752,480.6 |
| `UnpackRaw/1048576` | cpu | 4.955 ms | 7.600 µs | 4.955 ms | 1,692,951,219.9 |
| `MapPorts/256` | cpu | 51.732 µs | 4.309 µs | 51.728 µs | 4,948,547.6 |
| `MapPorts/8192` | cpu | 3.045 ms | 164.432 µs | 3.044 ms | 2,690,569.1 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Contract.RequiresBothSidesAndRejectsConflictingLayouts` | 25.168 µs | 471.000 ns |
| `Contract.DequantizesSeparateChannelsAndChecksCapacity` | 12.915 µs | 70.000 ns |
| `Contract.ResolveReorderedPortsWithinEachNamespaceOnly` | 43.493 µs | 540.000 ns |

</details>

<details>
<summary>detect.cpp · 3 kernels · 3 scenarios</summary>

[Benchmark](../../../modules/predict/benches/detect.cpp) · [Tests](../../../modules/predict/tests/detect.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `DecodeCandidates/8400/1` | cpu | 2.703 ms | 206.651 µs | 2.703 ms | 3,107,264.7 |
| `DecodeCandidates/134400/1` | cpu | 51.735 ms | 7.586 ms | 51.735 ms | 2,597,852.4 |
| `DecodeCandidates/134400/0` | cpu | 41.302 ms | 8.516 ms | 41.302 ms | 3,254,068.8 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Detect.FeatureMajorNormalizedCentersAndWeightedScores` | 23.144 µs | 451.000 ns |
| `Detect.RotatedFinalOutputChecksClassAndGeometry` | 20.007 µs | 210.000 ns |
| `Detect.FinalTransposedRowsCheckChannelsBeforeSkippingPadding` | 23.665 µs | 110.000 ns |

</details>

<details>
<summary>local.cpp · 2 kernels · 5 scenarios</summary>

[Benchmark](../../../modules/predict/benches/local.cpp) · [Tests](../../../modules/predict/tests/local.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ElementLabels/10000/real_time` | wall | 337.219 µs | 78.768 µs | 337.219 µs | 29,654,312.6 |
| `ElementLabels/1000000/real_time` | wall | 55.969 ms | 2.758 ms | 55.969 ms | 17,867,113.7 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `LocalTest.PackedClassificationAndExplicitTextVectors` | 1.246 ms | 9.769 µs |
| `LocalTest.ProfilesAndBudgetsFailBeforeReadingPixels` | 667.049 µs | 7.905 µs |
| `LocalTest.SparseImageAndVolumeMasksKeepDifferentAxes` | 960.132 µs | 120.948 µs |
| `LocalTest.SourceElementIdsJointsAndMetricCuboids` | 1.438 ms | 39.545 µs |
| `LocalTest.HundredRefinementsShareOneRealEncoding` | 6.371 ms | 309.765 µs |

</details>

<details>
<summary>map.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../modules/predict/benches/map.cpp) · [Tests](../../../modules/predict/tests/map.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `RestoreCrops/16384` | cpu | 1.553 ms | 85.325 µs | 1.553 ms | 10,547,272.4 |
| `RestoreCrops/131072` | cpu | 13.497 ms | 658.689 µs | 13.495 ms | 9,711,054.8 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Map.CropThenLetterboxRejectsPaddingAndRetainsEdgeBox` | 27.162 µs | 602.000 ns |
| `Map.RotatedAreaSurvivesWithoutEnvelopeInflation` | 14.878 µs | 301.000 ns |

</details>

<details>
<summary>nms.cpp · 9 kernels · 11 scenarios</summary>

[Benchmark](../../../modules/predict/benches/nms.cpp) · [Tests](../../../modules/predict/tests/nms.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `SuppressDuplicates/64` | cpu | 2.696 µs | 234.905 ns | 2.696 µs | 23,738,288.1 |
| `SuppressDuplicates/4096` | cpu | 150.293 µs | 13.173 µs | 150.288 µs | 27,253,458.8 |
| `UnsortedDuplicates/64` | cpu | 3.133 µs | 162.465 ns | 3.133 µs | 20,425,451.5 |
| `UnsortedDuplicates/4096` | cpu | 471.338 µs | 19.486 µs | 471.321 µs | 8,690,158.5 |
| `Mosaic/1024/1` | cpu | 213.620 µs | 10.682 µs | 213.601 µs | 4,793,569.7 |
| `Mosaic/4096/4` | cpu | 2.625 ms | 222.880 µs | 2.625 ms | 6,242,029.3 |
| `Mosaic/32768/1` | cpu | 12.246 ms | 1.939 ms | 12.246 ms | 2,675,909.4 |
| `VoteBoxes/4096` | cpu | 302.419 µs | 47.749 µs | 302.405 µs | 27,088,203.6 |
| `VoteBoxes/65536` | cpu | 6.996 ms | 849.516 µs | 6.997 ms | 18,734,089.7 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Nms.RetuningKeepsOriginalIndicesAndRejectsMissingEvidence` | 41.688 µs | 440.000 ns |
| `Nms.SeamMergesPartialDuplicateAndPreservesNeighbor` | 9.949 µs | 20.000 ns |
| `Nms.StrictThresholdTiesClassAndResourceLimits` | 18.565 µs | 70.000 ns |
| `Nms.RotatedOutlinesDoNotUseEnvelopeIoU` | 127.731 µs | 351.000 ns |
| `Nms.SparseTiesAndWitnessesUseTheOriginalRows` | 27.171 µs | 151.000 ns |
| `Nms.SparseNonmonotoneScoresSelectEarliestHighestRow` | 14.196 µs | 91.000 ns |
| `Nms.SpatialIndexPreservesEveryWitnessAcrossScalesSeamsTiesAndSkips` | 106.693 ms | 872.728 µs |
| `Nms.UnitThresholdNeverSuppressesEvenIdenticalBoxes` | 2.687 ms | 15.008 µs |
| `Nms.LargeAndSmallSurvivorsCompeteInOriginalOrder` | 168.739 µs | 692.000 ns |
| `Nms.BoxVotesPreserveRankAndUseOnlySameClassWitnesses` | 13.686 µs | 171.000 ns |
| `Nms.BoxVotesRejectBrokenWitnessesAndRespectZeroWeight` | 55.745 µs | 781.000 ns |

</details>

<details>
<summary>payload.cpp · 2 kernels · 8 scenarios</summary>

[Benchmark](../../../modules/predict/benches/payload.cpp) · [Tests](../../../modules/predict/tests/payload.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `RetainSparseMask/8192` | cpu | 677.176 µs | 50.871 µs | 677.145 µs | 12,097,290.7 |
| `RetainSparseMask/131072` | cpu | 12.793 ms | 954.630 µs | 12.792 ms | 10,245,923.4 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Payload.ExactRegionIncludesHolesAndRejectsSubstitution` | 147.248 µs | 2.935 µs |
| `Payload.CorrectingAnOrientedBoxPreservesTheOriginalAndNegativeCoverage` | 125.667 µs | 9.188 µs |
| `Payload.MaskSemanticsAreNotInterchangeable` | 396.629 µs | 2.295 µs |
| `Payload.OriginalPointAndMeshIdsAndCalibratedCuboidsSurvive` | 306.708 µs | 10.128 µs |
| `Payload.ClassificationSkeletonAndTrackDoNotInventGeometry` | 315.485 µs | 9.016 µs |
| `Payload.ExtendingAnExistingTrackRetainsTheLockedHumanAnchor` | 91.543 µs | 3.817 µs |
| `Payload.OverlappingPanopticCellsFailBeforePublication` | 29.455 µs | 99.000 ns |
| `Payload.RefusesStaleMissingAndUnboundedInputs` | 29.756 µs | 310.000 ns |

</details>

<details>
<summary>prompt.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../modules/predict/benches/prompt.cpp) · [Tests](../../../modules/predict/tests/prompt.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `GuideClicks/256` | cpu | 3.375 ms | 673.527 µs | 3.375 ms | 19,420,137.3 |
| `GuideClicks/4096` | cpu | 50.984 ms | 5.659 ms | 50.984 ms | 20,566,964.1 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Prompt.ClickPolarityAndBoxFollowCrop` | 20.920 µs | 201.000 ns |
| `Prompt.ReuseRequiresAllThreeKeysAndFailedReplacementPreservesValue` | 13.075 µs | 80.000 ns |

</details>

<details>
<summary>proposal.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../modules/predict/benches/proposal.cpp) · [Tests](../../../modules/predict/tests/proposal.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `DeliverUniqueEvidence/8192` | cpu | 1.623 ms | 208.144 µs | 1.623 ms | 5,048,632.8 |
| `DeliverUniqueEvidence/131072` | cpu | 35.883 ms | 4.923 ms | 35.883 ms | 3,652,768.5 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Proposal.RegionSurvivesItsSourceAndUsesVersionOneWireIdentity` | 38.352 µs | 49.000 ns |
| `Proposal.ClassAndExactPayloadArePartOfRepeatEvidence` | 27.983 µs | 90.000 ns |
| `Proposal.StalePromptsCannotReplaceEdits` | 21.490 µs | 41.000 ns |

</details>

<details>
<summary>run.cpp · 4 kernels · 8 scenarios</summary>

[Benchmark](../../../modules/predict/benches/run.cpp) · [Tests](../../../modules/predict/tests/run.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `DispatchPrepared/256/real_time` | wall | 3.707 ms | 62.987 µs | 3.707 ms | 2,209,702.9 |
| `DispatchPrepared/2048/real_time` | wall | 27.493 ms | 2.595 ms | 27.493 ms | 2,383,714.8 |
| `RunPrepared/256/real_time` | wall | 3.229 ms | 188.319 µs | 3.229 ms | 2,536,951.2 |
| `RunPrepared/2048/real_time` | wall | 27.589 ms | 2.141 ms | 27.589 ms | 2,375,412.5 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `QuantizedRun.ChannelFirstInputAndFieldFirstOutputUseIndependentScales` | 867.076 µs | 50.275 µs |
| `Run.WorkspaceRechecksLimitsAndNeverReusesCapturedPixels` | 1.098 ms | 14.667 µs |
| `Run.OneDispatchKeepsNegativeImagesAndOptionalBoundaries` | 870.273 µs | 16.381 µs |
| `Run.RestoresCroppedPixelsToTheFullFrame` | 809.559 µs | 63.990 µs |
| `Run.NearestResizeUsesTheRecordedPixelEdgeMap` | 923.603 µs | 211.028 µs |
| `Run.SavedProfilesUseTheSameDetectorRulesWithoutDispatch` | 649.976 µs | 31.398 µs |
| `Run.RejectsAmbiguityAndBudgetsBeforeDispatch` | 779.221 µs | 176.583 µs |
| `Run.RejectNonadjacentDuplicatesWithoutReorderingValidRequests` | 804.378 µs | 12.795 µs |

</details>

<details>
<summary>sam.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../modules/predict/benches/sam.cpp) · [Tests](../../../modules/predict/tests/sam.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `SamClickHistory/1/real_time` | wall | 113.740 µs | 9.431 µs | 113.740 µs | 36,012,078.7 |
| `SamClickHistory/256/real_time` | wall | 4.339 ms | 325.144 µs | 4.339 ms | 241,679,946.9 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Sam.RoundedCanvasAndSourceCoordinates` | 3.407 µs | 121.000 ns |
| `Sam.RejectsInvalidGeometryAndClickHistory` | 49.463 µs | 20.000 ns |

</details>

<details>
<summary>score.cpp · 3 kernels · 4 scenarios</summary>

[Benchmark](../../../modules/predict/benches/score.cpp) · [Tests](../../../modules/predict/tests/score.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `RankClasses/80/1/65536` | cpu | 58.042 ms | 7.765 ms | 58.059 ms | 90,329,072.1 |
| `RankClasses/1000/1/8192` | cpu | 73.037 ms | 7.582 ms | 73.037 ms | 112,162,497.6 |
| `RankClasses/1000/5/8192` | cpu | 107.331 ms | 3.922 ms | 107.345 ms | 76,324,589.4 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Score.BackgroundParticipatesInSoftmaxAndTiesKeepChannelOrder` | 17.373 µs | 30.000 ns |
| `Score.StrideThresholdObjectnessAndBadData` | 20.188 µs | 201.000 ns |
| `Score.WideStridedSoftmaxKeepsTheExactWinnerBeyondTheWorkspace` | 1.489 ms | 11.371 µs |
| `Score.ZeroWeightTiesRetainFirstAllowedLabelAndRejectInvalidBackground` | 20.729 µs | 2.554 µs |

</details>

<details>
<summary>segment.cpp · 4 kernels · 4 scenarios</summary>

[Benchmark](../../../modules/predict/benches/segment.cpp) · [Tests](../../../modules/predict/tests/segment.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `RestoreSparse/512` | cpu | 775.683 ns | 41.366 ns | 775.593 ns | 337,952,420,543.1 |
| `RestoreSparse/2048` | cpu | 2.670 µs | 278.494 ns | 2.669 µs | 1,571,059,726,017.1 |
| `ThresholdVolume/4` | cpu | 15.021 ms | 1.231 ms | 15.021 ms | 69,806,406.9 |
| `ThresholdVolume/32` | cpu | 107.034 ms | 9.904 ms | 107.050 ms | 78,373,490.1 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Segment.LogitsProduceMaximalRunsOnEachPlane` | 12.113 µs | 321.000 ns |
| `Segment.PrototypeMixAndWindowRestoreExcludeCroppedPixels` | 19.177 µs | 302.000 ns |
| `Segment.IdentityWindowsClipSparseRunsInSourceSpace` | 22.823 µs | 290.000 ns |
| `Segment.IdentityPathWithDifferentGridStillSamplesPixelCenters` | 11.371 µs | 69.000 ns |

</details>

<details>
<summary>spatial.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../modules/predict/benches/spatial.cpp) · [Tests](../../../modules/predict/tests/spatial.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `RestoreCuboids/8192` | cpu | 2.541 ms | 27.330 µs | 2.541 ms | 3,223,820.5 |
| `RestoreCuboids/131072` | cpu | 40.645 ms | 820.642 µs | 40.645 ms | 3,224,832.5 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Spatial.MissingJointAndPaddedLocationPreserveIds` | 10.950 µs | 301.000 ns |
| `Spatial.BottomAnchorAndMetricConversion` | 19.356 µs | 1.191 µs |
| `Spatial.RelativeDepthStaysRelative` | 11.802 µs | 751.000 ns |

</details>

<details>
<summary>tiles.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../modules/predict/benches/tiles.cpp) · [Tests](../../../modules/predict/tests/tiles.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `PlanWindows/64` | cpu | 17.791 µs | 213.186 ns | 17.789 µs | 230,223,745.2 |
| `PlanWindows/1024` | cpu | 5.018 ms | 85.438 µs | 5.017 ms | 208,946,916.1 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Tiles.AnchorsLastCropAndClampsOversizedDimensions` | 17.233 µs | 331.000 ns |
| `Tiles.TiledDispatchKeepsOrderAndOnlySubmitsTheShortTail` | 838.303 µs | 19.918 µs |

</details>

<details>
<summary>track.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../modules/predict/benches/track.cpp) · [Tests](../../../modules/predict/tests/track.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `TrackAdjacentFrames/32/real_time` | wall | 1.444 ms | 71.347 µs | 1.444 ms | 2,836,021.1 |
| `TrackAdjacentFrames/512/real_time` | wall | 284.290 ms | 31.165 ms | 284.290 ms | 230,524.8 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Tracker.KeepsUniqueMatchesAtThresholdAndBreaksAtGaps` | 10.289 µs | 220.000 ns |
| `Tracker.NeverCopiesAnIdentityAcrossATie` | 6.923 µs | 40.000 ns |
| `Tracker.FailurePreservesPriorFrame` | 28.243 µs | 101.000 ns |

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

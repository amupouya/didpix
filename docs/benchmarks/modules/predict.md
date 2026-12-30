# predict · modules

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

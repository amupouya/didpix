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
| `BorrowDetections/256` | CPU | 1.066 ms | 66.49 µs | 1.067 ms | 61,450,312 |
| `BorrowDetections/4096` | CPU | 17.150 ms | 1.275 ms | 17.150 ms | 61,142,203 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Batch.TwoImagesKeepIdentitiesIncludingEmptyResults` | 46.59 µs | 4.38 µs |
| `Batch.QuantizedHeadHonorsScratchAndBatchLimit` | 56.79 µs | 1.12 µs |
| `Batch.OnnxHeadFeedsNamedDecoderWithDynamicBatch` | 611.18 µs | 4.32 µs |

</details>

### classify

[Benchmark](../../../modules/predict/benches/classify.cpp) · [Correctness tests](../../../modules/predict/tests/classify.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ClassifyPoints/262144/0` | CPU | 35.805 ms | 419.76 µs | 35.805 ms | 7,321,388 |
| `ClassifyPoints/262144/1` | CPU | 36.866 ms | 776.59 µs | 36.867 ms | 7,110,745 |
| `ClassifyPoints/1048576/0` | CPU | 164.769 ms | 7.312 ms | 164.806 ms | 6,363,917 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Classify.TransposeRetainsSparseSourceIdsAndFiltersBackground` | 29.59 µs | 641.0 ns |
| `Classify.EmptyAndIncompleteMatrices` | 19.40 µs | 611.0 ns |

</details>

### contract

[Benchmark](../../../modules/predict/benches/contract.cpp) · [Correctness tests](../../../modules/predict/tests/contract.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `UnpackChannels/262144` | CPU | 2.132 ms | 39.05 µs | 2.135 ms | 245,928,098 |
| `UnpackChannels/4194304` | CPU | 33.250 ms | 1.077 ms | 33.251 ms | 252,285,465 |
| `MapPorts/256` | CPU | 67.93 µs | 741.2 ns | 67.93 µs | 3,768,345 |
| `MapPorts/8192` | CPU | 3.722 ms | 254.24 µs | 3.725 ms | 2,200,725 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Contract.RequiresBothSidesAndRejectsConflictingLayouts` | 33.63 µs | 420.0 ns |
| `Contract.DequantizesSeparateChannelsAndChecksCapacity` | 16.62 µs | 41.0 ns |
| `Contract.ResolveReorderedPortsWithinEachNamespaceOnly` | 58.51 µs | 90.0 ns |

</details>

### detect

[Benchmark](../../../modules/predict/benches/detect.cpp) · [Correctness tests](../../../modules/predict/tests/detect.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `DecodeCandidates/8400/1` | CPU | 4.020 ms | 122.53 µs | 4.021 ms | 2,089,315 |
| `DecodeCandidates/134400/1` | CPU | 68.333 ms | 351.94 µs | 68.348 ms | 1,966,849 |
| `DecodeCandidates/134400/0` | CPU | 58.985 ms | 1.351 ms | 58.985 ms | 2,278,564 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Detect.FeatureMajorNormalizedCentersAndWeightedScores` | 29.11 µs | 301.0 ns |
| `Detect.RotatedFinalOutputChecksClassAndGeometry` | 25.38 µs | 20.0 ns |
| `Detect.FinalTransposedRowsCheckChannelsBeforeSkippingPadding` | 30.51 µs | 49.0 ns |

</details>

### map

[Benchmark](../../../modules/predict/benches/map.cpp) · [Correctness tests](../../../modules/predict/tests/map.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `RestoreCrops/16384` | CPU | 2.326 ms | 89.06 µs | 2.330 ms | 7,042,372 |
| `RestoreCrops/131072` | CPU | 18.333 ms | 146.33 µs | 18.332 ms | 7,149,572 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Map.CropThenLetterboxRejectsPaddingAndRetainsEdgeBox` | 36.88 µs | 230.0 ns |
| `Map.RotatedAreaSurvivesWithoutEnvelopeInflation` | 20.55 µs | 2.20 µs |

</details>

### nms

[Benchmark](../../../modules/predict/benches/nms.cpp) · [Correctness tests](../../../modules/predict/tests/nms.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `SuppressDuplicates/64` | CPU | 3.53 µs | 64.0 ns | 3.53 µs | 18,121,670 |
| `SuppressDuplicates/4096` | CPU | 204.60 µs | 2.02 µs | 204.59 µs | 20,019,175 |
| `UnsortedDuplicates/64` | CPU | 4.30 µs | 124.6 ns | 4.30 µs | 14,887,602 |
| `UnsortedDuplicates/4096` | CPU | 546.66 µs | 31.38 µs | 546.62 µs | 7,492,726 |
| `Mosaic/1024/1` | CPU | 259.53 µs | 7.86 µs | 259.52 µs | 3,945,569 |
| `Mosaic/4096/4` | CPU | 3.029 ms | 200.11 µs | 3.029 ms | 5,408,927 |
| `Mosaic/32768/1` | CPU | 16.405 ms | 1.912 ms | 16.405 ms | 1,997,431 |
| `CocoAtlas` | CPU | 39.803 ms | 763.94 µs | 39.802 ms | 912,880 |

<details>
<summary>Debug scenarios (8)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Nms.SeamMergesPartialDuplicateAndPreservesNeighbor` | 12.94 µs | 160.0 ns |
| `Nms.StrictThresholdTiesClassAndResourceLimits` | 36.23 µs | 10.0 ns |
| `Nms.RotatedOutlinesDoNotUseEnvelopeIoU` | 155.44 µs | 1.85 µs |
| `Nms.SparseTiesAndWitnessesUseTheOriginalRows` | 34.52 µs | 70.0 ns |
| `Nms.SparseNonmonotoneScoresSelectEarliestHighestRow` | 18.20 µs | 41.0 ns |
| `Nms.SpatialIndexPreservesEveryWitnessAcrossScalesSeamsTiesAndSkips` | 137.962 ms | 563.29 µs |
| `Nms.UnitThresholdNeverSuppressesEvenIdenticalBoxes` | 3.877 ms | 7.31 µs |
| `Nms.LargeAndSmallSurvivorsCompeteInOriginalOrder` | 247.08 µs | 1.21 µs |

</details>

### prompt

[Benchmark](../../../modules/predict/benches/prompt.cpp) · [Correctness tests](../../../modules/predict/tests/prompt.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `GuideClicks/256` | CPU | 3.955 ms | 81.16 µs | 3.955 ms | 16,569,702 |
| `GuideClicks/4096` | CPU | 65.243 ms | 986.92 µs | 65.243 ms | 16,071,875 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Prompt.ClickPolarityAndBoxFollowCrop` | 28.01 µs | 561.0 ns |
| `Prompt.ReuseRequiresAllThreeKeysAndFailedReplacementPreservesValue` | 17.13 µs | 310.0 ns |

</details>

### proposal

[Benchmark](../../../modules/predict/benches/proposal.cpp) · [Correctness tests](../../../modules/predict/tests/proposal.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `DeliverUniqueEvidence/8192` | CPU | 2.216 ms | 104.76 µs | 2.216 ms | 3,697,489 |
| `DeliverUniqueEvidence/131072` | CPU | 42.312 ms | 1.762 ms | 42.312 ms | 3,097,770 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Proposal.ClassAndExactPayloadArePartOfRepeatEvidence` | 32.64 µs | 261.0 ns |
| `Proposal.StalePromptsCannotReplaceEdits` | 23.91 µs | 661.0 ns |

</details>

### run

[Benchmark](../../../modules/predict/benches/run.cpp) · [Correctness tests](../../../modules/predict/tests/run.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `RunPrepared/256/real_time` | WALL | 4.913 ms | 143.16 µs | 4.913 ms | 1,667,394 |
| `RunPrepared/2048/real_time` | WALL | 39.626 ms | 161.01 µs | 39.626 ms | 1,653,863 |

<details>
<summary>Debug scenarios (7)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `QuantizedRun.ChannelFirstInputAndFieldFirstOutputUseIndependentScales` | 688.52 µs | 9.90 µs |
| `Run.OneDispatchKeepsNegativeImagesAndOptionalBoundaries` | 540.65 µs | 4.98 µs |
| `Run.RestoresCroppedPixelsToTheFullFrame` | 528.90 µs | 1.91 µs |
| `Run.NearestResizeUsesTheRecordedPixelEdgeMap` | 586.34 µs | 6.67 µs |
| `Run.SavedProfilesUseTheSameDetectorRulesWithoutDispatch` | 466.50 µs | 3.36 µs |
| `Run.RejectsAmbiguityAndBudgetsBeforeDispatch` | 564.86 µs | 22.48 µs |
| `Run.RejectNonadjacentDuplicatesWithoutReorderingValidRequests` | 588.86 µs | 52.10 µs |

</details>

### score

[Benchmark](../../../modules/predict/benches/score.cpp) · [Correctness tests](../../../modules/predict/tests/score.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `RankClasses/80/1/65536` | CPU | 77.809 ms | 897.35 µs | 77.809 ms | 67,381,763 |
| `RankClasses/1000/1/8192` | CPU | 118.132 ms | 3.665 ms | 118.153 ms | 69,345,944 |
| `RankClasses/1000/5/8192` | CPU | 143.240 ms | 7.531 ms | 143.241 ms | 57,190,688 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Score.BackgroundParticipatesInSoftmaxAndTiesKeepChannelOrder` | 20.33 µs | 90.0 ns |
| `Score.StrideThresholdObjectnessAndBadData` | 25.20 µs | 91.0 ns |
| `Score.WideStridedSoftmaxKeepsTheExactWinnerBeyondTheWorkspace` | 1.895 ms | 351.0 ns |
| `Score.ZeroWeightTiesRetainFirstAllowedLabelAndRejectInvalidBackground` | 22.08 µs | 1.58 µs |

</details>

### segment

[Benchmark](../../../modules/predict/benches/segment.cpp) · [Correctness tests](../../../modules/predict/tests/segment.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `RestoreSparse/512` | CPU | 1.20 µs | 106.0 ns | 1.20 µs | 217,613,210,582 |
| `RestoreSparse/2048` | CPU | 3.95 µs | 52.5 ns | 3.95 µs | 1,062,461,105,649 |
| `ThresholdVolume/4` | CPU | 17.022 ms | 638.19 µs | 17.022 ms | 61,599,695 |
| `ThresholdVolume/32` | CPU | 140.815 ms | 5.208 ms | 140.816 ms | 59,571,961 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Segment.LogitsProduceMaximalRunsOnEachPlane` | 14.35 µs | 190.0 ns |
| `Segment.PrototypeMixAndWindowRestoreExcludeCroppedPixels` | 22.76 µs | 221.0 ns |
| `Segment.IdentityWindowsClipSparseRunsInSourceSpace` | 27.46 µs | 300.0 ns |
| `Segment.IdentityPathWithDifferentGridStillSamplesPixelCenters` | 13.04 µs | 190.0 ns |

</details>

### spatial

[Benchmark](../../../modules/predict/benches/spatial.cpp) · [Correctness tests](../../../modules/predict/tests/spatial.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `RestoreCuboids/8192` | CPU | 2.889 ms | 61.23 µs | 2.889 ms | 2,835,531 |
| `RestoreCuboids/131072` | CPU | 47.496 ms | 1.420 ms | 47.497 ms | 2,759,667 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Spatial.MissingJointAndPaddedLocationPreserveIds` | 12.84 µs | 391.0 ns |
| `Spatial.BottomAnchorAndMetricConversion` | 22.91 µs | 90.0 ns |
| `Spatial.RelativeDepthStaysRelative` | 13.35 µs | 49.0 ns |

</details>

[All reports](../README.md) · [Reproduce locally](../../../benches/README.md)

# fmt · modules

[All reports](../README.md) · [Method](../README.md#method) · [Tutorial](../../tutor/media.md) · [Component](../../../modules/fmt)

**25 file pairs · 50 Release cases · 125 Debug scenarios**

Dataset adapters, label import and export. Each format has its own representation and validation rules.

## Measurements

[coco](#coco) · [coco_write](#coco_write) · [custom](#custom) · [custom_rows](#custom_rows) · [cvat](#cvat) · [cvat_track](#cvat_track) · [ids](#ids) · [kitti](#kitti) · [labelme](#labelme) · [layout](#layout) · [loss](#loss) · [nus](#nus) · [nus_links](#nus_links) · [oid](#oid) · [openlabel](#openlabel) · [openlabel_pose](#openlabel_pose) · [profile](#profile) · [record](#record) · [rle](#rle) · [tf](#tf) · [voc](#voc) · [voc_lists](#voc_lists) · [voc_mask](#voc_mask) · [yolo](#yolo) · [yolo_txt](#yolo_txt)

Median and MAD use the indicated clock. Wall is the median elapsed time.
Units/s counts the work units defined in each source. Open a scenario table
for full test times including fixtures and assertions.

### coco

[Benchmark](../../../modules/fmt/benches/coco.cpp) · [Correctness tests](../../../modules/fmt/tests/coco.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `DecodePanopticRgb/512` | CPU | 419.61 µs | 9.31 µs | 423.70 µs | 624,727,660 |
| `DecodePanopticRgb/2048` | CPU | 5.940 ms | 659.01 µs | 5.940 ms | 706,114,519 |

<details>
<summary>Debug scenarios (12)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `CocoRgb.KnownRgbIdsAndShuffledDescriptors` | 43.75 µs | 492.0 ns |
| `CocoRgb.RejectInvalidDescriptionsBeforeEmission` | 77.07 µs | 642.0 ns |
| `CocoProfile.WireNamesAndExternalInputs` | 95.90 µs | 521.0 ns |
| `CocoProbe.OnlyDirectFieldsCanConfirmATask` | 215.52 µs | 3.23 µs |
| `CocoDocument.BoundedFileAndMemorySelectionsUseTheSamePhysicalRows` | 1.924 ms | 75.31 µs |
| `CocoIndex.ShuffledTablesExactIdsAndSingleByteChunks` | 227.49 µs | 1.26 µs |
| `CocoIndex.LimitsDuplicateFieldsReferencesAndMalformedDocuments` | 700.30 µs | 7.35 µs |
| `CocoIndex.LargeSelectionKeepsOriginalOrderAndRejectsLateFailures` | 104.986 ms | 802.28 µs |
| `CocoIndex.MalformedIdentifiersAndInvalidUtf8` | 272.47 µs | 4.75 µs |
| `CocoRead.IndependentBoxesMasksExtensionsAndSelection` | 740.07 µs | 5.08 µs |
| `CocoRead.KeypointsAndPanopticLinks` | 368.32 µs | 4.02 µs |
| `CocoRead.ResultFamiliesAndBadLengths` | 428.81 µs | 1.17 µs |

</details>

### coco_write

[Benchmark](../../../modules/fmt/benches/coco_write.cpp) · [Correctness tests](../../../modules/fmt/tests/coco_write.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `WriteCocoInstances/4096` | CPU | 3.095 ms | 210.29 µs | 3.095 ms | 1,323,555 |
| `WriteCocoInstances/32768` | CPU | 25.700 ms | 1.827 ms | 25.700 ms | 1,275,033 |

<details>
<summary>Debug scenarios (5)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `CocoWrite.AuthoredAreaRleAndIndependentShapeBindings` | 452.30 µs | 7.72 µs |
| `CocoWrite.LossRevisionSinkAndHostileExtensionGuards` | 614.42 µs | 8.26 µs |
| `CocoWrite.PoseOrderSkeletonAndIndependentPolygonParts` | 588.57 µs | 2.26 µs |
| `CocoWrite.PanopticRequiresCompleteMaskEvidence` | 456.24 µs | 1.79 µs |
| `CocoWrite.AllResultDialectsUseExternalCatalog` | 482.60 µs | 1.77 µs |

</details>

### custom

[Benchmark](../../../modules/fmt/benches/custom.cpp) · [Correctness tests](../../../modules/fmt/tests/custom.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ReadExtendedCsv/4096` | CPU | 1.371 ms | 38.06 µs | 1.372 ms | 2,988,577 |
| `ReadExtendedCsv/65536` | CPU | 23.991 ms | 1.551 ms | 23.992 ms | 2,731,671 |

<details>
<summary>Debug scenarios (6)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `CustomCSV.QuotedHeadersAndDistinctPresence` | 403.71 µs | 4.48 µs |
| `CustomCSV.TabAndExplicitEscapeDialect` | 209.07 µs | 2.50 µs |
| `CustomCSV.WideExtensionsRetainOrderAndCannotShadowOutputNames` | 4.781 ms | 7.51 µs |
| `CustomJSON.NestedObjectsArraysAndExtensions` | 573.81 µs | 15.83 µs |
| `CustomJSON.LineBoundariesLimitsAndCancellation` | 20.053 ms | 7.75 µs |
| `CustomJSON.WriterConflictsAndApproval` | 475.73 µs | 13.68 µs |

</details>

### custom_rows

[Benchmark](../../../modules/fmt/benches/custom_rows.cpp) · [Correctness tests](../../../modules/fmt/tests/custom_rows.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `JoinSampleKeys/4096` | CPU | 2.115 ms | 275.75 µs | 2.114 ms | 1,937,070 |
| `JoinSampleKeys/65536` | CPU | 48.152 ms | 1.403 ms | 48.153 ms | 1,361,024 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `CustomRows.GroupAndJoinByTypedNamespace` | 169.45 µs | 9.20 µs |
| `CustomRows.DeclaredSpatialReference` | 112.17 µs | 200.0 ns |

</details>

### cvat

[Benchmark](../../../modules/fmt/benches/cvat.cpp) · [Correctness tests](../../../modules/fmt/tests/cvat.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ParseImageAnnotations/512` | CPU | 3.264 ms | 236.64 µs | 3.264 ms | 156,868 |
| `ParseImageAnnotations/8192` | CPU | 53.954 ms | 3.099 ms | 53.954 ms | 151,833 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `CvatImage.KnownGeometryAndOffsets` | 452.14 µs | 2.29 µs |
| `CvatImage.CheckedStreamingAndExtensions` | 1.171 ms | 3.07 µs |
| `CvatImage.LimitsAndInvalidXml` | 1.083 ms | 4.70 µs |
| `CvatImage.BoundedScanAndCancellation` | 8.367 ms | 51.08 µs |

</details>

### cvat_track

[Benchmark](../../../modules/fmt/benches/cvat_track.cpp) · [Correctness tests](../../../modules/fmt/tests/cvat_track.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `FindTrackObservations/4096` | CPU | 201.37 µs | 8.00 µs | 201.37 µs | 20,340,849 |
| `FindTrackObservations/32768` | CPU | 2.952 ms | 71.59 µs | 2.955 ms | 11,101,942 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `CvatTrack.TwoSensorsSameWireIdAndIndependentTime` | 320.19 µs | 8.61 µs |
| `CvatTrack.FixedAttributesOrderAndExport` | 1.005 ms | 1.37 µs |
| `CvatTrack.SkeletonElementVisibilityAndOrdering` | 264.96 µs | 3.08 µs |

</details>

### ids

[Benchmark](../../../modules/fmt/benches/ids.cpp) · [Correctness tests](../../../modules/fmt/tests/ids.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ResolveWireIds/64` | CPU | 1.93 µs | 44.7 ns | 1.93 µs | 33,154,741 |
| `ResolveWireIds/4096` | CPU | 125.54 µs | 6.26 µs | 125.53 µs | 32,625,943 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Ids.TypedKeysAndNamespaces` | 56.72 µs | 711.0 ns |
| `Ids.DuplicatesOverflowAndMismatchedEvidence` | 43.16 µs | 70.0 ns |
| `Ids.DenseOrderIsExplicitAndInvertible` | 18.23 µs | 30.0 ns |
| `Ids.MigrationRetainsAmbiguityAndMergeRisk` | 82.08 µs | 1.33 µs |

</details>

### kitti

[Benchmark](../../../modules/fmt/benches/kitti.cpp) · [Correctness tests](../../../modules/fmt/tests/kitti.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ReadKittiBoxes/4096` | CPU | 2.641 ms | 111.26 µs | 2.644 ms | 1,551,045 |
| `ReadKittiBoxes/65536` | CPU | 44.829 ms | 2.245 ms | 44.830 ms | 1,461,902 |

<details>
<summary>Debug scenarios (7)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `KittiObject.CameraAxesAndIndependentObservationAngle` | 73.21 µs | 119.0 ns |
| `KittiObject.SentinelsAndPartialEvidence` | 101.26 µs | 4.96 µs |
| `KittiObject.BoundsBatchesAndDelivery` | 10.891 ms | 94.17 µs |
| `KittiTracking.FrameAndTruncationAreProfileSpecific` | 206.69 µs | 1.89 µs |
| `KittiCalibration.ExactResourceMatrixAndDialect` | 318.16 µs | 2.32 µs |
| `KittiCalibration.TrackingKeysPreserveCameraSlotsAndTranslations` | 94.27 µs | 281.0 ns |
| `KittiCalibration.OptionalColonDoesNotCreateAnotherCamera` | 70.55 µs | 301.0 ns |

</details>

### labelme

[Benchmark](../../../modules/fmt/benches/labelme.cpp) · [Correctness tests](../../../modules/fmt/tests/labelme.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ParseLabelMeShapes/512` | CPU | 489.68 µs | 7.95 µs | 489.62 µs | 1,045,583 |
| `ParseLabelMeShapes/8192` | CPU | 8.023 ms | 95.28 µs | 8.023 ms | 1,021,085 |

<details>
<summary>Debug scenarios (7)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `LabelMe.KnownDocumentGroupsAndCircleEvidence` | 404.84 µs | 6.90 µs |
| `LabelMe.DefaultPolygonAndTypedGroupsShareOnePointBudget` | 243.69 µs | 1.87 µs |
| `LabelMe.AbsentNullAndConflictingImages` | 19.670 ms | 2.26 µs |
| `LabelMe.MaskEndpointsAreInclusiveAndImageBytesAreOpaque` | 212.76 µs | 4.20 µs |
| `LabelMe.NamedPointsLinesAndIndependentGroupKeys` | 281.08 µs | 1.89 µs |
| `LabelMe.InvalidInputsLimitsAndCancellation` | 1.223 ms | 421.0 ns |
| `LabelMe.LargeGroupBatchDoesNotMergeAnonymousShapes` | 67.135 ms | 1.550 ms |

</details>

### layout

[Benchmark](../../../modules/fmt/benches/layout.cpp) · [Correctness tests](../../../modules/fmt/tests/layout.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `PairSidecarFiles/4096` | CPU | 2.440 ms | 41.26 µs | 2.440 ms | 1,678,925 |
| `PairSidecarFiles/32768` | CPU | 21.513 ms | 411.92 µs | 21.513 ms | 1,523,138 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Layout.RelativeStemsAndPhysicalEvidence` | 35.79 µs | 390.0 ns |
| `Layout.AmbiguityAndDestinationConflicts` | 68.01 µs | 180.0 ns |
| `Layout.RejectEscapesAndBoundText` | 58.38 µs | 110.0 ns |
| `Layout.EmbeddedRangeIsRelativeAndPinned` | 9.25 µs | 41.0 ns |

</details>

### loss

[Benchmark](../../../modules/fmt/benches/loss.cpp) · [Correctness tests](../../../modules/fmt/tests/loss.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `AggregateFieldLoss/4096` | CPU | 1.212 ms | 67.40 µs | 1.212 ms | 3,378,178 |
| `AggregateFieldLoss/65536` | CPU | 27.596 ms | 1.228 ms | 27.596 ms | 2,374,867 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Loss.CountsAcrossChunksAreIndependentOfWitnessCap` | 24.17 µs | 90.0 ns |
| `Loss.DecisionsAreScopedToExactFactsAndPinnedVersions` | 99.37 µs | 1.27 µs |
| `Loss.MissingSidecarsAndBlockers` | 44.58 µs | 60.0 ns |
| `Loss.JoinByIdentityAndMeasureOnlyContinuousFields` | 65.44 µs | 261.0 ns |

</details>

### nus

[Benchmark](../../../modules/fmt/benches/nus.cpp) · [Correctness tests](../../../modules/fmt/tests/nus.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ReadNuScenesAttributes/4096` | CPU | 5.500 ms | 144.99 µs | 5.500 ms | 744,773 |
| `ReadNuScenesAttributes/32768` | CPU | 47.932 ms | 392.84 µs | 47.932 ms | 683,628 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `NuScenes.IndependentTicksAndTransformChain` | 529.45 µs | 5.82 µs |
| `NuScenes.PointOrderAndScopedExtensionTokens` | 1.008 ms | 200.0 ns |
| `NuScenes.SelectionRequiresExplicitClosure` | 765.16 µs | 1.08 µs |
| `NuScenes.ForeignKeysAndBrokenSweep` | 1.654 ms | 1.66 µs |

</details>

### nus_links

[Benchmark](../../../modules/fmt/benches/nus_links.cpp) · [Correctness tests](../../../modules/fmt/tests/nus_links.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ResolveAttributeTokens/4096` | CPU | 850.82 µs | 24.61 µs | 850.80 µs | 4,814,160 |
| `ResolveAttributeTokens/32768` | CPU | 10.998 ms | 672.83 µs | 10.998 ms | 2,979,495 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `NuScenesLinks.AnnotationCenterAxesAndOptionalVisibility` | 449.12 µs | 561.0 ns |
| `NuScenesLinks.LargeTableAndInvalidRecords` | 41.991 ms | 414.59 µs |

</details>

### oid

[Benchmark](../../../modules/fmt/benches/oid.cpp) · [Correctness tests](../../../modules/fmt/tests/oid.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ReadOpenImagesCsv/4096` | CPU | 1.507 ms | 62.25 µs | 1.507 ms | 2,718,758 |
| `ReadOpenImagesCsv/65536` | CPU | 25.888 ms | 2.172 ms | 25.887 ms | 2,531,555 |

<details>
<summary>Debug scenarios (7)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `OpenImages.QuotedRowsAcrossSingleByteChunks` | 223.66 µs | 1.24 µs |
| `OpenImages.VerificationIsScopedAndMachineScoresAreNotCoverage` | 83.82 µs | 491.0 ns |
| `OpenImages.AllFlagsAndPointVotes` | 211.17 µs | 210.0 ns |
| `OpenImages.ShuffledTablesAndMaskFiles` | 386.55 µs | 7.36 µs |
| `OpenImages.HierarchyPreservesRepeatedClassesAcrossBranches` | 76.45 µs | 240.0 ns |
| `OpenImages.BoundedScanAndWriterFailures` | 8.571 ms | 20.31 µs |
| `OpenImages.PointIdUsesCanonicalNameThenAliasInAnyColumn` | 85.77 µs | 781.0 ns |

</details>

### openlabel

[Benchmark](../../../modules/fmt/benches/openlabel.cpp) · [Correctness tests](../../../modules/fmt/tests/openlabel.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ReadOpenLabelObjects/512` | CPU | 4.926 ms | 265.49 µs | 4.926 ms | 103,943 |
| `ReadOpenLabelObjects/8192` | CPU | 77.874 ms | 4.023 ms | 77.875 ms | 105,195 |

<details>
<summary>Debug scenarios (5)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `OpenLabel.StaticElementsAndDirectedRelationCycle` | 9.217 ms | 30.60 µs |
| `OpenLabel.ClosedIntervalsAndFrameMembership` | 3.751 ms | 8.55 µs |
| `OpenLabel.SchemaAndResourceLimits` | 5.028 ms | 5.67 µs |
| `OpenLabel.ValidatedEditsAndCheckedChunks` | 15.687 ms | 254.35 µs |
| `OpenLabel.RepresentativeFrameBatch` | 22.773 ms | 61.18 µs |

</details>

### openlabel_pose

[Benchmark](../../../modules/fmt/benches/openlabel_pose.cpp) · [Correctness tests](../../../modules/fmt/tests/openlabel_pose.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ParseOpenLabelCuboids/512` | CPU | 51.391 ms | 3.055 ms | 51.392 ms | 9,963 |
| `ParseOpenLabelCuboids/8192` | CPU | 808.362 ms | 17.773 ms | 808.448 ms | 10,134 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `OpenLabelPose.TwoCuboidConventions` | 956.78 µs | 25.77 µs |
| `OpenLabelPose.ParentCyclesAndMissingTransforms` | 892.50 µs | 27.56 µs |

</details>

### profile

[Benchmark](../../../modules/fmt/benches/profile.cpp) · [Correctness tests](../../../modules/fmt/tests/profile.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `FindFormatProfiles/512` | CPU | 198.67 µs | 7.44 µs | 198.68 µs | 2,577,116 |
| `FindFormatProfiles/8192` | CPU | 6.509 ms | 238.74 µs | 6.509 ms | 1,258,530 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Profile.IndependentDirectionsAndUnavailableCodec` | 30.21 µs | 1.74 µs |
| `Profile.AmbiguousQuadNeedsContext` | 62.17 µs | 30.0 ns |
| `Profile.WeakMissingAndConflictingVersions` | 40.45 µs | 281.0 ns |
| `Profile.InvalidDescriptorsAndProbeLimits` | 5.581 ms | 73.61 µs |

</details>

### record

[Benchmark](../../../modules/fmt/benches/record.cpp) · [Correctness tests](../../../modules/fmt/tests/record.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ScanTfRecords/4096` | CPU | 473.47 µs | 4.63 µs | 474.03 µs | 8,650,979 |
| `ScanTfRecords/65536` | CPU | 7.581 ms | 120.26 µs | 7.581 ms | 8,644,847 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Record.ReferenceShardsAndNonzeroOrigin` | 111.05 µs | 69.0 ns |
| `Record.ChecksumsAndTruncationBeforeDelivery` | 429.89 µs | 7.88 µs |
| `Record.ChunkedWritingAndConcatenatedGzip` | 10.670 ms | 63.27 µs |
| `Record.CancelledAndFailedSinksDoNotResume` | 69.28 µs | 3.21 µs |

</details>

### rle

[Benchmark](../../../modules/fmt/benches/rle.cpp) · [Correctness tests](../../../modules/fmt/tests/rle.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `DecodeAlternatingRuns/4096` | CPU | 949.30 µs | 770.4 ns | 949.30 µs | 4,314,740 |
| `DecodeAlternatingRuns/65536` | CPU | 22.156 ms | 1.088 ms | 22.157 ms | 2,957,943 |

<details>
<summary>Debug scenarios (5)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Rle.ColumnMajorAndOffsetRowMajorDiffer` | 47.88 µs | 0.0 ns |
| `Rle.ReferenceVectorsAndSparseHoles` | 267.44 µs | 251.0 ns |
| `Rle.ExhaustiveSmallPlanesAgainstIndependentPixelScan` | 122.836 ms | 66.19 µs |
| `Rle.UniformSpansDoNotNeedDenseWorkspace` | 70.80 µs | 883.0 ns |
| `Rle.MalformedLengthsAndCancellation` | 61.25 µs | 461.0 ns |

</details>

### tf

[Benchmark](../../../modules/fmt/benches/tf.cpp) · [Correctness tests](../../../modules/fmt/tests/tf.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ParseTensorFlowExample/4096` | CPU | 1.518 ms | 37.35 µs | 1.517 ms | 2,698,889 |
| `ParseTensorFlowExample/65536` | CPU | 24.114 ms | 724.15 µs | 24.493 ms | 2,717,721 |

<details>
<summary>Debug scenarios (8)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `TensorFlowWire.IndependentExampleAndSequence` | 83.77 µs | 3.92 µs |
| `TensorFlowWire.DuplicateKeysLengthsAndOneof` | 294.14 µs | 7.00 µs |
| `TensorFlowWire.EmptyAbsentUnknownAndSignedValues` | 110.15 µs | 1.07 µs |
| `TensorFlowSchema.NormalizedBoxesAndOptionalDimensions` | 168.58 µs | 472.0 ns |
| `TensorFlowSchema.MaskAndKeypointCardinality` | 241.41 µs | 7.54 µs |
| `TensorFlowSchema.ExplicitDefaultsOnlyWhenAbsent` | 87.20 µs | 361.0 ns |
| `TensorFlowSchema.TemporalFeaturesRespectTicksAndAlignment` | 166.51 µs | 5.45 µs |
| `TensorFlowShard.CheckedCompressionAndPartialDelivery` | 49.267 ms | 19.86 µs |

</details>

### voc

[Benchmark](../../../modules/fmt/benches/voc.cpp) · [Correctness tests](../../../modules/fmt/tests/voc.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ConvertInclusivePixels/4096` | CPU | 122.79 µs | 7.18 µs | 122.77 µs | 33,357,597 |
| `ConvertInclusivePixels/65536` | CPU | 1.956 ms | 29.82 µs | 1.956 ms | 33,501,403 |

<details>
<summary>Debug scenarios (5)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Voc.PixelConventionsAndPrecision` | 30.41 µs | 1.07 µs |
| `Voc.XmlFlagsExtensionsAndEscaping` | 513.03 µs | 9.86 µs |
| `Voc.RejectDtdDuplicatesAndUnsafeElements` | 819.18 µs | 5.61 µs |
| `Voc.ExplicitRoundingBeforeWritesAndStalePlans` | 531.34 µs | 13.75 µs |
| `Voc.ScopedClassAndAttachmentBindings` | 174.59 µs | 5.47 µs |

</details>

### voc_lists

[Benchmark](../../../modules/fmt/benches/voc_lists.cpp) · [Correctness tests](../../../modules/fmt/tests/voc_lists.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ParseSplitLabels/4096` | CPU | 463.53 µs | 52.42 µs | 463.49 µs | 8,836,630 |
| `ParseSplitLabels/65536` | CPU | 8.361 ms | 724.12 µs | 8.362 ms | 7,838,058 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `VocLists.ClassificationAndSplitEvidence` | 20.301 ms | 13.47 µs |
| `VocLists.ResolveSidecarRootsAndAmbiguities` | 167.58 µs | 792.0 ns |

</details>

### voc_mask

[Benchmark](../../../modules/fmt/benches/voc_mask.cpp) · [Correctness tests](../../../modules/fmt/tests/voc_mask.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `DecodePaletteIds/65536` | CPU | 795.98 µs | 84.15 µs | 795.91 µs | 82,333,859 |
| `DecodePaletteIds/1048576` | CPU | 11.570 ms | 871.84 µs | 11.571 ms | 90,626,463 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `VocMask.KnownPaletteAndNoninvertibleRendering` | 283.08 µs | 6.56 µs |
| `VocMask.IndependentInstanceIndicesAndIgnoreRegions` | 120.97 µs | 6.59 µs |
| `VocMask.EmptyAndVoidOnlyInstances` | 47.08 µs | 701.0 ns |

</details>

### yolo

[Benchmark](../../../modules/fmt/benches/yolo.cpp) · [Correctness tests](../../../modules/fmt/tests/yolo.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ReadYoloVocabulary/512` | CPU | 593.18 µs | 33.66 µs | 593.16 µs | 863,140 |
| `ReadYoloVocabulary/8192` | CPU | 10.325 ms | 476.36 µs | 10.325 ms | 793,414 |

<details>
<summary>Debug scenarios (11)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Yolo.ManifestAndOrderedVocabulary` | 165.96 µs | 491.0 ns |
| `Yolo.ManifestRejectionsAndBounds` | 289.20 µs | 10.34 µs |
| `Yolo.LayoutListsAndDirectories` | 132.22 µs | 872.0 ns |
| `Yolo.ExplicitTaskAndExactCorners` | 230.56 µs | 3.89 µs |
| `Yolo.StableCorrespondenceAndSparseClassRoundTrip` | 141.27 µs | 1.80 µs |
| `Yolo.NormalizedEdgesStayInsideWithoutClippingInvalidSources` | 120.59 µs | 2.23 µs |
| `Yolo.NoImplicitBoundsOrCrowdLoss` | 357.35 µs | 3.59 µs |
| `Yolo.PosePolygonAndOrientedOutputs` | 257.89 µs | 13.02 µs |
| `Yolo.BatchProjectionRetainsOutliersAndInvalidTopology` | 4.467 ms | 34.56 µs |
| `Yolo.ExplicitSpatialLossesAndUnresolvedClasses` | 134.14 µs | 6.66 µs |
| `Yolo.ImportedPoseDistinguishesOriginFromMissingAndRetainsIdentity` | 78.08 µs | 1.17 µs |

</details>

### yolo_txt

[Benchmark](../../../modules/fmt/benches/yolo_txt.cpp) · [Correctness tests](../../../modules/fmt/tests/yolo_txt.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `MapYoloBoxes/4096` | CPU | 88.29 µs | 1.88 µs | 88.28 µs | 46,393,730 |
| `MapYoloBoxes/65536` | CPU | 1.928 ms | 205.36 µs | 1.928 ms | 33,994,975 |

<details>
<summary>Debug scenarios (5)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `YoloText.NonSquarePixelsAndIndependentBounds` | 27.16 µs | 40.0 ns |
| `YoloText.DiagnosticRecoveryAndBytePositions` | 30.54 µs | 61.0 ns |
| `YoloText.ExplicitQuadAndPoseGrammars` | 52.54 µs | 1.25 µs |
| `YoloText.ChunkBoundariesShortestDecimalsAndLimits` | 457.15 µs | 9.35 µs |
| `YoloText.FirstIssueIsIndependentOfBatchSizeAndStopIsObserved` | 40.23 µs | 1.33 µs |

</details>

[All reports](../README.md) · [Reproduce locally](../../../benches/README.md)

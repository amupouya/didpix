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
| `DecodePanopticRgb/512` | CPU | 290.09 µs | 19.30 µs | 291.49 µs | 903,666,116 |
| `DecodePanopticRgb/2048` | CPU | 4.003 ms | 264.93 µs | 4.003 ms | 1,047,800,431 |

<details>
<summary>Debug scenarios (12)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `CocoRgb.KnownRgbIdsAndShuffledDescriptors` | 35.73 µs | 1.36 µs |
| `CocoRgb.RejectInvalidDescriptionsBeforeEmission` | 57.04 µs | 260.0 ns |
| `CocoProfile.WireNamesAndExternalInputs` | 69.79 µs | 802.0 ns |
| `CocoProbe.OnlyDirectFieldsCanConfirmATask` | 161.35 µs | 2.50 µs |
| `CocoDocument.BoundedFileAndMemorySelectionsUseTheSamePhysicalRows` | 1.531 ms | 35.51 µs |
| `CocoIndex.ShuffledTablesExactIdsAndSingleByteChunks` | 208.31 µs | 5.42 µs |
| `CocoIndex.LimitsDuplicateFieldsReferencesAndMalformedDocuments` | 557.74 µs | 31.88 µs |
| `CocoIndex.LargeSelectionKeepsOriginalOrderAndRejectsLateFailures` | 90.122 ms | 419.39 µs |
| `CocoIndex.MalformedIdentifiersAndInvalidUtf8` | 243.97 µs | 11.07 µs |
| `CocoRead.IndependentBoxesMasksExtensionsAndSelection` | 637.40 µs | 14.58 µs |
| `CocoRead.KeypointsAndPanopticLinks` | 334.65 µs | 4.00 µs |
| `CocoRead.ResultFamiliesAndBadLengths` | 367.60 µs | 9.91 µs |

</details>

### coco_write

[Benchmark](../../../modules/fmt/benches/coco_write.cpp) · [Correctness tests](../../../modules/fmt/tests/coco_write.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `WriteCocoInstances/4096` | CPU | 1.990 ms | 127.65 µs | 1.990 ms | 2,058,205 |
| `WriteCocoInstances/32768` | CPU | 15.937 ms | 565.93 µs | 15.937 ms | 2,056,035 |

<details>
<summary>Debug scenarios (5)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `CocoWrite.AuthoredAreaRleAndIndependentShapeBindings` | 408.23 µs | 15.05 µs |
| `CocoWrite.LossRevisionSinkAndHostileExtensionGuards` | 537.92 µs | 8.72 µs |
| `CocoWrite.PoseOrderSkeletonAndIndependentPolygonParts` | 577.88 µs | 65.81 µs |
| `CocoWrite.PanopticRequiresCompleteMaskEvidence` | 446.67 µs | 87.88 µs |
| `CocoWrite.AllResultDialectsUseExternalCatalog` | 428.31 µs | 57.20 µs |

</details>

### custom

[Benchmark](../../../modules/fmt/benches/custom.cpp) · [Correctness tests](../../../modules/fmt/tests/custom.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ReadExtendedCsv/4096` | CPU | 969.07 µs | 75.69 µs | 969.10 µs | 4,226,746 |
| `ReadExtendedCsv/65536` | CPU | 17.215 ms | 542.60 µs | 17.215 ms | 3,806,936 |

<details>
<summary>Debug scenarios (6)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `CustomCSV.QuotedHeadersAndDistinctPresence` | 330.33 µs | 12.91 µs |
| `CustomCSV.TabAndExplicitEscapeDialect` | 150.31 µs | 2.32 µs |
| `CustomCSV.WideExtensionsRetainOrderAndCannotShadowOutputNames` | 3.241 ms | 47.87 µs |
| `CustomJSON.NestedObjectsArraysAndExtensions` | 388.54 µs | 791.0 ns |
| `CustomJSON.LineBoundariesLimitsAndCancellation` | 13.540 ms | 48.75 µs |
| `CustomJSON.WriterConflictsAndApproval` | 337.62 µs | 22.40 µs |

</details>

### custom_rows

[Benchmark](../../../modules/fmt/benches/custom_rows.cpp) · [Correctness tests](../../../modules/fmt/tests/custom_rows.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `JoinSampleKeys/4096` | CPU | 1.691 ms | 116.47 µs | 1.691 ms | 2,422,457 |
| `JoinSampleKeys/65536` | CPU | 37.996 ms | 2.194 ms | 38.005 ms | 1,724,835 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `CustomRows.GroupAndJoinByTypedNamespace` | 129.13 µs | 11.39 µs |
| `CustomRows.DeclaredSpatialReference` | 84.11 µs | 1.99 µs |

</details>

### cvat

[Benchmark](../../../modules/fmt/benches/cvat.cpp) · [Correctness tests](../../../modules/fmt/tests/cvat.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ParseImageAnnotations/512` | CPU | 2.400 ms | 165.39 µs | 2.402 ms | 213,352 |
| `ParseImageAnnotations/8192` | CPU | 42.015 ms | 3.912 ms | 42.015 ms | 194,980 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `CvatImage.KnownGeometryAndOffsets` | 381.03 µs | 23.26 µs |
| `CvatImage.CheckedStreamingAndExtensions` | 967.89 µs | 45.26 µs |
| `CvatImage.LimitsAndInvalidXml` | 855.22 µs | 40.02 µs |
| `CvatImage.BoundedScanAndCancellation` | 6.434 ms | 161.86 µs |

</details>

### cvat_track

[Benchmark](../../../modules/fmt/benches/cvat_track.cpp) · [Correctness tests](../../../modules/fmt/tests/cvat_track.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `FindTrackObservations/4096` | CPU | 171.59 µs | 12.19 µs | 172.86 µs | 23,871,265 |
| `FindTrackObservations/32768` | CPU | 2.262 ms | 98.81 µs | 2.262 ms | 14,484,878 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `CvatTrack.TwoSensorsSameWireIdAndIndependentTime` | 259.76 µs | 4.52 µs |
| `CvatTrack.FixedAttributesOrderAndExport` | 768.42 µs | 7.59 µs |
| `CvatTrack.SkeletonElementVisibilityAndOrdering` | 231.51 µs | 18.13 µs |

</details>

### ids

[Benchmark](../../../modules/fmt/benches/ids.cpp) · [Correctness tests](../../../modules/fmt/tests/ids.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ResolveWireIds/64` | CPU | 1.32 µs | 117.0 ns | 1.32 µs | 48,488,794 |
| `ResolveWireIds/4096` | CPU | 87.63 µs | 4.24 µs | 87.62 µs | 46,739,829 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Ids.TypedKeysAndNamespaces` | 48.55 µs | 60.0 ns |
| `Ids.DuplicatesOverflowAndMismatchedEvidence` | 36.16 µs | 531.0 ns |
| `Ids.DenseOrderIsExplicitAndInvertible` | 15.09 µs | 61.0 ns |
| `Ids.MigrationRetainsAmbiguityAndMergeRisk` | 71.88 µs | 110.0 ns |

</details>

### kitti

[Benchmark](../../../modules/fmt/benches/kitti.cpp) · [Correctness tests](../../../modules/fmt/tests/kitti.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ReadKittiBoxes/4096` | CPU | 1.752 ms | 73.00 µs | 1.752 ms | 2,337,963 |
| `ReadKittiBoxes/65536` | CPU | 31.522 ms | 1.151 ms | 31.521 ms | 2,079,065 |

<details>
<summary>Debug scenarios (7)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `KittiObject.CameraAxesAndIndependentObservationAngle` | 75.22 µs | 1.99 µs |
| `KittiObject.SentinelsAndPartialEvidence` | 85.12 µs | 5.04 µs |
| `KittiObject.BoundsBatchesAndDelivery` | 8.707 ms | 95.53 µs |
| `KittiTracking.FrameAndTruncationAreProfileSpecific` | 173.46 µs | 14.18 µs |
| `KittiCalibration.ExactResourceMatrixAndDialect` | 227.53 µs | 3.15 µs |
| `KittiCalibration.TrackingKeysPreserveCameraSlotsAndTranslations` | 77.84 µs | 11.33 µs |
| `KittiCalibration.OptionalColonDoesNotCreateAnotherCamera` | 51.07 µs | 2.59 µs |

</details>

### labelme

[Benchmark](../../../modules/fmt/benches/labelme.cpp) · [Correctness tests](../../../modules/fmt/tests/labelme.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ParseLabelMeShapes/512` | CPU | 334.34 µs | 15.37 µs | 334.72 µs | 1,531,380 |
| `ParseLabelMeShapes/8192` | CPU | 5.614 ms | 244.39 µs | 5.614 ms | 1,459,231 |

<details>
<summary>Debug scenarios (7)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `LabelMe.KnownDocumentGroupsAndCircleEvidence` | 322.78 µs | 631.0 ns |
| `LabelMe.DefaultPolygonAndTypedGroupsShareOnePointBudget` | 188.57 µs | 171.0 ns |
| `LabelMe.AbsentNullAndConflictingImages` | 14.335 ms | 697.96 µs |
| `LabelMe.MaskEndpointsAreInclusiveAndImageBytesAreOpaque` | 184.48 µs | 2.53 µs |
| `LabelMe.NamedPointsLinesAndIndependentGroupKeys` | 223.05 µs | 3.70 µs |
| `LabelMe.InvalidInputsLimitsAndCancellation` | 1.102 ms | 42.98 µs |
| `LabelMe.LargeGroupBatchDoesNotMergeAnonymousShapes` | 51.012 ms | 105.81 µs |

</details>

### layout

[Benchmark](../../../modules/fmt/benches/layout.cpp) · [Correctness tests](../../../modules/fmt/tests/layout.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `PairSidecarFiles/4096` | CPU | 1.812 ms | 62.67 µs | 1.812 ms | 2,260,770 |
| `PairSidecarFiles/32768` | CPU | 17.811 ms | 952.84 µs | 17.811 ms | 1,839,770 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Layout.RelativeStemsAndPhysicalEvidence` | 30.56 µs | 701.0 ns |
| `Layout.AmbiguityAndDestinationConflicts` | 57.28 µs | 571.0 ns |
| `Layout.RejectEscapesAndBoundText` | 47.45 µs | 39.0 ns |
| `Layout.EmbeddedRangeIsRelativeAndPinned` | 7.67 µs | 10.0 ns |

</details>

### loss

[Benchmark](../../../modules/fmt/benches/loss.cpp) · [Correctness tests](../../../modules/fmt/tests/loss.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `AggregateFieldLoss/4096` | CPU | 840.71 µs | 40.55 µs | 840.76 µs | 4,872,052 |
| `AggregateFieldLoss/65536` | CPU | 20.577 ms | 221.18 µs | 20.577 ms | 3,184,916 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Loss.CountsAcrossChunksAreIndependentOfWitnessCap` | 20.55 µs | 50.0 ns |
| `Loss.DecisionsAreScopedToExactFactsAndPinnedVersions` | 85.16 µs | 601.0 ns |
| `Loss.MissingSidecarsAndBlockers` | 37.47 µs | 131.0 ns |
| `Loss.JoinByIdentityAndMeasureOnlyContinuousFields` | 56.35 µs | 300.0 ns |

</details>

### nus

[Benchmark](../../../modules/fmt/benches/nus.cpp) · [Correctness tests](../../../modules/fmt/tests/nus.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ReadNuScenesAttributes/4096` | CPU | 3.942 ms | 326.76 µs | 3.942 ms | 1,039,052 |
| `ReadNuScenesAttributes/32768` | CPU | 34.491 ms | 375.62 µs | 34.492 ms | 950,040 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `NuScenes.IndependentTicksAndTransformChain` | 395.21 µs | 80.0 ns |
| `NuScenes.PointOrderAndScopedExtensionTokens` | 753.78 µs | 120.0 ns |
| `NuScenes.SelectionRequiresExplicitClosure` | 582.14 µs | 1.60 µs |
| `NuScenes.ForeignKeysAndBrokenSweep` | 1.246 ms | 3.77 µs |

</details>

### nus_links

[Benchmark](../../../modules/fmt/benches/nus_links.cpp) · [Correctness tests](../../../modules/fmt/tests/nus_links.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ResolveAttributeTokens/4096` | CPU | 593.61 µs | 76.99 µs | 593.59 µs | 6,900,204 |
| `ResolveAttributeTokens/32768` | CPU | 7.491 ms | 67.61 µs | 7.491 ms | 4,374,598 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `NuScenesLinks.AnnotationCenterAxesAndOptionalVisibility` | 352.91 µs | 2.84 µs |
| `NuScenesLinks.LargeTableAndInvalidRecords` | 30.460 ms | 328.45 µs |

</details>

### oid

[Benchmark](../../../modules/fmt/benches/oid.cpp) · [Correctness tests](../../../modules/fmt/tests/oid.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ReadOpenImagesCsv/4096` | CPU | 925.34 µs | 11.20 µs | 925.34 µs | 4,426,462 |
| `ReadOpenImagesCsv/65536` | CPU | 17.340 ms | 573.55 µs | 17.421 ms | 3,779,474 |

<details>
<summary>Debug scenarios (7)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `OpenImages.QuotedRowsAcrossSingleByteChunks` | 182.26 µs | 12.25 µs |
| `OpenImages.VerificationIsScopedAndMachineScoresAreNotCoverage` | 64.36 µs | 181.0 ns |
| `OpenImages.AllFlagsAndPointVotes` | 159.21 µs | 501.0 ns |
| `OpenImages.ShuffledTablesAndMaskFiles` | 288.36 µs | 371.0 ns |
| `OpenImages.HierarchyPreservesRepeatedClassesAcrossBranches` | 61.27 µs | 390.0 ns |
| `OpenImages.BoundedScanAndWriterFailures` | 6.553 ms | 23.44 µs |
| `OpenImages.PointIdUsesCanonicalNameThenAliasInAnyColumn` | 71.18 µs | 2.50 µs |

</details>

### openlabel

[Benchmark](../../../modules/fmt/benches/openlabel.cpp) · [Correctness tests](../../../modules/fmt/tests/openlabel.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ReadOpenLabelObjects/512` | CPU | 3.283 ms | 146.41 µs | 3.288 ms | 155,952 |
| `ReadOpenLabelObjects/8192` | CPU | 49.092 ms | 1.934 ms | 49.091 ms | 166,872 |

<details>
<summary>Debug scenarios (5)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `OpenLabel.StaticElementsAndDirectedRelationCycle` | 6.662 ms | 524.33 µs |
| `OpenLabel.ClosedIntervalsAndFrameMembership` | 2.584 ms | 105.33 µs |
| `OpenLabel.SchemaAndResourceLimits` | 4.120 ms | 510.29 µs |
| `OpenLabel.ValidatedEditsAndCheckedChunks` | 12.446 ms | 482.98 µs |
| `OpenLabel.RepresentativeFrameBatch` | 16.610 ms | 63.10 µs |

</details>

### openlabel_pose

[Benchmark](../../../modules/fmt/benches/openlabel_pose.cpp) · [Correctness tests](../../../modules/fmt/tests/openlabel_pose.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ParseOpenLabelCuboids/512` | CPU | 31.845 ms | 1.498 ms | 31.846 ms | 16,078 |
| `ParseOpenLabelCuboids/8192` | CPU | 538.869 ms | 11.268 ms | 538.952 ms | 15,202 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `OpenLabelPose.TwoCuboidConventions` | 661.19 µs | 1.72 µs |
| `OpenLabelPose.ParentCyclesAndMissingTransforms` | 614.85 µs | 5.12 µs |

</details>

### profile

[Benchmark](../../../modules/fmt/benches/profile.cpp) · [Correctness tests](../../../modules/fmt/tests/profile.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `FindFormatProfiles/512` | CPU | 140.69 µs | 791.4 ns | 140.68 µs | 3,639,128 |
| `FindFormatProfiles/8192` | CPU | 5.643 ms | 296.16 µs | 5.644 ms | 1,451,645 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Profile.IndependentDirectionsAndUnavailableCodec` | 27.47 µs | 1.68 µs |
| `Profile.AmbiguousQuadNeedsContext` | 54.13 µs | 140.0 ns |
| `Profile.WeakMissingAndConflictingVersions` | 35.08 µs | 10.0 ns |
| `Profile.InvalidDescriptorsAndProbeLimits` | 4.961 ms | 130.13 µs |

</details>

### record

[Benchmark](../../../modules/fmt/benches/record.cpp) · [Correctness tests](../../../modules/fmt/tests/record.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ScanTfRecords/4096` | CPU | 352.34 µs | 22.63 µs | 352.31 µs | 11,625,264 |
| `ScanTfRecords/65536` | CPU | 5.647 ms | 30.25 µs | 5.647 ms | 11,605,832 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Record.ReferenceShardsAndNonzeroOrigin` | 73.88 µs | 9.16 µs |
| `Record.ChecksumsAndTruncationBeforeDelivery` | 276.42 µs | 27.03 µs |
| `Record.ChunkedWritingAndConcatenatedGzip` | 7.898 ms | 142.83 µs |
| `Record.CancelledAndFailedSinksDoNotResume` | 54.00 µs | 5.99 µs |

</details>

### rle

[Benchmark](../../../modules/fmt/benches/rle.cpp) · [Correctness tests](../../../modules/fmt/tests/rle.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `DecodeAlternatingRuns/4096` | CPU | 674.15 µs | 13.67 µs | 674.12 µs | 6,075,774 |
| `DecodeAlternatingRuns/65536` | CPU | 18.012 ms | 852.39 µs | 18.012 ms | 3,638,493 |

<details>
<summary>Debug scenarios (5)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Rle.ColumnMajorAndOffsetRowMajorDiffer` | 42.53 µs | 400.0 ns |
| `Rle.ReferenceVectorsAndSparseHoles` | 240.21 µs | 47.55 µs |
| `Rle.ExhaustiveSmallPlanesAgainstIndependentPixelScan` | 103.086 ms | 1.856 ms |
| `Rle.UniformSpansDoNotNeedDenseWorkspace` | 66.58 µs | 1.34 µs |
| `Rle.MalformedLengthsAndCancellation` | 53.39 µs | 70.0 ns |

</details>

### tf

[Benchmark](../../../modules/fmt/benches/tf.cpp) · [Correctness tests](../../../modules/fmt/tests/tf.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ParseTensorFlowExample/4096` | CPU | 965.17 µs | 63.97 µs | 965.07 µs | 4,243,833 |
| `ParseTensorFlowExample/65536` | CPU | 15.861 ms | 1.416 ms | 15.861 ms | 4,132,024 |

<details>
<summary>Debug scenarios (8)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `TensorFlowWire.IndependentExampleAndSequence` | 78.18 µs | 2.83 µs |
| `TensorFlowWire.DuplicateKeysLengthsAndOneof` | 223.60 µs | 4.59 µs |
| `TensorFlowWire.EmptyAbsentUnknownAndSignedValues` | 94.75 µs | 300.0 ns |
| `TensorFlowSchema.NormalizedBoxesAndOptionalDimensions` | 143.82 µs | 9.55 µs |
| `TensorFlowSchema.MaskAndKeypointCardinality` | 220.81 µs | 20.18 µs |
| `TensorFlowSchema.ExplicitDefaultsOnlyWhenAbsent` | 71.37 µs | 6.48 µs |
| `TensorFlowSchema.TemporalFeaturesRespectTicksAndAlignment` | 129.09 µs | 5.96 µs |
| `TensorFlowShard.CheckedCompressionAndPartialDelivery` | 36.629 ms | 304.67 µs |

</details>

### voc

[Benchmark](../../../modules/fmt/benches/voc.cpp) · [Correctness tests](../../../modules/fmt/tests/voc.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ConvertInclusivePixels/4096` | CPU | 85.78 µs | 9.56 µs | 85.78 µs | 47,749,760 |
| `ConvertInclusivePixels/65536` | CPU | 1.304 ms | 102.72 µs | 1.304 ms | 50,247,848 |

<details>
<summary>Debug scenarios (5)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Voc.PixelConventionsAndPrecision` | 24.41 µs | 1.83 µs |
| `Voc.XmlFlagsExtensionsAndEscaping` | 468.97 µs | 58.20 µs |
| `Voc.RejectDtdDuplicatesAndUnsafeElements` | 713.78 µs | 16.83 µs |
| `Voc.ExplicitRoundingBeforeWritesAndStalePlans` | 440.77 µs | 9.32 µs |
| `Voc.ScopedClassAndAttachmentBindings` | 149.70 µs | 1.95 µs |

</details>

### voc_lists

[Benchmark](../../../modules/fmt/benches/voc_lists.cpp) · [Correctness tests](../../../modules/fmt/tests/voc_lists.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ParseSplitLabels/4096` | CPU | 258.75 µs | 13.10 µs | 258.72 µs | 15,829,880 |
| `ParseSplitLabels/65536` | CPU | 5.245 ms | 289.33 µs | 5.245 ms | 12,495,692 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `VocLists.ClassificationAndSplitEvidence` | 17.009 ms | 265.81 µs |
| `VocLists.ResolveSidecarRootsAndAmbiguities` | 144.44 µs | 4.39 µs |

</details>

### voc_mask

[Benchmark](../../../modules/fmt/benches/voc_mask.cpp) · [Correctness tests](../../../modules/fmt/tests/voc_mask.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `DecodePaletteIds/65536` | CPU | 566.18 µs | 44.78 µs | 566.17 µs | 115,750,336 |
| `DecodePaletteIds/1048576` | CPU | 8.689 ms | 832.98 µs | 8.689 ms | 120,682,517 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `VocMask.KnownPaletteAndNoninvertibleRendering` | 231.53 µs | 37.04 µs |
| `VocMask.IndependentInstanceIndicesAndIgnoreRegions` | 97.45 µs | 12.94 µs |
| `VocMask.EmptyAndVoidOnlyInstances` | 39.45 µs | 3.08 µs |

</details>

### yolo

[Benchmark](../../../modules/fmt/benches/yolo.cpp) · [Correctness tests](../../../modules/fmt/tests/yolo.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ReadYoloVocabulary/512` | CPU | 418.93 µs | 28.03 µs | 418.97 µs | 1,222,162 |
| `ReadYoloVocabulary/8192` | CPU | 7.749 ms | 581.56 µs | 7.749 ms | 1,057,111 |

<details>
<summary>Debug scenarios (11)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Yolo.ManifestAndOrderedVocabulary` | 139.64 µs | 1.55 µs |
| `Yolo.ManifestRejectionsAndBounds` | 224.69 µs | 251.0 ns |
| `Yolo.LayoutListsAndDirectories` | 110.77 µs | 1.74 µs |
| `Yolo.ExplicitTaskAndExactCorners` | 205.48 µs | 2.23 µs |
| `Yolo.StableCorrespondenceAndSparseClassRoundTrip` | 122.03 µs | 821.0 ns |
| `Yolo.NormalizedEdgesStayInsideWithoutClippingInvalidSources` | 103.31 µs | 251.0 ns |
| `Yolo.NoImplicitBoundsOrCrowdLoss` | 303.51 µs | 1.01 µs |
| `Yolo.PosePolygonAndOrientedOutputs` | 218.36 µs | 7.27 µs |
| `Yolo.BatchProjectionRetainsOutliersAndInvalidTopology` | 3.791 ms | 38.00 µs |
| `Yolo.ExplicitSpatialLossesAndUnresolvedClasses` | 123.34 µs | 14.35 µs |
| `Yolo.ImportedPoseDistinguishesOriginFromMissingAndRetainsIdentity` | 72.90 µs | 740.0 ns |

</details>

### yolo_txt

[Benchmark](../../../modules/fmt/benches/yolo_txt.cpp) · [Correctness tests](../../../modules/fmt/tests/yolo_txt.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `MapYoloBoxes/4096` | CPU | 81.20 µs | 2.33 µs | 81.19 µs | 50,445,478 |
| `MapYoloBoxes/65536` | CPU | 1.743 ms | 113.95 µs | 1.743 ms | 37,604,820 |

<details>
<summary>Debug scenarios (5)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `YoloText.NonSquarePixelsAndIndependentBounds` | 20.81 µs | 490.0 ns |
| `YoloText.DiagnosticRecoveryAndBytePositions` | 26.14 µs | 60.0 ns |
| `YoloText.ExplicitQuadAndPoseGrammars` | 45.47 µs | 291.0 ns |
| `YoloText.ChunkBoundariesShortestDecimalsAndLimits` | 354.15 µs | 812.0 ns |
| `YoloText.FirstIssueIsIndependentOfBatchSizeAndStopIsObserved` | 34.11 µs | 10.0 ns |

</details>

[All reports](../README.md) · [Reproduce locally](../../../benches/README.md)

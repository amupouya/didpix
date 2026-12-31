# fmt · modules

<!-- current:start -->
[Current suite](../README.md#current-suite) · [Measurement method](../README.md#current-method)

## Current run

**25 file pairs · 50 kernel cases · 125 scenarios**. Open a file to see its results. CUDA marks cases taken from the GPU-enabled build.

<details>
<summary>coco.cpp · 2 kernels · 12 scenarios</summary>

[Benchmark](../../../modules/fmt/benches/coco.cpp) · [Tests](../../../modules/fmt/tests/coco.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `DecodePanopticRgb/512` | cpu | 324.037 µs | 33.016 µs | 327.107 µs | 808,995,255.2 |
| `DecodePanopticRgb/2048` | cpu | 4.615 ms | 172.548 µs | 4.615 ms | 908,820,007.1 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `CocoRgb.KnownRgbIdsAndShuffledDescriptors` | 61.256 µs | 6.442 µs |
| `CocoRgb.RejectInvalidDescriptionsBeforeEmission` | 81.263 µs | 3.516 µs |
| `CocoProfile.WireNamesAndExternalInputs` | 95.270 µs | 401.000 ns |
| `CocoProbe.OnlyDirectFieldsCanConfirmATask` | 244.732 µs | 29.195 µs |
| `CocoDocument.BoundedFileAndMemorySelectionsUseTheSamePhysicalRows` | 2.095 ms | 88.346 µs |
| `CocoIndex.ShuffledTablesExactIdsAndSingleByteChunks` | 225.195 µs | 140.000 ns |
| `CocoIndex.LimitsDuplicateFieldsReferencesAndMalformedDocuments` | 687.007 µs | 9.969 µs |
| `CocoIndex.LargeSelectionKeepsOriginalOrderAndRejectsLateFailures` | 108.856 ms | 1.823 ms |
| `CocoIndex.MalformedIdentifiersAndInvalidUtf8` | 325.915 µs | 7.485 µs |
| `CocoRead.IndependentBoxesMasksExtensionsAndSelection` | 864.552 µs | 59.031 µs |
| `CocoRead.KeypointsAndPanopticLinks` | 416.356 µs | 9.137 µs |
| `CocoRead.ResultFamiliesAndBadLengths` | 447.013 µs | 16.711 µs |

</details>

<details>
<summary>coco_write.cpp · 2 kernels · 5 scenarios</summary>

[Benchmark](../../../modules/fmt/benches/coco_write.cpp) · [Tests](../../../modules/fmt/tests/coco_write.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `WriteCocoInstances/4096` | cpu | 2.564 ms | 459.011 µs | 2.565 ms | 1,597,194.3 |
| `WriteCocoInstances/32768` | cpu | 19.120 ms | 2.061 ms | 19.120 ms | 1,713,777.3 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `CocoWrite.AuthoredAreaRleAndIndependentShapeBindings` | 513.339 µs | 23.675 µs |
| `CocoWrite.LossRevisionSinkAndHostileExtensionGuards` | 629.669 µs | 1.814 µs |
| `CocoWrite.PoseOrderSkeletonAndIndependentPolygonParts` | 677.388 µs | 25.168 µs |
| `CocoWrite.PanopticRequiresCompleteMaskEvidence` | 475.648 µs | 7.444 µs |
| `CocoWrite.AllResultDialectsUseExternalCatalog` | 490.596 µs | 10.210 µs |

</details>

<details>
<summary>custom.cpp · 2 kernels · 6 scenarios</summary>

[Benchmark](../../../modules/fmt/benches/custom.cpp) · [Tests](../../../modules/fmt/tests/custom.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ReadExtendedCsv/4096` | cpu | 1.168 ms | 100.263 µs | 1.168 ms | 3,506,165.4 |
| `ReadExtendedCsv/65536` | cpu | 21.996 ms | 1.740 ms | 22.008 ms | 2,979,493.9 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `CustomCSV.QuotedHeadersAndDistinctPresence` | 338.629 µs | 14.897 µs |
| `CustomCSV.TabAndExplicitEscapeDialect` | 172.325 µs | 4.057 µs |
| `CustomCSV.WideExtensionsRetainOrderAndCannotShadowOutputNames` | 3.997 ms | 361.402 µs |
| `CustomJSON.NestedObjectsArraysAndExtensions` | 578.151 µs | 123.713 µs |
| `CustomJSON.LineBoundariesLimitsAndCancellation` | 16.544 ms | 758.220 µs |
| `CustomJSON.WriterConflictsAndApproval` | 415.134 µs | 24.546 µs |

</details>

<details>
<summary>custom_rows.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../modules/fmt/benches/custom_rows.cpp) · [Tests](../../../modules/fmt/tests/custom_rows.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `JoinSampleKeys/4096` | cpu | 1.707 ms | 87.894 µs | 1.707 ms | 2,399,340.0 |
| `JoinSampleKeys/65536` | cpu | 38.727 ms | 2.439 ms | 38.729 ms | 1,692,243.5 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `CustomRows.GroupAndJoinByTypedNamespace` | 149.291 µs | 17.662 µs |
| `CustomRows.DeclaredSpatialReference` | 120.116 µs | 5.291 µs |

</details>

<details>
<summary>cvat.cpp · 2 kernels · 4 scenarios</summary>

[Benchmark](../../../modules/fmt/benches/cvat.cpp) · [Tests](../../../modules/fmt/tests/cvat.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ParseImageAnnotations/512` | cpu | 2.521 ms | 157.644 µs | 2.521 ms | 203,128.8 |
| `ParseImageAnnotations/8192` | cpu | 38.735 ms | 970.133 µs | 38.757 ms | 211,488.4 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `CvatImage.KnownGeometryAndOffsets` | 416.977 µs | 10.079 µs |
| `CvatImage.CheckedStreamingAndExtensions` | 1.187 ms | 215.406 µs |
| `CvatImage.LimitsAndInvalidXml` | 1.093 ms | 80.012 µs |
| `CvatImage.BoundedScanAndCancellation` | 7.240 ms | 265.051 µs |

</details>

<details>
<summary>cvat_track.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../modules/fmt/benches/cvat_track.cpp) · [Tests](../../../modules/fmt/tests/cvat_track.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `FindTrackObservations/4096` | cpu | 169.149 µs | 6.009 µs | 169.147 µs | 24,215,308.1 |
| `FindTrackObservations/32768` | cpu | 2.524 ms | 118.386 µs | 2.524 ms | 12,982,114.0 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `CvatTrack.TwoSensorsSameWireIdAndIndependentTime` | 318.451 µs | 50.415 µs |
| `CvatTrack.FixedAttributesOrderAndExport` | 847.300 µs | 9.328 µs |
| `CvatTrack.SkeletonElementVisibilityAndOrdering` | 256.023 µs | 13.085 µs |

</details>

<details>
<summary>ids.cpp · 2 kernels · 4 scenarios</summary>

[Benchmark](../../../modules/fmt/benches/ids.cpp) · [Tests](../../../modules/fmt/tests/ids.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ResolveWireIds/64` | cpu | 1.465 µs | 138.935 ns | 1.465 µs | 43,693,474.7 |
| `ResolveWireIds/4096` | cpu | 101.088 µs | 9.765 µs | 101.076 µs | 40,519,317.2 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Ids.TypedKeysAndNamespaces` | 64.552 µs | 7.834 µs |
| `Ids.DuplicatesOverflowAndMismatchedEvidence` | 42.500 µs | 1.442 µs |
| `Ids.DenseOrderIsExplicitAndInvertible` | 18.655 µs | 541.000 ns |
| `Ids.MigrationRetainsAmbiguityAndMergeRisk` | 88.197 µs | 3.136 µs |

</details>

<details>
<summary>kitti.cpp · 2 kernels · 7 scenarios</summary>

[Benchmark](../../../modules/fmt/benches/kitti.cpp) · [Tests](../../../modules/fmt/tests/kitti.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ReadKittiBoxes/4096` | cpu | 2.237 ms | 286.560 µs | 2.237 ms | 1,830,846.9 |
| `ReadKittiBoxes/65536` | cpu | 37.982 ms | 793.832 µs | 37.981 ms | 1,725,433.1 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `KittiObject.CameraAxesAndIndependentObservationAngle` | 79.760 µs | 12.743 µs |
| `KittiObject.SentinelsAndPartialEvidence` | 104.828 µs | 13.957 µs |
| `KittiObject.BoundsBatchesAndDelivery` | 10.144 ms | 187.404 µs |
| `KittiTracking.FrameAndTruncationAreProfileSpecific` | 202.362 µs | 19.937 µs |
| `KittiCalibration.ExactResourceMatrixAndDialect` | 289.006 µs | 50.837 µs |
| `KittiCalibration.TrackingKeysPreserveCameraSlotsAndTranslations` | 87.505 µs | 16.601 µs |
| `KittiCalibration.OptionalColonDoesNotCreateAnotherCamera` | 63.520 µs | 12.714 µs |

</details>

<details>
<summary>labelme.cpp · 2 kernels · 7 scenarios</summary>

[Benchmark](../../../modules/fmt/benches/labelme.cpp) · [Tests](../../../modules/fmt/tests/labelme.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ParseLabelMeShapes/512` | cpu | 376.353 µs | 4.311 µs | 376.320 µs | 1,360,423.3 |
| `ParseLabelMeShapes/8192` | cpu | 6.014 ms | 300.906 µs | 6.015 ms | 1,362,046.9 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `LabelMe.KnownDocumentGroupsAndCircleEvidence` | 386.359 µs | 55.715 µs |
| `LabelMe.DefaultPolygonAndTypedGroupsShareOnePointBudget` | 228.150 µs | 15.940 µs |
| `LabelMe.AbsentNullAndConflictingImages` | 16.126 ms | 143.251 µs |
| `LabelMe.MaskEndpointsAreInclusiveAndImageBytesAreOpaque` | 174.419 µs | 5.090 µs |
| `LabelMe.NamedPointsLinesAndIndependentGroupKeys` | 250.923 µs | 5.249 µs |
| `LabelMe.InvalidInputsLimitsAndCancellation` | 1.172 ms | 150.716 µs |
| `LabelMe.LargeGroupBatchDoesNotMergeAnonymousShapes` | 59.426 ms | 1.306 ms |

</details>

<details>
<summary>layout.cpp · 2 kernels · 4 scenarios</summary>

[Benchmark](../../../modules/fmt/benches/layout.cpp) · [Tests](../../../modules/fmt/tests/layout.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `PairSidecarFiles/4096` | cpu | 2.026 ms | 148.554 µs | 2.026 ms | 2,022,086.6 |
| `PairSidecarFiles/32768` | cpu | 18.708 ms | 526.700 µs | 18.706 ms | 1,751,591.3 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Layout.RelativeStemsAndPhysicalEvidence` | 35.336 µs | 522.000 ns |
| `Layout.AmbiguityAndDestinationConflicts` | 65.153 µs | 661.000 ns |
| `Layout.RejectEscapesAndBoundText` | 58.290 µs | 160.000 ns |
| `Layout.EmbeddedRangeIsRelativeAndPinned` | 9.037 µs | 150.000 ns |

</details>

<details>
<summary>loss.cpp · 2 kernels · 4 scenarios</summary>

[Benchmark](../../../modules/fmt/benches/loss.cpp) · [Tests](../../../modules/fmt/tests/loss.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `AggregateFieldLoss/4096` | cpu | 925.274 µs | 69.241 µs | 925.324 µs | 4,426,798.5 |
| `AggregateFieldLoss/65536` | cpu | 23.809 ms | 528.163 µs | 23.810 ms | 2,752,582.8 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Loss.CountsAcrossChunksAreIndependentOfWitnessCap` | 27.902 µs | 670.000 ns |
| `Loss.DecisionsAreScopedToExactFactsAndPinnedVersions` | 116.941 µs | 3.267 µs |
| `Loss.MissingSidecarsAndBlockers` | 50.756 µs | 582.000 ns |
| `Loss.JoinByIdentityAndMeasureOnlyContinuousFields` | 76.064 µs | 962.000 ns |

</details>

<details>
<summary>nus.cpp · 2 kernels · 4 scenarios</summary>

[Benchmark](../../../modules/fmt/benches/nus.cpp) · [Tests](../../../modules/fmt/tests/nus.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ReadNuScenesAttributes/4096` | cpu | 4.343 ms | 241.945 µs | 4.343 ms | 943,122.6 |
| `ReadNuScenesAttributes/32768` | cpu | 38.036 ms | 2.001 ms | 38.049 ms | 861,494.0 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `NuScenes.IndependentTicksAndTransformChain` | 543.295 µs | 64.953 µs |
| `NuScenes.PointOrderAndScopedExtensionTokens` | 942.049 µs | 69.099 µs |
| `NuScenes.SelectionRequiresExplicitClosure` | 678.851 µs | 54.593 µs |
| `NuScenes.ForeignKeysAndBrokenSweep` | 1.404 ms | 91.804 µs |

</details>

<details>
<summary>nus_links.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../modules/fmt/benches/nus_links.cpp) · [Tests](../../../modules/fmt/tests/nus_links.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ResolveAttributeTokens/4096` | cpu | 708.453 µs | 62.288 µs | 708.439 µs | 5,781,611.2 |
| `ResolveAttributeTokens/32768` | cpu | 7.838 ms | 418.342 µs | 7.838 ms | 4,180,914.6 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `NuScenesLinks.AnnotationCenterAxesAndOptionalVisibility` | 431.795 µs | 34.355 µs |
| `NuScenesLinks.LargeTableAndInvalidRecords` | 35.011 ms | 569.344 µs |

</details>

<details>
<summary>oid.cpp · 2 kernels · 7 scenarios</summary>

[Benchmark](../../../modules/fmt/benches/oid.cpp) · [Tests](../../../modules/fmt/tests/oid.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ReadOpenImagesCsv/4096` | cpu | 1.133 ms | 50.860 µs | 1.135 ms | 3,614,959.2 |
| `ReadOpenImagesCsv/65536` | cpu | 19.672 ms | 262.553 µs | 19.671 ms | 3,331,419.8 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `OpenImages.QuotedRowsAcrossSingleByteChunks` | 263.618 µs | 12.193 µs |
| `OpenImages.VerificationIsScopedAndMachineScoresAreNotCoverage` | 97.314 µs | 13.926 µs |
| `OpenImages.AllFlagsAndPointVotes` | 249.901 µs | 37.299 µs |
| `OpenImages.ShuffledTablesAndMaskFiles` | 476.860 µs | 28.675 µs |
| `OpenImages.HierarchyPreservesRepeatedClassesAcrossBranches` | 93.456 µs | 12.744 µs |
| `OpenImages.BoundedScanAndWriterFailures` | 9.932 ms | 277.915 µs |
| `OpenImages.PointIdUsesCanonicalNameThenAliasInAnyColumn` | 108.204 µs | 7.624 µs |

</details>

<details>
<summary>openlabel.cpp · 2 kernels · 5 scenarios</summary>

[Benchmark](../../../modules/fmt/benches/openlabel.cpp) · [Tests](../../../modules/fmt/tests/openlabel.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ReadOpenLabelObjects/512` | cpu | 3.586 ms | 288.667 µs | 3.586 ms | 142,762.2 |
| `ReadOpenLabelObjects/8192` | cpu | 58.745 ms | 715.376 µs | 58.745 ms | 139,449.4 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `OpenLabel.StaticElementsAndDirectedRelationCycle` | 6.899 ms | 432.467 µs |
| `OpenLabel.ClosedIntervalsAndFrameMembership` | 2.756 ms | 30.137 µs |
| `OpenLabel.SchemaAndResourceLimits` | 3.615 ms | 160.000 ns |
| `OpenLabel.ValidatedEditsAndCheckedChunks` | 11.640 ms | 267.916 µs |
| `OpenLabel.RepresentativeFrameBatch` | 17.571 ms | 463.696 µs |

</details>

<details>
<summary>openlabel_pose.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../modules/fmt/benches/openlabel_pose.cpp) · [Tests](../../../modules/fmt/tests/openlabel_pose.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ParseOpenLabelCuboids/512` | cpu | 36.406 ms | 521.902 µs | 36.408 ms | 14,063.4 |
| `ParseOpenLabelCuboids/8192` | cpu | 599.048 ms | 22.683 ms | 599.107 ms | 13,675.0 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `OpenLabelPose.TwoCuboidConventions` | 914.166 µs | 71.856 µs |
| `OpenLabelPose.ParentCyclesAndMissingTransforms` | 826.710 µs | 70.142 µs |

</details>

<details>
<summary>profile.cpp · 2 kernels · 4 scenarios</summary>

[Benchmark](../../../modules/fmt/benches/profile.cpp) · [Tests](../../../modules/fmt/tests/profile.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `FindFormatProfiles/512` | cpu | 162.584 µs | 5.426 µs | 162.574 µs | 3,149,137.5 |
| `FindFormatProfiles/8192` | cpu | 5.161 ms | 142.875 µs | 5.165 ms | 1,587,257.8 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Profile.IndependentDirectionsAndUnavailableCodec` | 31.559 µs | 2.544 µs |
| `Profile.AmbiguousQuadNeedsContext` | 60.734 µs | 791.000 ns |
| `Profile.WeakMissingAndConflictingVersions` | 38.813 µs | 271.000 ns |
| `Profile.InvalidDescriptorsAndProbeLimits` | 6.498 ms | 157.388 µs |

</details>

<details>
<summary>record.cpp · 2 kernels · 4 scenarios</summary>

[Benchmark](../../../modules/fmt/benches/record.cpp) · [Tests](../../../modules/fmt/tests/record.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ScanTfRecords/4096` | cpu | 381.291 µs | 12.642 µs | 381.286 µs | 10,742,458.7 |
| `ScanTfRecords/65536` | cpu | 5.968 ms | 113.914 µs | 5.968 ms | 10,982,149.6 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Record.ReferenceShardsAndNonzeroOrigin` | 69.812 µs | 1.764 µs |
| `Record.ChecksumsAndTruncationBeforeDelivery` | 318.721 µs | 11.001 µs |
| `Record.ChunkedWritingAndConcatenatedGzip` | 9.278 ms | 466.741 µs |
| `Record.CancelledAndFailedSinksDoNotResume` | 57.228 µs | 4.789 µs |

</details>

<details>
<summary>rle.cpp · 2 kernels · 5 scenarios</summary>

[Benchmark](../../../modules/fmt/benches/rle.cpp) · [Tests](../../../modules/fmt/tests/rle.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `DecodeAlternatingRuns/4096` | cpu | 738.131 µs | 41.211 µs | 738.082 µs | 5,549,148.1 |
| `DecodeAlternatingRuns/65536` | cpu | 18.569 ms | 1.875 ms | 18.567 ms | 3,529,347.8 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Rle.ColumnMajorAndOffsetRowMajorDiffer` | 48.381 µs | 762.000 ns |
| `Rle.ReferenceVectorsAndSparseHoles` | 264.279 µs | 3.466 µs |
| `Rle.ExhaustiveSmallPlanesAgainstIndependentPixelScan` | 116.472 ms | 2.217 ms |
| `Rle.UniformSpansDoNotNeedDenseWorkspace` | 74.511 µs | 10.510 µs |
| `Rle.MalformedLengthsAndCancellation` | 63.400 µs | 8.717 µs |

</details>

<details>
<summary>tf.cpp · 2 kernels · 8 scenarios</summary>

[Benchmark](../../../modules/fmt/benches/tf.cpp) · [Tests](../../../modules/fmt/tests/tf.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ParseTensorFlowExample/4096` | cpu | 1.014 ms | 4.268 µs | 1.015 ms | 4,038,741.5 |
| `ParseTensorFlowExample/65536` | cpu | 16.698 ms | 798.402 µs | 16.698 ms | 3,924,719.6 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `TensorFlowWire.IndependentExampleAndSequence` | 122.601 µs | 4.938 µs |
| `TensorFlowWire.DuplicateKeysLengthsAndOneof` | 400.416 µs | 17.954 µs |
| `TensorFlowWire.EmptyAbsentUnknownAndSignedValues` | 163.368 µs | 5.460 µs |
| `TensorFlowSchema.NormalizedBoxesAndOptionalDimensions` | 233.020 µs | 5.661 µs |
| `TensorFlowSchema.MaskAndKeypointCardinality` | 363.756 µs | 12.524 µs |
| `TensorFlowSchema.ExplicitDefaultsOnlyWhenAbsent` | 124.155 µs | 4.929 µs |
| `TensorFlowSchema.TemporalFeaturesRespectTicksAndAlignment` | 239.973 µs | 5.060 µs |
| `TensorFlowShard.CheckedCompressionAndPartialDelivery` | 64.350 ms | 1.542 ms |

</details>

<details>
<summary>voc.cpp · 2 kernels · 5 scenarios</summary>

[Benchmark](../../../modules/fmt/benches/voc.cpp) · [Tests](../../../modules/fmt/tests/voc.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ConvertInclusivePixels/4096` | cpu | 95.979 µs | 12.141 µs | 95.968 µs | 42,676,042.1 |
| `ConvertInclusivePixels/65536` | cpu | 1.504 ms | 206.521 µs | 1.505 ms | 43,572,509.6 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Voc.PixelConventionsAndPrecision` | 31.900 µs | 6.162 µs |
| `Voc.XmlFlagsExtensionsAndEscaping` | 589.894 µs | 120.027 µs |
| `Voc.RejectDtdDuplicatesAndUnsafeElements` | 918.093 µs | 46.367 µs |
| `Voc.ExplicitRoundingBeforeWritesAndStalePlans` | 599.351 µs | 50.174 µs |
| `Voc.ScopedClassAndAttachmentBindings` | 190.239 µs | 11.422 µs |

</details>

<details>
<summary>voc_lists.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../modules/fmt/benches/voc_lists.cpp) · [Tests](../../../modules/fmt/tests/voc_lists.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ParseSplitLabels/4096` | cpu | 284.573 µs | 36.012 µs | 284.569 µs | 14,393,501.4 |
| `ParseSplitLabels/65536` | cpu | 5.522 ms | 174.702 µs | 5.525 ms | 11,868,612.9 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `VocLists.ClassificationAndSplitEvidence` | 21.475 ms | 735.929 µs |
| `VocLists.ResolveSidecarRootsAndAmbiguities` | 207.862 µs | 63.720 µs |

</details>

<details>
<summary>voc_mask.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../modules/fmt/benches/voc_mask.cpp) · [Tests](../../../modules/fmt/tests/voc_mask.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `DecodePaletteIds/65536` | cpu | 618.210 µs | 20.855 µs | 618.159 µs | 106,009,232.1 |
| `DecodePaletteIds/1048576` | cpu | 9.365 ms | 483.138 µs | 9.365 ms | 111,969,858.2 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `VocMask.KnownPaletteAndNoninvertibleRendering` | 279.918 µs | 10.830 µs |
| `VocMask.IndependentInstanceIndicesAndIgnoreRegions` | 139.563 µs | 11.090 µs |
| `VocMask.EmptyAndVoidOnlyInstances` | 60.023 µs | 6.462 µs |

</details>

<details>
<summary>yolo.cpp · 2 kernels · 11 scenarios</summary>

[Benchmark](../../../modules/fmt/benches/yolo.cpp) · [Tests](../../../modules/fmt/tests/yolo.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ReadYoloVocabulary/512` | cpu | 447.878 µs | 37.272 µs | 447.839 µs | 1,143,168.8 |
| `ReadYoloVocabulary/8192` | cpu | 8.299 ms | 1.015 ms | 8.299 ms | 987,066.7 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Yolo.ManifestAndOrderedVocabulary` | 182.554 µs | 391.000 ns |
| `Yolo.ManifestRejectionsAndBounds` | 301.449 µs | 8.166 µs |
| `Yolo.LayoutListsAndDirectories` | 148.019 µs | 6.092 µs |
| `Yolo.ExplicitTaskAndExactCorners` | 266.603 µs | 6.603 µs |
| `Yolo.StableCorrespondenceAndSparseClassRoundTrip` | 182.745 µs | 8.235 µs |
| `Yolo.NormalizedEdgesStayInsideWithoutClippingInvalidSources` | 120.838 µs | 2.164 µs |
| `Yolo.NoImplicitBoundsOrCrowdLoss` | 338.850 µs | 17.733 µs |
| `Yolo.PosePolygonAndOrientedOutputs` | 277.423 µs | 18.336 µs |
| `Yolo.BatchProjectionRetainsOutliersAndInvalidTopology` | 4.755 ms | 189.828 µs |
| `Yolo.ExplicitSpatialLossesAndUnresolvedClasses` | 130.877 µs | 15.890 µs |
| `Yolo.ImportedPoseDistinguishesOriginFromMissingAndRetainsIdentity` | 79.110 µs | 10.741 µs |

</details>

<details>
<summary>yolo_txt.cpp · 2 kernels · 5 scenarios</summary>

[Benchmark](../../../modules/fmt/benches/yolo_txt.cpp) · [Tests](../../../modules/fmt/tests/yolo_txt.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `MapYoloBoxes/4096` | cpu | 89.080 µs | 3.666 µs | 89.078 µs | 45,981,164.6 |
| `MapYoloBoxes/65536` | cpu | 1.772 ms | 14.479 µs | 1.772 ms | 36,989,607.2 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `YoloText.NonSquarePixelsAndIndependentBounds` | 26.761 µs | 3.386 µs |
| `YoloText.DiagnosticRecoveryAndBytePositions` | 26.771 µs | 882.000 ns |
| `YoloText.ExplicitQuadAndPoseGrammars` | 43.863 µs | 71.000 ns |
| `YoloText.ChunkBoundariesShortestDecimalsAndLimits` | 328.760 µs | 42.790 µs |
| `YoloText.FirstIssueIsIndependentOfBatchSizeAndStopIsObserved` | 39.725 µs | 320.000 ns |

</details>

## Earlier measurements
<!-- current:end -->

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

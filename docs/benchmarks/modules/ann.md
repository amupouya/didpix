# ann · modules

<!-- current:start -->
[Current suite](../README.md#current-suite) · [Measurement method](../README.md#current-method)

## Current run

**13 file pairs · 29 kernel cases · 56 scenarios**. Open a file to see its results. CUDA marks cases taken from the GPU-enabled build.

<details>
<summary>attr.cpp · 2 kernels · 9 scenarios</summary>

[Benchmark](../../../modules/ann/benches/attr.cpp) · [Tests](../../../modules/ann/tests/attr.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `FindAttributeFields/4096` | cpu | 181.779 µs | 9.838 µs | 183.303 µs | 22,532,901.1 |
| `FindAttributeFields/65536` | cpu | 4.522 ms | 273.179 µs | 4.568 ms | 14,494,086.2 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Attributes.OwnsDefinitionsAndSortsExactKeys` | 39.364 µs | 2.755 µs |
| `Attributes.RejectsInvalidDefinitionsBeforeUse` | 196.100 µs | 37.621 µs |
| `Attributes.PreservesExactValuesAndReportsOnlyInvalidMiddleRow` | 52.129 µs | 7.143 µs |
| `Attributes.PresenceIsIndependentOfLengthAndValue` | 11.642 µs | 1.032 µs |
| `Attributes.OrderedRowsAcceptBoundariesWithoutNumericCoercion` | 45.626 µs | 8.507 µs |
| `Attributes.ChoicesAndNumericAllowedSets` | 50.615 µs | 1.814 µs |
| `Attributes.DiagnosticLimitNeverConvertsAnErrorIntoSuccess` | 14.217 µs | 4.028 µs |
| `Attributes.InputLimitsIncludeUnknownAndDuplicateValues` | 39.565 µs | 4.759 µs |
| `Attributes.BatchedSparseRecordsAgreeWithIndependentFieldChecks` | 117.109 ms | 2.726 ms |

</details>

<details>
<summary>coverage.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../modules/ann/benches/coverage.cpp) · [Tests](../../../modules/ann/tests/coverage.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `RejectImplicitNegatives/4096` | cpu | 33.722 µs | 2.297 µs | 34.366 µs | 121,465,198.7 |
| `RejectImplicitNegatives/65536` | cpu | 521.889 µs | 14.827 µs | 526.774 µs | 125,574,707.7 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Coverage.NoImplicitNegatives` | 56.968 µs | 21.000 ns |
| `Coverage.ScopeAndConflictingEvidence` | 47.209 µs | 140.000 ns |

</details>

<details>
<summary>edit.cpp · 5 kernels · 11 scenarios</summary>

[Benchmark](../../../modules/ann/benches/edit.cpp) · [Tests](../../../modules/ann/tests/edit.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `PreviewRelabelBatch/256` | cpu | 125.864 µs | 17.444 µs | 128.446 µs | 2,033,943.4 |
| `PreviewRelabelBatch/4096` | cpu | 3.176 ms | 487.254 µs | 3.176 ms | 1,289,815.4 |
| `PreviewFirstAnswers/1` | cpu | 193.243 ns | 5.729 ns | 193.215 ns | 5,174,818.4 |
| `PreviewFirstAnswers/100` | cpu | 18.193 µs | 1.393 µs | 18.192 µs | 5,496,542.9 |
| `PreviewFirstAnswers/10000` | cpu | 3.845 ms | 421.629 µs | 3.845 ms | 2,601,011.8 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Edit.SelectedBatchIsAtomicAndReversible` | 132.670 µs | 390.000 ns |
| `Edit.RefusesStaleLockedLossAndInvalidLastRow` | 133.582 µs | 17.363 µs |
| `Edit.LinkAndUnlinkBeforeDeletion` | 110.068 µs | 2.475 µs |
| `Edit.FirstAnswerPreservesInboxAndRestoresAbsence` | 97.113 µs | 8.295 µs |
| `Edit.FailedFirstAnswerLeavesNoTrace` | 169.570 µs | 6.462 µs |
| `Edit.NewProposalCapacityAndRevisionAreRechecked` | 116.721 µs | 1.323 µs |
| `Edit.RedoCannotStealAnotherDecisionsSlot` | 89.719 µs | 431.000 ns |
| `Edit.NegativeScopeAndStaleGroupedAcceptance` | 163.068 µs | 5.260 µs |
| `Edit.SparseStrokeAndComponentCorrespondence` | 212.792 µs | 24.627 µs |
| `Edit.DuplicatingAndMovingPreservesOriginalCoordinates` | 134.804 µs | 3.446 µs |
| `Edit.SecondTileFailureCannotPublishTheFirstTileOrOtherRecords` | 171.774 µs | 14.317 µs |

</details>

<details>
<summary>object.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../modules/ann/benches/object.cpp) · [Tests](../../../modules/ann/tests/object.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ValidateClassifications/4096` | cpu | 501.992 µs | 6.311 µs | 501.981 µs | 8,159,494.6 |
| `ValidateClassifications/65536` | cpu | 7.647 ms | 351.064 µs | 7.662 ms | 8,569,712.8 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Object.ClassificationOwnershipAndIdentity` | 40.156 µs | 1.002 µs |
| `Object.ClassSpecificFieldsAndUncertainty` | 50.305 µs | 471.000 ns |
| `Object.HierarchyAndDirectedRelations` | 45.196 µs | 550.000 ns |

</details>

<details>
<summary>policy.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../modules/ann/benches/policy.cpp) · [Tests](../../../modules/ann/tests/policy.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ReplayVisibilityCutoff/4096` | cpu | 122.390 µs | 929.366 ns | 123.314 µs | 33,466,699.3 |
| `ReplayVisibilityCutoff/65536` | cpu | 2.042 ms | 5.614 µs | 2.065 ms | 32,092,583.5 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Policy.ReplayTwelveBoxCropAgainstTwoVersions` | 43.492 µs | 320.000 ns |
| `Policy.PartsNeighborsAndMissingEvidence` | 31.109 µs | 982.000 ns |
| `Policy.MirrorSparseLandmarks` | 11.411 µs | 150.000 ns |

</details>

<details>
<summary>proposal.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../modules/ann/benches/proposal.cpp) · [Tests](../../../modules/ann/tests/proposal.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `DeferSuggestions/4096` | cpu | 147.077 µs | 1.922 µs | 148.785 µs | 27,849,269.0 |
| `DeferSuggestions/65536` | cpu | 2.498 ms | 76.127 µs | 2.498 ms | 26,235,866.2 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Proposal.DeferralRequiresFreshPromptAndHumanResult` | 23.364 µs | 170.000 ns |
| `Proposal.RejectionsAreScopedAndExact` | 9.027 µs | 0.000 ns |

</details>

<details>
<summary>review.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../modules/ann/benches/review.cpp) · [Tests](../../../modules/ann/tests/review.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `CheckApprovedRevisions/4096` | cpu | 1.585 µs | 56.855 ns | 1.603 µs | 2,583,455,601.7 |
| `CheckApprovedRevisions/65536` | cpu | 26.224 µs | 410.614 ns | 26.435 µs | 2,499,113,640.2 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Review.ApprovalIsRevisionSpecificAndRetainsAudit` | 12.604 µs | 110.000 ns |
| `Review.FindingDecisionNeverApproves` | 5.921 µs | 160.000 ns |
| `Review.IndependentPassesRetainMinorityAndReference` | 25.529 µs | 322.000 ns |

</details>

<details>
<summary>revision.cpp · 2 kernels · 6 scenarios</summary>

[Benchmark](../../../modules/ann/benches/revision.cpp) · [Tests](../../../modules/ann/tests/revision.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `UndoRedoBatch/256` | cpu | 27.869 µs | 346.988 ns | 27.865 µs | 18,371,355.1 |
| `UndoRedoBatch/4096` | cpu | 1.412 ms | 48.701 µs | 1.426 ms | 5,801,014.4 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Revision.ConcurrentPreviewsAndMonotoneUndo` | 104.668 µs | 221.000 ns |
| `Revision.ForkRetainsUnsavedAuditAndDropsRedo` | 89.069 µs | 292.000 ns |
| `Revision.WholeGestureEvictionAndProtectedHead` | 202.833 µs | 591.000 ns |
| `Revision.RejectsForeignCancelledAndOverflowWithoutPublication` | 185.640 µs | 15.489 µs |
| `Revision.TileGestureUndoAndRedoRoundTrip` | 159.831 µs | 8.216 µs |
| `Revision.HumanAcceptanceReviewCorrectionAndUndo` | 160.373 µs | 360.000 ns |

</details>

<details>
<summary>schema.cpp · 2 kernels · 4 scenarios</summary>

[Benchmark](../../../modules/ann/benches/schema.cpp) · [Tests](../../../modules/ann/tests/schema.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ResolveNames/64` | cpu | 4.952 µs | 83.611 ns | 4.952 µs | 12,923,408.5 |
| `ResolveNames/4096` | cpu | 748.505 µs | 9.777 µs | 748.431 µs | 5,472,239.2 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Schema.ExactNamesFieldsAndHierarchySurviveSourceDestruction` | 51.076 µs | 5.741 µs |
| `Schema.RejectsCollisionsOrMissingAndCyclicLinks` | 106.070 µs | 671.000 ns |
| `Schema.IndependentDeepForestAndCancellation` | 138.133 ms | 5.933 ms |
| `Schema.SkeletonFlipUsesSourceOrderAndReciprocalPairs` | 86.513 µs | 1.012 µs |

</details>

<details>
<summary>schema_preview.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../modules/ann/benches/schema_preview.cpp) · [Tests](../../../modules/ann/tests/schema_preview.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `PlanSchemaChanges/256` | cpu | 155.016 µs | 2.854 µs | 155.002 µs | 1,651,440.9 |
| `PlanSchemaChanges/4096` | cpu | 2.372 ms | 159.109 µs | 2.390 ms | 1,726,911.1 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `SchemaPreview.ExplicitMergeSplitRetirementAndNoNameGuessing` | 83.508 µs | 1.763 µs |
| `SchemaPreview.ReportsOnlyPotentiallyIncompatibleFields` | 93.116 µs | 762.000 ns |
| `SchemaPreview.RejectsAmbiguityAndCancellation` | 46.698 µs | 321.000 ns |

</details>

<details>
<summary>shape.cpp · 2 kernels · 4 scenarios</summary>

[Benchmark](../../../modules/ann/benches/shape.cpp) · [Tests](../../../modules/ann/tests/shape.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `PickIndexedBoxes/1024` | cpu | 88.724 µs | 6.318 µs | 88.716 µs | 11,541,459.9 |
| `PickIndexedBoxes/16384` | cpu | 1.892 ms | 293.455 µs | 1.910 ms | 8,661,583.4 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Shape.BoundedHitIndexPreservesHolesAndInstanceOverlap` | 140.515 µs | 5.810 µs |
| `Shape.PanopticRequiresSeparateSegmentsAndCells` | 35.477 µs | 70.000 ns |
| `Shape.OriginalElementIdentityAndExplicitLoss` | 19.166 µs | 81.000 ns |
| `Shape.RequiredLandmarkAndCalibrationAreChecked` | 27.502 µs | 130.000 ns |

</details>

<details>
<summary>track.cpp · 2 kernels · 4 scenarios</summary>

[Benchmark](../../../modules/ann/benches/track.cpp) · [Tests](../../../modules/ann/tests/track.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `InterpolateKeyframes/4096` | cpu | 283.802 µs | 10.287 µs | 287.010 µs | 14,432,606.1 |
| `InterpolateKeyframes/65536` | cpu | 4.533 ms | 160.745 µs | 4.533 ms | 14,457,807.1 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Track.TimeNotFrameIndexAndExactSource` | 17.443 µs | 380.000 ns |
| `Track.CorrectionInvalidatesOnlyNeighbors` | 41.468 µs | 50.000 ns |
| `Track.LineageAndProtectedCollision` | 20.018 µs | 41.000 ns |
| `Track.SpatialInterpolationAndUnsupportedTopology` | 12.694 µs | 390.000 ns |

</details>

<details>
<summary>visibility.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../modules/ann/benches/visibility.cpp) · [Tests](../../../modules/ann/tests/visibility.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ResolveProjectedVisibility/4096` | cpu | 19.618 µs | 1.848 µs | 19.616 µs | 208,791,744.8 |
| `ResolveProjectedVisibility/65536` | cpu | 1.005 ms | 57.146 µs | 1.019 ms | 65,208,245.6 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Visibility.FourViewsOneObjectAndPinnedManualEvidence` | 8.606 µs | 30.000 ns |
| `Visibility.LandmarkScopeAndUnknownEvidence` | 15.319 µs | 782.000 ns |

</details>

## Earlier measurements
<!-- current:end -->

[All reports](../README.md) · [Method](../README.md#method) · [Tutorial](../../tutor/datasets.md) · [Component](../../../modules/ann)

**13 file pairs · 26 Release cases · 52 Debug scenarios**

Annotation schemas, shapes, policies, identities and edits. The cases operate on annotation records in memory.

## Measurements

[attr](#attr) · [coverage](#coverage) · [edit](#edit) · [object](#object) · [policy](#policy) · [proposal](#proposal) · [review](#review) · [revision](#revision) · [schema](#schema) · [schema_preview](#schema_preview) · [shape](#shape) · [track](#track) · [visibility](#visibility)

Median and MAD use the indicated clock. Wall is the median elapsed time.
Units/s counts the work units defined in each source. Open a scenario table
for full test times including fixtures and assertions.

### attr

[Benchmark](../../../modules/ann/benches/attr.cpp) · [Correctness tests](../../../modules/ann/tests/attr.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `FindAttributeFields/4096` | CPU | 160.33 µs | 5.21 µs | 160.57 µs | 25,547,477 |
| `FindAttributeFields/65536` | CPU | 4.078 ms | 91.93 µs | 4.078 ms | 16,071,963 |

<details>
<summary>Debug scenarios (9)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Attributes.OwnsDefinitionsAndSortsExactKeys` | 45.80 µs | 7.78 µs |
| `Attributes.RejectsInvalidDefinitionsBeforeUse` | 173.68 µs | 7.74 µs |
| `Attributes.PreservesExactValuesAndReportsOnlyInvalidMiddleRow` | 52.31 µs | 9.00 µs |
| `Attributes.PresenceIsIndependentOfLengthAndValue` | 11.77 µs | 1.17 µs |
| `Attributes.OrderedRowsAcceptBoundariesWithoutNumericCoercion` | 39.41 µs | 5.00 µs |
| `Attributes.ChoicesAndNumericAllowedSets` | 37.72 µs | 6.55 µs |
| `Attributes.DiagnosticLimitNeverConvertsAnErrorIntoSuccess` | 10.30 µs | 40.0 ns |
| `Attributes.InputLimitsIncludeUnknownAndDuplicateValues` | 41.01 µs | 8.46 µs |
| `Attributes.BatchedSparseRecordsAgreeWithIndependentFieldChecks` | 129.816 ms | 10.308 ms |

</details>

### coverage

[Benchmark](../../../modules/ann/benches/coverage.cpp) · [Correctness tests](../../../modules/ann/tests/coverage.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `RejectImplicitNegatives/4096` | CPU | 25.65 µs | 982.8 ns | 25.64 µs | 159,706,604 |
| `RejectImplicitNegatives/65536` | CPU | 458.29 µs | 13.66 µs | 458.25 µs | 143,002,181 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Coverage.NoImplicitNegatives` | 47.82 µs | 911.0 ns |
| `Coverage.ScopeAndConflictingEvidence` | 40.09 µs | 891.0 ns |

</details>

### edit

[Benchmark](../../../modules/ann/benches/edit.cpp) · [Correctness tests](../../../modules/ann/tests/edit.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `PreviewRelabelBatch/256` | CPU | 101.26 µs | 11.06 µs | 101.36 µs | 2,528,169 |
| `PreviewRelabelBatch/4096` | CPU | 3.098 ms | 211.78 µs | 3.098 ms | 1,322,206 |

<details>
<summary>Debug scenarios (7)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Edit.SelectedBatchIsAtomicAndReversible` | 101.51 µs | 5.97 µs |
| `Edit.RefusesStaleLockedLossAndInvalidLastRow` | 101.96 µs | 18.23 µs |
| `Edit.LinkAndUnlinkBeforeDeletion` | 81.55 µs | 2.79 µs |
| `Edit.NegativeScopeAndStaleGroupedAcceptance` | 103.92 µs | 7.96 µs |
| `Edit.SparseStrokeAndComponentCorrespondence` | 146.99 µs | 7.13 µs |
| `Edit.DuplicatingAndMovingPreservesOriginalCoordinates` | 97.39 µs | 2.05 µs |
| `Edit.SecondTileFailureCannotPublishTheFirstTileOrOtherRecords` | 133.29 µs | 1.47 µs |

</details>

### object

[Benchmark](../../../modules/ann/benches/object.cpp) · [Correctness tests](../../../modules/ann/tests/object.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ValidateClassifications/4096` | CPU | 404.52 µs | 5.20 µs | 404.47 µs | 10,125,601 |
| `ValidateClassifications/65536` | CPU | 6.689 ms | 79.56 µs | 6.689 ms | 9,797,292 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Object.ClassificationOwnershipAndIdentity` | 33.58 µs | 942.0 ns |
| `Object.ClassSpecificFieldsAndUncertainty` | 45.93 µs | 2.60 µs |
| `Object.HierarchyAndDirectedRelations` | 37.97 µs | 319.0 ns |

</details>

### policy

[Benchmark](../../../modules/ann/benches/policy.cpp) · [Correctness tests](../../../modules/ann/tests/policy.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ReplayVisibilityCutoff/4096` | CPU | 107.90 µs | 2.29 µs | 107.90 µs | 37,959,917 |
| `ReplayVisibilityCutoff/65536` | CPU | 1.799 ms | 28.88 µs | 1.799 ms | 36,436,836 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Policy.ReplayTwelveBoxCropAgainstTwoVersions` | 36.57 µs | 571.0 ns |
| `Policy.PartsNeighborsAndMissingEvidence` | 25.73 µs | 50.0 ns |
| `Policy.MirrorSparseLandmarks` | 9.99 µs | 70.0 ns |

</details>

### proposal

[Benchmark](../../../modules/ann/benches/proposal.cpp) · [Correctness tests](../../../modules/ann/tests/proposal.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `DeferSuggestions/4096` | CPU | 135.40 µs | 9.57 µs | 135.39 µs | 30,250,930 |
| `DeferSuggestions/65536` | CPU | 2.208 ms | 164.08 µs | 2.208 ms | 29,676,123 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Proposal.DeferralRequiresFreshPromptAndHumanResult` | 23.73 µs | 121.0 ns |
| `Proposal.RejectionsAreScopedAndExact` | 8.88 µs | 532.0 ns |

</details>

### review

[Benchmark](../../../modules/ann/benches/review.cpp) · [Correctness tests](../../../modules/ann/tests/review.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `CheckApprovedRevisions/4096` | CPU | 1.50 µs | 31.4 ns | 1.50 µs | 2,730,157,956 |
| `CheckApprovedRevisions/65536` | CPU | 23.90 µs | 672.4 ns | 23.90 µs | 2,741,631,057 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Review.ApprovalIsRevisionSpecificAndRetainsAudit` | 10.40 µs | 31.0 ns |
| `Review.FindingDecisionNeverApproves` | 5.37 µs | 69.0 ns |
| `Review.IndependentPassesRetainMinorityAndReference` | 22.31 µs | 100.0 ns |

</details>

### revision

[Benchmark](../../../modules/ann/benches/revision.cpp) · [Correctness tests](../../../modules/ann/tests/revision.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `UndoRedoBatch/256` | CPU | 24.87 µs | 666.0 ns | 24.89 µs | 20,588,472 |
| `UndoRedoBatch/4096` | CPU | 1.152 ms | 96.45 µs | 1.152 ms | 7,109,432 |

<details>
<summary>Debug scenarios (6)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Revision.ConcurrentPreviewsAndMonotoneUndo` | 78.40 µs | 661.0 ns |
| `Revision.ForkRetainsUnsavedAuditAndDropsRedo` | 65.77 µs | 622.0 ns |
| `Revision.WholeGestureEvictionAndProtectedHead` | 149.41 µs | 462.0 ns |
| `Revision.RejectsForeignCancelledAndOverflowWithoutPublication` | 127.08 µs | 561.0 ns |
| `Revision.TileGestureUndoAndRedoRoundTrip` | 110.41 µs | 3.35 µs |
| `Revision.HumanAcceptanceReviewCorrectionAndUndo` | 117.64 µs | 4.66 µs |

</details>

### schema

[Benchmark](../../../modules/ann/benches/schema.cpp) · [Correctness tests](../../../modules/ann/tests/schema.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ResolveNames/64` | CPU | 4.58 µs | 342.6 ns | 4.58 µs | 13,983,144 |
| `ResolveNames/4096` | CPU | 600.85 µs | 21.55 µs | 600.84 µs | 6,817,021 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Schema.ExactNamesFieldsAndHierarchySurviveSourceDestruction` | 46.48 µs | 100.0 ns |
| `Schema.RejectsCollisionsOrMissingAndCyclicLinks` | 105.59 µs | 1.96 µs |
| `Schema.IndependentDeepForestAndCancellation` | 131.466 ms | 14.219 ms |
| `Schema.SkeletonFlipUsesSourceOrderAndReciprocalPairs` | 101.15 µs | 3.95 µs |

</details>

### schema_preview

[Benchmark](../../../modules/ann/benches/schema_preview.cpp) · [Correctness tests](../../../modules/ann/tests/schema_preview.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `PlanSchemaChanges/256` | CPU | 134.20 µs | 12.05 µs | 134.19 µs | 1,907,587 |
| `PlanSchemaChanges/4096` | CPU | 2.335 ms | 3.82 µs | 2.335 ms | 1,754,454 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `SchemaPreview.ExplicitMergeSplitRetirementAndNoNameGuessing` | 91.26 µs | 1.60 µs |
| `SchemaPreview.ReportsOnlyPotentiallyIncompatibleFields` | 94.84 µs | 7.00 µs |
| `SchemaPreview.RejectsAmbiguityAndCancellation` | 48.20 µs | 180.0 ns |

</details>

### shape

[Benchmark](../../../modules/ann/benches/shape.cpp) · [Correctness tests](../../../modules/ann/tests/shape.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `PickIndexedBoxes/1024` | CPU | 83.42 µs | 4.00 µs | 83.41 µs | 12,275,914 |
| `PickIndexedBoxes/16384` | CPU | 1.646 ms | 152.33 µs | 1.646 ms | 9,956,522 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Shape.BoundedHitIndexPreservesHolesAndInstanceOverlap` | 113.91 µs | 10.19 µs |
| `Shape.PanopticRequiresSeparateSegmentsAndCells` | 27.19 µs | 120.0 ns |
| `Shape.OriginalElementIdentityAndExplicitLoss` | 15.89 µs | 1.35 µs |
| `Shape.RequiredLandmarkAndCalibrationAreChecked` | 21.53 µs | 871.0 ns |

</details>

### track

[Benchmark](../../../modules/ann/benches/track.cpp) · [Correctness tests](../../../modules/ann/tests/track.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `InterpolateKeyframes/4096` | CPU | 264.73 µs | 3.56 µs | 264.70 µs | 15,472,483 |
| `InterpolateKeyframes/65536` | CPU | 4.344 ms | 419.26 µs | 4.344 ms | 15,087,341 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Track.TimeNotFrameIndexAndExactSource` | 13.77 µs | 471.0 ns |
| `Track.CorrectionInvalidatesOnlyNeighbors` | 32.23 µs | 501.0 ns |
| `Track.LineageAndProtectedCollision` | 15.90 µs | 441.0 ns |
| `Track.SpatialInterpolationAndUnsupportedTopology` | 9.56 µs | 180.0 ns |

</details>

### visibility

[Benchmark](../../../modules/ann/benches/visibility.cpp) · [Correctness tests](../../../modules/ann/tests/visibility.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ResolveProjectedVisibility/4096` | CPU | 17.78 µs | 2.31 µs | 17.78 µs | 230,373,581 |
| `ResolveProjectedVisibility/65536` | CPU | 872.81 µs | 72.56 µs | 872.81 µs | 75,086,450 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Visibility.FourViewsOneObjectAndPinnedManualEvidence` | 7.41 µs | 290.0 ns |
| `Visibility.LandmarkScopeAndUnknownEvidence` | 12.25 µs | 230.0 ns |

</details>

[All reports](../README.md) · [Reproduce locally](../../../benches/README.md)

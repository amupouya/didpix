# converter · workflows

<!-- current:start -->
[Current suite](../README.md#current-suite) · [Measurement method](../README.md#current-method)

## Current run

**9 file pairs · 19 kernel cases · 29 scenarios**. Open a file to see its results. CUDA marks cases taken from the GPU-enabled build.

<details>
<summary>batch.cpp · 2 kernels · 6 scenarios</summary>

[Benchmark](../../../apps/converter/benches/batch.cpp) · [Tests](../../../apps/converter/tests/batch.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ConvertCocoBatch/128` | cpu | 459.006 µs | 17.872 µs | 476.917 µs | 278,863.8 |
| `ConvertCocoBatch/2048` | cpu | 12.085 ms | 1.354 ms | 12.086 ms | 169,460.4 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `ConverterBatch.VerifyTheWholeSelectionWithApprovedMaskAndNegative` | 563.183 µs | 26.290 µs |
| `ConverterBatch.LateBlockerAndPartialManifestPreventAllStaging` | 828.474 µs | 25.728 µs |
| `ConverterBatch.AliasedOutputNamesFailBeforeWriting` | 312.610 µs | 8.586 µs |
| `ConverterBatch.CorruptionAndStorageFailureCannotReturnSuccess` | 563.624 µs | 6.873 µs |
| `ConverterBatch.CountAllPendingChangesBeforeAskingForApproval` | 425.753 µs | 5.359 µs |
| `ConverterBatch.PreserveRowIdentityAcrossMultipleDecodeAndVerificationBlocks` | 60.832 ms | 34.465 µs |

</details>

<details>
<summary>detect.cpp · 2 kernels · 5 scenarios</summary>

[Benchmark](../../../apps/converter/benches/detect.cpp) · [Tests](../../../apps/converter/tests/detect.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `PrepareCocoBoxes/1024` | cpu | 1.374 ms | 243.765 µs | 1.374 ms | 745,118.2 |
| `PrepareCocoBoxes/16384` | cpu | 26.556 ms | 1.614 ms | 26.557 ms | 616,953.3 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `ConverterDetect.MeasureOccupiedCellsInsteadOfTrustingTheBox` | 264.469 µs | 2.575 µs |
| `ConverterDetect.RejectStaleSelectionsAndInvalidDestinationNames` | 375.690 µs | 10.150 µs |
| `ConverterDetect.PreserveFieldLossesAndRejectEmptyRegions` | 300.577 µs | 4.178 µs |
| `ConverterDetect.CombineSchemaAndMaskEvidenceForTheSameObject` | 391.839 µs | 16.821 µs |
| `ConverterDetect.SplitChoicesBindToPhysicalAnnotationOrder` | 255.212 µs | 611.000 ns |

</details>

<details>
<summary>local.cpp · 3 kernels · 3 scenarios</summary>

[Benchmark](../../../apps/converter/benches/local.cpp) · [Tests](../../../apps/converter/tests/local.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `LocalReadback/128/1/real_time` | wall | 1.880 ms | 133.470 µs | 1.880 ms | 68,081.8 |
| `LocalReadback/2048/1/real_time` | wall | 32.096 ms | 2.161 ms | 32.096 ms | 63,808.6 |
| `LocalReadback/8/16384/real_time` | wall | 32.557 ms | 2.184 ms | 32.557 ms | 245.7 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Local.NestedLabelsAndNegativesSurviveIndependentReadback` | 1.128 ms | 35.857 µs |
| `Local.DetectModifiedLabelsAndSidecars` | 731.431 µs | 46.458 µs |
| `Local.NoStageBeforeApprovalAndNoWritesOutsideTheBudget` | 873.889 µs | 71.726 µs |

</details>

<details>
<summary>mapping.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/converter/benches/mapping.cpp) · [Tests](../../../apps/converter/tests/mapping.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `MapObjects/64` | cpu | 2.040 µs | 20.988 ns | 2.040 µs | 31,367,936.7 |
| `MapObjects/4096` | cpu | 124.638 µs | 208.670 ns | 124.627 µs | 32,863,133.0 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `ConverterMapping.SparseClassesAndZeroIdsAreReversible` | 36.910 µs | 2.885 µs |
| `ConverterMapping.MergeNeedsApprovalAndSplitNeedsAnExplicitChoice` | 89.699 µs | 982.000 ns |

</details>

<details>
<summary>plan.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../apps/converter/benches/plan.cpp) · [Tests](../../../apps/converter/tests/plan.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `AuditLosslessRoute/1024` | cpu | 301.946 µs | 6.707 µs | 301.963 µs | 3,391,329.9 |
| `AuditLosslessRoute/16384` | cpu | 8.778 ms | 420.671 µs | 8.778 ms | 1,866,449.7 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `ConverterPlan.CountEveryAffectedObjectEvenWhenExamplesAreHidden` | 277.574 µs | 18.194 µs |
| `ConverterPlan.DecisionsPinTheDestinationAndExactSubstitute` | 393.393 µs | 1.964 µs |
| `ConverterPlan.ChangedRevisionsAndUnresolvableClassesBlockDelivery` | 488.652 µs | 31.159 µs |

</details>

<details>
<summary>profile.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/converter/benches/profile.cpp) · [Tests](../../../apps/converter/tests/profile.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ResolveConversionRoutes/4096` | cpu | 1.009 ms | 71.596 µs | 1.009 ms | 4,058,140.7 |
| `ResolveConversionRoutes/65536` | cpu | 15.301 ms | 59.802 µs | 15.303 ms | 4,283,072.3 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `ConverterProfile.OnlyExactTaskAndDialectEnableTheRoute` | 1.336 ms | 25.788 µs |
| `ConverterProfile.OperationAndAvailabilityAreIndependent` | 1.362 ms | 1.022 µs |

</details>

<details>
<summary>source.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/converter/benches/source.cpp) · [Tests](../../../apps/converter/tests/source.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `IndexCocoImages/1024` | cpu | 2.274 ms | 165.189 µs | 2.274 ms | 450,274.2 |
| `IndexCocoImages/16384` | cpu | 39.988 ms | 1.632 ms | 39.988 ms | 409,718.5 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `ConverterSource.ImageOrderIsIndependentOfPhysicalRows` | 168.999 µs | 5.620 µs |
| `ConverterSource.NoUnboundedOrCancelledDelivery` | 141.847 µs | 1.011 µs |

</details>

<details>
<summary>stage.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../apps/converter/benches/stage.cpp) · [Tests](../../../apps/converter/tests/stage.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `StageYoloLabels/1024` | cpu | 773.598 µs | 26.030 µs | 773.580 µs | 1,323,684.1 |
| `StageYoloLabels/16384` | cpu | 14.898 ms | 694.226 µs | 14.898 ms | 1,099,758.4 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `ConverterStage.OnlyTheApprovedProxyReachesTemporaryStorage` | 412.870 µs | 19.858 µs |
| `ConverterStage.EmptyLabelsStillCarryImageIdentity` | 197.453 µs | 3.165 µs |
| `ConverterStage.CancellationAndFailedStorageAreNotSuccess` | 246.916 µs | 2.114 µs |

</details>

<details>
<summary>verify.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../apps/converter/benches/verify.cpp) · [Tests](../../../apps/converter/tests/verify.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `VerifyYoloLabels/1024` | cpu | 176.009 µs | 6.954 µs | 176.038 µs | 5,817,900.5 |
| `VerifyYoloLabels/16384` | cpu | 2.914 ms | 161.323 µs | 2.914 ms | 5,622,495.9 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `ConverterVerify.PixelToleranceNeverAppliesToClassesOrObjectIds` | 252.377 µs | 1.093 µs |
| `ConverterVerify.IndependentEvidenceRejectsWrongImagesAndChangedRowCounts` | 268.607 µs | 18.094 µs |
| `ConverterVerify.AnEmptyNegativeNeedsAnIndependentSidecar` | 187.815 µs | 2.945 µs |

</details>

## Earlier measurements
<!-- current:end -->

[All reports](../README.md) · [Method](../README.md#method) · [Tutorial](../../tutor/workflows.md) · [Component](../../../apps/converter)

**8 file pairs · 16 Release cases · 26 Debug scenarios**

COCO inputs, identity mapping, YOLO conversion, staging and verification. The dataset export below includes filesystem work.

### COCO instances → YOLO Detect

The [export driver](../../../apps/converter/benches/coco/compare.py) reads
the same 36,335 non-crowd boxes from 4,952 images and writes labels to a
fresh directory. Masks and empty images are excluded. Both timers exclude
process startup. DidPix also reopens its staged outputs. An independent
checker validates the classes and coordinates after timing. Runs alternate
order. Peak process RSS includes loaded dependencies.

```text
DidPix               █████████████████████      768.555 ms
Ultralytics          ████████████████████████   877.723 ms
```

| Exporter | Runs | Median | MAD | Median peak RSS | Largest coordinate error |
|:---|---:|---:|---:|---:|---:|
| DidPix | 6 | 768.555 ms | 3.785 ms | 66.6 MiB | 2.27e-13 px |
| Ultralytics 8.4.266 | 6 | 877.723 ms | 7.222 ms | 237.5 MiB | 0.00048 px |

## Measurements

[batch](#batch) · [detect](#detect) · [mapping](#mapping) · [plan](#plan) · [profile](#profile) · [source](#source) · [stage](#stage) · [verify](#verify)

Median and MAD use the indicated clock. Wall is the median elapsed time.
Units/s counts the work units defined in each source. Open a scenario table
for full test times including fixtures and assertions.

### batch

[Benchmark](../../../apps/converter/benches/batch.cpp) · [Correctness tests](../../../apps/converter/tests/batch.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ConvertCocoBatch/128` | CPU | 369.61 µs | 15.00 µs | 370.34 µs | 346,315 |
| `ConvertCocoBatch/2048` | CPU | 8.352 ms | 187.94 µs | 8.352 ms | 245,200 |

<details>
<summary>Debug scenarios (6)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `ConverterBatch.VerifyTheWholeSelectionWithApprovedMaskAndNegative` | 671.72 µs | 5.93 µs |
| `ConverterBatch.LateBlockerAndPartialManifestPreventAllStaging` | 863.88 µs | 14.90 µs |
| `ConverterBatch.AliasedOutputNamesFailBeforeWriting` | 336.71 µs | 30.58 µs |
| `ConverterBatch.CorruptionAndStorageFailureCannotReturnSuccess` | 655.80 µs | 2.75 µs |
| `ConverterBatch.CountAllPendingChangesBeforeAskingForApproval` | 484.19 µs | 25.94 µs |
| `ConverterBatch.PreserveRowIdentityAcrossMultipleDecodeAndVerificationBlocks` | 72.515 ms | 2.352 ms |

</details>

### detect

[Benchmark](../../../apps/converter/benches/detect.cpp) · [Correctness tests](../../../apps/converter/tests/detect.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `PrepareCocoBoxes/1024` | CPU | 1.078 ms | 19.30 µs | 1.078 ms | 950,007 |
| `PrepareCocoBoxes/16384` | CPU | 23.191 ms | 381.41 µs | 23.191 ms | 706,492 |

<details>
<summary>Debug scenarios (5)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `ConverterDetect.MeasureOccupiedCellsInsteadOfTrustingTheBox` | 293.41 µs | 6.80 µs |
| `ConverterDetect.RejectStaleSelectionsAndInvalidDestinationNames` | 452.13 µs | 5.62 µs |
| `ConverterDetect.PreserveFieldLossesAndRejectEmptyRegions` | 372.95 µs | 2.98 µs |
| `ConverterDetect.CombineSchemaAndMaskEvidenceForTheSameObject` | 503.60 µs | 44.34 µs |
| `ConverterDetect.SplitChoicesBindToPhysicalAnnotationOrder` | 296.84 µs | 350.0 ns |

</details>

### mapping

[Benchmark](../../../apps/converter/benches/mapping.cpp) · [Correctness tests](../../../apps/converter/tests/mapping.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `MapObjects/64` | CPU | 1.95 µs | 20.8 ns | 1.95 µs | 32,886,065 |
| `MapObjects/4096` | CPU | 120.29 µs | 1.40 µs | 120.28 µs | 34,050,123 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `ConverterMapping.SparseClassesAndZeroIdsAreReversible` | 49.02 µs | 1.16 µs |
| `ConverterMapping.MergeNeedsApprovalAndSplitNeedsAnExplicitChoice` | 103.48 µs | 1.96 µs |

</details>

### plan

[Benchmark](../../../apps/converter/benches/plan.cpp) · [Correctness tests](../../../apps/converter/tests/plan.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `AuditLosslessRoute/1024` | CPU | 266.97 µs | 13.74 µs | 266.96 µs | 3,835,566 |
| `AuditLosslessRoute/16384` | CPU | 8.430 ms | 482.19 µs | 8.430 ms | 1,943,485 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `ConverterPlan.CountEveryAffectedObjectEvenWhenExamplesAreHidden` | 329.56 µs | 10.71 µs |
| `ConverterPlan.DecisionsPinTheDestinationAndExactSubstitute` | 496.14 µs | 48.28 µs |
| `ConverterPlan.ChangedRevisionsAndUnresolvableClassesBlockDelivery` | 550.37 µs | 12.74 µs |

</details>

### profile

[Benchmark](../../../apps/converter/benches/profile.cpp) · [Correctness tests](../../../apps/converter/tests/profile.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ResolveConversionRoutes/4096` | CPU | 964.93 µs | 18.11 µs | 964.81 µs | 4,244,879 |
| `ResolveConversionRoutes/65536` | CPU | 15.783 ms | 339.51 µs | 15.783 ms | 4,152,358 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `ConverterProfile.OnlyExactTaskAndDialectEnableTheRoute` | 1.703 ms | 117.78 µs |
| `ConverterProfile.OperationAndAvailabilityAreIndependent` | 1.696 ms | 123.92 µs |

</details>

### source

[Benchmark](../../../apps/converter/benches/source.cpp) · [Correctness tests](../../../apps/converter/tests/source.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `IndexCocoImages/1024` | CPU | 2.282 ms | 40.40 µs | 2.284 ms | 448,763 |
| `IndexCocoImages/16384` | CPU | 38.910 ms | 1.164 ms | 38.932 ms | 421,070 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `ConverterSource.ImageOrderIsIndependentOfPhysicalRows` | 193.72 µs | 9.51 µs |
| `ConverterSource.NoUnboundedOrCancelledDelivery` | 161.71 µs | 7.57 µs |

</details>

### stage

[Benchmark](../../../apps/converter/benches/stage.cpp) · [Correctness tests](../../../apps/converter/tests/stage.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `StageYoloLabels/1024` | CPU | 742.84 µs | 11.15 µs | 742.88 µs | 1,378,489 |
| `StageYoloLabels/16384` | CPU | 14.480 ms | 428.58 µs | 14.480 ms | 1,131,507 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `ConverterStage.OnlyTheApprovedProxyReachesTemporaryStorage` | 529.18 µs | 2.06 µs |
| `ConverterStage.EmptyLabelsStillCarryImageIdentity` | 249.91 µs | 38.98 µs |
| `ConverterStage.CancellationAndFailedStorageAreNotSuccess` | 351.93 µs | 15.21 µs |

</details>

### verify

[Benchmark](../../../apps/converter/benches/verify.cpp) · [Correctness tests](../../../apps/converter/tests/verify.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `VerifyYoloLabels/1024` | CPU | 167.83 µs | 9.02 µs | 167.82 µs | 6,101,579 |
| `VerifyYoloLabels/16384` | CPU | 2.752 ms | 40.17 µs | 2.752 ms | 5,952,418 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `ConverterVerify.PixelToleranceNeverAppliesToClassesOrObjectIds` | 302.07 µs | 4.03 µs |
| `ConverterVerify.IndependentEvidenceRejectsWrongImagesAndChangedRowCounts` | 333.20 µs | 47.16 µs |
| `ConverterVerify.AnEmptyNegativeNeedsAnIndependentSidecar` | 208.39 µs | 1.85 µs |

</details>

[All reports](../README.md) · [Reproduce locally](../../../benches/README.md)

# converter · workflows

<!-- current:start -->
[Current suite](../README.md#current-suite) · [Measurement method](../README.md#current-method)

## Current run

**8 file pairs · 16 kernel cases · 26 scenarios**. Open a file to see its results. CUDA marks cases taken from the GPU-enabled build.

<details>
<summary>batch.cpp · 2 kernels · 6 scenarios</summary>

[Benchmark](../../../apps/converter/benches/batch.cpp) · [Tests](../../../apps/converter/tests/batch.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ConvertCocoBatch/128` | cpu | 524.299 µs | 15.794 µs | 524.337 µs | 244,135.6 |
| `ConvertCocoBatch/2048` | cpu | 10.115 ms | 1.179 ms | 10.115 ms | 202,475.1 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `ConverterBatch.VerifyTheWholeSelectionWithApprovedMaskAndNegative` | 593.771 µs | 2.325 µs |
| `ConverterBatch.LateBlockerAndPartialManifestPreventAllStaging` | 866.876 µs | 84.249 µs |
| `ConverterBatch.AliasedOutputNamesFailBeforeWriting` | 352.465 µs | 45.976 µs |
| `ConverterBatch.CorruptionAndStorageFailureCannotReturnSuccess` | 806.091 µs | 59.542 µs |
| `ConverterBatch.CountAllPendingChangesBeforeAskingForApproval` | 615.071 µs | 153.500 µs |
| `ConverterBatch.PreserveRowIdentityAcrossMultipleDecodeAndVerificationBlocks` | 70.865 ms | 5.870 ms |

</details>

<details>
<summary>detect.cpp · 2 kernels · 5 scenarios</summary>

[Benchmark](../../../apps/converter/benches/detect.cpp) · [Tests](../../../apps/converter/tests/detect.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `PrepareCocoBoxes/1024` | cpu | 1.294 ms | 38.856 µs | 1.294 ms | 791,404.8 |
| `PrepareCocoBoxes/16384` | cpu | 28.944 ms | 4.170 ms | 28.947 ms | 566,058.9 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `ConverterDetect.MeasureOccupiedCellsInsteadOfTrustingTheBox` | 416.756 µs | 76.235 µs |
| `ConverterDetect.RejectStaleSelectionsAndInvalidDestinationNames` | 570.968 µs | 146.708 µs |
| `ConverterDetect.PreserveFieldLossesAndRejectEmptyRegions` | 403.832 µs | 85.281 µs |
| `ConverterDetect.CombineSchemaAndMaskEvidenceForTheSameObject` | 529.459 µs | 97.914 µs |
| `ConverterDetect.SplitChoicesBindToPhysicalAnnotationOrder` | 368.806 µs | 97.995 µs |

</details>

<details>
<summary>mapping.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/converter/benches/mapping.cpp) · [Tests](../../../apps/converter/tests/mapping.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `MapObjects/64` | cpu | 2.261 µs | 131.514 ns | 2.260 µs | 28,310,750.8 |
| `MapObjects/4096` | cpu | 131.203 µs | 2.015 µs | 131.190 µs | 31,218,883.1 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `ConverterMapping.SparseClassesAndZeroIdsAreReversible` | 64.131 µs | 5.190 µs |
| `ConverterMapping.MergeNeedsApprovalAndSplitNeedsAnExplicitChoice` | 142.890 µs | 14.838 µs |

</details>

<details>
<summary>plan.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../apps/converter/benches/plan.cpp) · [Tests](../../../apps/converter/tests/plan.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `AuditLosslessRoute/1024` | cpu | 314.496 µs | 20.780 µs | 314.453 µs | 3,256,002.6 |
| `AuditLosslessRoute/16384` | cpu | 8.764 ms | 310.098 µs | 8.764 ms | 1,869,403.8 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `ConverterPlan.CountEveryAffectedObjectEvenWhenExamplesAreHidden` | 355.691 µs | 73.188 µs |
| `ConverterPlan.DecisionsPinTheDestinationAndExactSubstitute` | 539.088 µs | 111.180 µs |
| `ConverterPlan.ChangedRevisionsAndUnresolvableClassesBlockDelivery` | 610.983 µs | 123.122 µs |

</details>

<details>
<summary>profile.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/converter/benches/profile.cpp) · [Tests](../../../apps/converter/tests/profile.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ResolveConversionRoutes/4096` | cpu | 987.482 µs | 35.638 µs | 988.347 µs | 4,147,924.7 |
| `ResolveConversionRoutes/65536` | cpu | 15.919 ms | 952.541 µs | 15.919 ms | 4,116,875.6 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `ConverterProfile.OnlyExactTaskAndDialectEnableTheRoute` | 1.668 ms | 228.390 µs |
| `ConverterProfile.OperationAndAvailabilityAreIndependent` | 2.298 ms | 448.466 µs |

</details>

<details>
<summary>source.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/converter/benches/source.cpp) · [Tests](../../../apps/converter/tests/source.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `IndexCocoImages/1024` | cpu | 2.412 ms | 174.595 µs | 2.415 ms | 424,499.6 |
| `IndexCocoImages/16384` | cpu | 43.485 ms | 290.637 µs | 43.485 ms | 376,774.0 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `ConverterSource.ImageOrderIsIndependentOfPhysicalRows` | 296.099 µs | 25.177 µs |
| `ConverterSource.NoUnboundedOrCancelledDelivery` | 291.901 µs | 25.358 µs |

</details>

<details>
<summary>stage.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../apps/converter/benches/stage.cpp) · [Tests](../../../apps/converter/tests/stage.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `StageYoloLabels/1024` | cpu | 773.155 µs | 20.516 µs | 774.110 µs | 1,324,442.5 |
| `StageYoloLabels/16384` | cpu | 15.416 ms | 229.791 µs | 15.417 ms | 1,062,764.8 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `ConverterStage.OnlyTheApprovedProxyReachesTemporaryStorage` | 526.905 µs | 117.252 µs |
| `ConverterStage.EmptyLabelsStillCarryImageIdentity` | 238.511 µs | 34.045 µs |
| `ConverterStage.CancellationAndFailedStorageAreNotSuccess` | 318.721 µs | 59.191 µs |

</details>

<details>
<summary>verify.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../apps/converter/benches/verify.cpp) · [Tests](../../../apps/converter/tests/verify.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `VerifyYoloLabels/1024` | cpu | 179.611 µs | 14.274 µs | 179.607 µs | 5,701,221.7 |
| `VerifyYoloLabels/16384` | cpu | 3.266 ms | 166.999 µs | 3.268 ms | 5,017,183.5 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `ConverterVerify.PixelToleranceNeverAppliesToClassesOrObjectIds` | 334.341 µs | 67.287 µs |
| `ConverterVerify.IndependentEvidenceRejectsWrongImagesAndChangedRowCounts` | 272.975 µs | 861.000 ns |
| `ConverterVerify.AnEmptyNegativeNeedsAnIndependentSidecar` | 216.879 µs | 33.573 µs |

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

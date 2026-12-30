# converter · workflows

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
| `ConvertCocoBatch/128` | CPU | 733.30 µs | 175.50 µs | 733.08 µs | 174,553 |
| `ConvertCocoBatch/2048` | CPU | 14.537 ms | 2.378 ms | 14.537 ms | 140,885 |

<details>
<summary>Debug scenarios (6)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `ConverterBatch.VerifyTheWholeSelectionWithApprovedMaskAndNegative` | 721.31 µs | 10.16 µs |
| `ConverterBatch.LateBlockerAndPartialManifestPreventAllStaging` | 948.07 µs | 43.07 µs |
| `ConverterBatch.AliasedOutputNamesFailBeforeWriting` | 381.03 µs | 18.13 µs |
| `ConverterBatch.CorruptionAndStorageFailureCannotReturnSuccess` | 721.01 µs | 6.72 µs |
| `ConverterBatch.CountAllPendingChangesBeforeAskingForApproval` | 551.61 µs | 28.01 µs |
| `ConverterBatch.PreserveRowIdentityAcrossMultipleDecodeAndVerificationBlocks` | 83.139 ms | 1.394 ms |

</details>

### detect

[Benchmark](../../../apps/converter/benches/detect.cpp) · [Correctness tests](../../../apps/converter/tests/detect.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `PrepareCocoBoxes/1024` | CPU | 1.738 ms | 239.88 µs | 1.738 ms | 589,090 |
| `PrepareCocoBoxes/16384` | CPU | 39.127 ms | 3.191 ms | 39.127 ms | 418,737 |

<details>
<summary>Debug scenarios (5)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `ConverterDetect.MeasureOccupiedCellsInsteadOfTrustingTheBox` | 335.66 µs | 6.68 µs |
| `ConverterDetect.RejectStaleSelectionsAndInvalidDestinationNames` | 513.50 µs | 4.25 µs |
| `ConverterDetect.PreserveFieldLossesAndRejectEmptyRegions` | 380.09 µs | 50.0 ns |
| `ConverterDetect.CombineSchemaAndMaskEvidenceForTheSameObject` | 509.60 µs | 25.22 µs |
| `ConverterDetect.SplitChoicesBindToPhysicalAnnotationOrder` | 320.74 µs | 7.22 µs |

</details>

### mapping

[Benchmark](../../../apps/converter/benches/mapping.cpp) · [Correctness tests](../../../apps/converter/tests/mapping.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `MapObjects/64` | CPU | 2.31 µs | 67.1 ns | 2.31 µs | 27,717,045 |
| `MapObjects/4096` | CPU | 136.92 µs | 5.62 µs | 136.90 µs | 29,916,366 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `ConverterMapping.SparseClassesAndZeroIdsAreReversible` | 52.85 µs | 661.0 ns |
| `ConverterMapping.MergeNeedsApprovalAndSplitNeedsAnExplicitChoice` | 117.37 µs | 6.00 µs |

</details>

### plan

[Benchmark](../../../apps/converter/benches/plan.cpp) · [Correctness tests](../../../apps/converter/tests/plan.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `AuditLosslessRoute/1024` | CPU | 435.51 µs | 29.24 µs | 435.53 µs | 2,351,247 |
| `AuditLosslessRoute/16384` | CPU | 11.457 ms | 383.73 µs | 11.457 ms | 1,430,035 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `ConverterPlan.CountEveryAffectedObjectEvenWhenExamplesAreHidden` | 340.91 µs | 3.42 µs |
| `ConverterPlan.DecisionsPinTheDestinationAndExactSubstitute` | 545.94 µs | 32.57 µs |
| `ConverterPlan.ChangedRevisionsAndUnresolvableClassesBlockDelivery` | 693.70 µs | 77.25 µs |

</details>

### profile

[Benchmark](../../../apps/converter/benches/profile.cpp) · [Correctness tests](../../../apps/converter/tests/profile.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ResolveConversionRoutes/4096` | CPU | 1.524 ms | 22.13 µs | 1.524 ms | 2,686,805 |
| `ResolveConversionRoutes/65536` | CPU | 24.494 ms | 1.149 ms | 24.494 ms | 2,675,565 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `ConverterProfile.OnlyExactTaskAndDialectEnableTheRoute` | 1.924 ms | 90.32 µs |
| `ConverterProfile.OperationAndAvailabilityAreIndependent` | 2.034 ms | 46.04 µs |

</details>

### source

[Benchmark](../../../apps/converter/benches/source.cpp) · [Correctness tests](../../../apps/converter/tests/source.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `IndexCocoImages/1024` | CPU | 3.303 ms | 94.75 µs | 3.307 ms | 310,043 |
| `IndexCocoImages/16384` | CPU | 58.725 ms | 2.134 ms | 58.773 ms | 278,994 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `ConverterSource.ImageOrderIsIndependentOfPhysicalRows` | 238.07 µs | 9.0 ns |
| `ConverterSource.NoUnboundedOrCancelledDelivery` | 192.25 µs | 6.55 µs |

</details>

### stage

[Benchmark](../../../apps/converter/benches/stage.cpp) · [Correctness tests](../../../apps/converter/tests/stage.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `StageYoloLabels/1024` | CPU | 1.060 ms | 48.26 µs | 1.060 ms | 966,122 |
| `StageYoloLabels/16384` | CPU | 20.576 ms | 588.33 µs | 20.576 ms | 796,267 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `ConverterStage.OnlyTheApprovedProxyReachesTemporaryStorage` | 530.69 µs | 31.82 µs |
| `ConverterStage.EmptyLabelsStillCarryImageIdentity` | 240.31 µs | 2.33 µs |
| `ConverterStage.CancellationAndFailedStorageAreNotSuccess` | 340.83 µs | 15.38 µs |

</details>

### verify

[Benchmark](../../../apps/converter/benches/verify.cpp) · [Correctness tests](../../../apps/converter/tests/verify.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `VerifyYoloLabels/1024` | CPU | 263.22 µs | 1.81 µs | 263.22 µs | 3,890,242 |
| `VerifyYoloLabels/16384` | CPU | 4.285 ms | 301.94 µs | 4.285 ms | 3,823,854 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `ConverterVerify.PixelToleranceNeverAppliesToClassesOrObjectIds` | 326.68 µs | 8.98 µs |
| `ConverterVerify.IndependentEvidenceRejectsWrongImagesAndChangedRowCounts` | 351.89 µs | 6.48 µs |
| `ConverterVerify.AnEmptyNegativeNeedsAnIndependentSidecar` | 244.14 µs | 4.73 µs |

</details>

[All reports](../README.md) · [Reproduce locally](../../../benches/README.md)

# cleaner · workflows

[All reports](../README.md) · [Method](../README.md#method) · [Tutorial](../../tutor/workflows.md) · [Component](../../../apps/cleaner)

**9 file pairs · 20 Release cases · 25 Debug scenarios**

Quality checks, duplicates, corrections, encoding and verification. Image content and compression settings influence the encoder.

## Measurements

[batch](#batch) · [correct](#correct) · [duplicates](#duplicates) · [encode](#encode) · [keep](#keep) · [quality](#quality) · [quarantine](#quarantine) · [spatial](#spatial) · [verify](#verify)

Median and MAD use the indicated clock. Wall is the median elapsed time.
Units/s counts the work units defined in each source. Open a scenario table
for full test times including fixtures and assertions.

### batch

[Benchmark](../../../apps/cleaner/benches/batch.cpp) · [Correctness tests](../../../apps/cleaner/tests/batch.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `VerifyPng/32/0` | CPU | 85.47 µs | 5.11 µs | 86.99 µs | 11,980,992 |
| `VerifyPng/512/0` | CPU | 14.284 ms | 1.106 ms | 14.284 ms | 18,352,149 |
| `VerifyPng/32/1` | CPU | 75.86 µs | 3.61 µs | 76.13 µs | 13,497,988 |
| `VerifyPng/512/1` | CPU | 13.528 ms | 648.81 µs | 13.528 ms | 19,377,735 |

<details>
<summary>Debug scenarios (8)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Batch.VerifyEachImmutablePairAndStopOnChangedEvidence` | 12.714 ms | 1.799 ms |
| `Batch.InvalidLateProfileAndCancellationPreventStaging` | 143.39 µs | 5.95 µs |
| `Batch.ReadStoredExifOnceAndRemoveItFromTheNewPair` | 319.40 µs | 45.58 µs |
| `Batch.PropagateSinkFailure` | 118.58 µs | 4.17 µs |
| `Batch.RejectPartialLineBeforeAnyStaging` | 57.41 µs | 13.14 µs |
| `Batch.DuplicateTargetsAndStaleMiddleLabelsFailBeforeStaging` | 60.53 µs | 2.85 µs |
| `Batch.MixedFileAndMemoryJobsShareABoundedPreflightWindow` | 522.72 µs | 70.55 µs |
| `Batch.DuplicateTargetsFailBeforeReadingAnInvalidSource` | 26.71 µs | 8.44 µs |

</details>

### correct

[Benchmark](../../../apps/cleaner/benches/correct.cpp) · [Correctness tests](../../../apps/cleaner/tests/correct.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ReflectStoredPixels/512` | CPU | 92.56 µs | 9.63 µs | 93.13 µs | 2,832,071,721 |
| `ReflectStoredPixels/2048` | CPU | 2.892 ms | 513.24 µs | 2.965 ms | 1,450,119,872 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Correct.RotateThenDoubleBothAxes` | 158.29 µs | 24.45 µs |
| `Correct.AllExifCornersAndRejection` | 298.14 µs | 9.80 µs |

</details>

### duplicates

[Benchmark](../../../apps/cleaner/benches/duplicates.cpp) · [Correctness tests](../../../apps/cleaner/tests/duplicates.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `FindExactPrintPairs/4096` | CPU | 483.74 µs | 13.69 µs | 502.63 µs | 8,467,287 |
| `FindExactPrintPairs/65536` | CPU | 13.164 ms | 841.91 µs | 15.374 ms | 4,978,480 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Duplicates.BandSearchMatchesExhaustiveReference` | 3.110 ms | 105.40 µs |
| `Duplicates.HashCollisionNeedsPixelVerification` | 258.10 µs | 20.66 µs |

</details>

### encode

[Benchmark](../../../apps/cleaner/benches/encode.cpp) · [Correctness tests](../../../apps/cleaner/tests/encode.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `EncodeLosslessFrames/512` | CPU | 5.274 ms | 786.25 µs | 5.572 ms | 49,704,352 |
| `EncodeLosslessFrames/2048` | CPU | 76.190 ms | 4.286 ms | 82.118 ms | 55,050,645 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Encode.FreshPayloadForEachCodec` | 393.31 µs | 1.30 µs |
| `Encode.LossMustBeExplicitAndFormatsCannotDropAlphaSilently` | 82.60 µs | 17.47 µs |

</details>

### keep

[Benchmark](../../../apps/cleaner/benches/keep.cpp) · [Correctness tests](../../../apps/cleaner/tests/keep.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `SelectReviewedDuplicate/4096` | CPU | 2.273 ms | 234.67 µs | 2.523 ms | 1,801,924 |
| `SelectReviewedDuplicate/65536` | CPU | 35.535 ms | 3.479 ms | 35.722 ms | 1,844,278 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Keep.SoleReviewOverridesSharpness` | 42.68 µs | 2.39 µs |
| `Keep.IncompleteAndNearOnlyAreReviewOnly` | 41.78 µs | 1.34 µs |
| `Keep.RejectContradictoryOrUnmeasuredCopies` | 32.64 µs | 1.41 µs |

</details>

### quality

[Benchmark](../../../apps/cleaner/benches/quality.cpp) · [Correctness tests](../../../apps/cleaner/tests/quality.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `MeasureRampExposure/512` | CPU | 1.274 ms | 61.27 µs | 1.273 ms | 205,833,577 |
| `MeasureRampExposure/2048` | CPU | 27.519 ms | 1.059 ms | 27.521 ms | 152,415,804 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Quality.InclusiveCutoffsAndStrictFractions` | 43.54 µs | 4.58 µs |
| `Quality.FlatFieldAndInvalidPolicy` | 59.41 µs | 4.72 µs |

</details>

### quarantine

[Benchmark](../../../apps/cleaner/benches/quarantine.cpp) · [Correctness tests](../../../apps/cleaner/tests/quarantine.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `PreviewQuarantineBatch/1024` | CPU | 394.39 µs | 36.31 µs | 394.40 µs | 2,596,398 |
| `PreviewQuarantineBatch/16384` | CPU | 9.256 ms | 109.40 µs | 9.267 ms | 1,770,047 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Quarantine.RestoreOriginalDocumentAndSampleCorrespondence` | 154.40 µs | 18.21 µs |
| `Quarantine.RejectMissingReviewOrWrongSurvivor` | 131.58 µs | 24.56 µs |

</details>

### spatial

[Benchmark](../../../apps/cleaner/benches/spatial.cpp) · [Correctness tests](../../../apps/cleaner/tests/spatial.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `DetectIsolatedReturns/4096` | CPU | 1.610 ms | 138.35 µs | 1.610 ms | 2,543,695 |
| `DetectIsolatedReturns/65536` | CPU | 34.816 ms | 2.162 ms | 35.118 ms | 1,882,364 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Spatial.RadiusCrossesSignedCellsAndIgnoresCopies` | 44.70 µs | 3.61 µs |
| `Spatial.SignedDepthResidualAndIncompleteReference` | 298.43 µs | 33.52 µs |

</details>

### verify

[Benchmark](../../../apps/cleaner/benches/verify.cpp) · [Correctness tests](../../../apps/cleaner/tests/verify.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `VerifyStagedPng/512` | CPU | 522.44 µs | 37.17 µs | 524.79 µs | 501,769,718 |
| `VerifyStagedPng/2048` | CPU | 11.805 ms | 1.244 ms | 11.814 ms | 355,312,109 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Verify.InspectInteriorVerticesAndMaskRuns` | 617.00 µs | 77.82 µs |
| `Verify.ReopenAndMeasureEvenWhenByteComparisonPasses` | 221.30 µs | 17.17 µs |

</details>

[All reports](../README.md) · [Reproduce locally](../../../benches/README.md)

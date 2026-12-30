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
| `VerifyPng/32/0` | CPU | 120.89 µs | 7.90 µs | 120.89 µs | 8,470,616 |
| `VerifyPng/512/0` | CPU | 20.917 ms | 2.008 ms | 21.024 ms | 12,532,854 |
| `VerifyPng/32/1` | CPU | 127.40 µs | 5.01 µs | 127.41 µs | 8,037,764 |
| `VerifyPng/512/1` | CPU | 20.374 ms | 1.652 ms | 20.375 ms | 12,866,295 |

<details>
<summary>Debug scenarios (8)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Batch.VerifyEachImmutablePairAndStopOnChangedEvidence` | 8.042 ms | 61.13 µs |
| `Batch.InvalidLateProfileAndCancellationPreventStaging` | 139.72 µs | 2.28 µs |
| `Batch.ReadStoredExifOnceAndRemoveItFromTheNewPair` | 245.89 µs | 3.69 µs |
| `Batch.PropagateSinkFailure` | 81.82 µs | 1.81 µs |
| `Batch.RejectPartialLineBeforeAnyStaging` | 50.12 µs | 1.14 µs |
| `Batch.DuplicateTargetsAndStaleMiddleLabelsFailBeforeStaging` | 65.15 µs | 61.0 ns |
| `Batch.MixedFileAndMemoryJobsShareABoundedPreflightWindow` | 466.56 µs | 10.54 µs |
| `Batch.DuplicateTargetsFailBeforeReadingAnInvalidSource` | 15.39 µs | 581.0 ns |

</details>

### correct

[Benchmark](../../../apps/cleaner/benches/correct.cpp) · [Correctness tests](../../../apps/cleaner/tests/correct.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ReflectStoredPixels/512` | CPU | 136.01 µs | 6.07 µs | 136.00 µs | 1,927,421,393 |
| `ReflectStoredPixels/2048` | CPU | 3.961 ms | 23.62 µs | 3.960 ms | 1,058,922,600 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Correct.RotateThenDoubleBothAxes` | 106.92 µs | 1.90 µs |
| `Correct.AllExifCornersAndRejection` | 224.25 µs | 91.0 ns |

</details>

### duplicates

[Benchmark](../../../apps/cleaner/benches/duplicates.cpp) · [Correctness tests](../../../apps/cleaner/tests/duplicates.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `FindExactPrintPairs/4096` | CPU | 650.05 µs | 37.52 µs | 650.02 µs | 6,301,090 |
| `FindExactPrintPairs/65536` | CPU | 15.815 ms | 388.62 µs | 15.820 ms | 4,143,793 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Duplicates.BandSearchMatchesExhaustiveReference` | 2.964 ms | 2.06 µs |
| `Duplicates.HashCollisionNeedsPixelVerification` | 243.53 µs | 491.0 ns |

</details>

### encode

[Benchmark](../../../apps/cleaner/benches/encode.cpp) · [Correctness tests](../../../apps/cleaner/tests/encode.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `EncodeLosslessFrames/512` | CPU | 6.605 ms | 137.53 µs | 6.605 ms | 39,691,112 |
| `EncodeLosslessFrames/2048` | CPU | 102.232 ms | 5.376 ms | 102.284 ms | 41,027,417 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Encode.FreshPayloadForEachCodec` | 284.26 µs | 12.22 µs |
| `Encode.LossMustBeExplicitAndFormatsCannotDropAlphaSilently` | 49.70 µs | 4.66 µs |

</details>

### keep

[Benchmark](../../../apps/cleaner/benches/keep.cpp) · [Correctness tests](../../../apps/cleaner/tests/keep.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `SelectReviewedDuplicate/4096` | CPU | 3.320 ms | 85.60 µs | 3.320 ms | 1,233,811 |
| `SelectReviewedDuplicate/65536` | CPU | 53.675 ms | 1.572 ms | 53.758 ms | 1,220,972 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Keep.SoleReviewOverridesSharpness` | 30.92 µs | 71.0 ns |
| `Keep.IncompleteAndNearOnlyAreReviewOnly` | 42.83 µs | 391.0 ns |
| `Keep.RejectContradictoryOrUnmeasuredCopies` | 24.71 µs | 220.0 ns |

</details>

### quality

[Benchmark](../../../apps/cleaner/benches/quality.cpp) · [Correctness tests](../../../apps/cleaner/tests/quality.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `MeasureRampExposure/512` | CPU | 1.915 ms | 264.50 µs | 1.915 ms | 136,885,868 |
| `MeasureRampExposure/2048` | CPU | 36.598 ms | 1.192 ms | 36.599 ms | 114,606,226 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Quality.InclusiveCutoffsAndStrictFractions` | 32.25 µs | 992.0 ns |
| `Quality.FlatFieldAndInvalidPolicy` | 61.09 µs | 1.34 µs |

</details>

### quarantine

[Benchmark](../../../apps/cleaner/benches/quarantine.cpp) · [Correctness tests](../../../apps/cleaner/tests/quarantine.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `PreviewQuarantineBatch/1024` | CPU | 684.51 µs | 64.82 µs | 684.37 µs | 1,495,957 |
| `PreviewQuarantineBatch/16384` | CPU | 13.927 ms | 1.169 ms | 13.951 ms | 1,176,392 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Quarantine.RestoreOriginalDocumentAndSampleCorrespondence` | 116.18 µs | 581.0 ns |
| `Quarantine.RejectMissingReviewOrWrongSurvivor` | 110.40 µs | 521.0 ns |

</details>

### spatial

[Benchmark](../../../apps/cleaner/benches/spatial.cpp) · [Correctness tests](../../../apps/cleaner/tests/spatial.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `DetectIsolatedReturns/4096` | CPU | 2.434 ms | 135.97 µs | 3.015 ms | 1,683,008 |
| `DetectIsolatedReturns/65536` | CPU | 49.799 ms | 1.643 ms | 49.797 ms | 1,316,008 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Spatial.RadiusCrossesSignedCellsAndIgnoresCopies` | 38.70 µs | 311.0 ns |
| `Spatial.SignedDepthResidualAndIncompleteReference` | 247.21 µs | 2.65 µs |

</details>

### verify

[Benchmark](../../../apps/cleaner/benches/verify.cpp) · [Correctness tests](../../../apps/cleaner/tests/verify.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `VerifyStagedPng/512` | CPU | 718.06 µs | 28.49 µs | 718.17 µs | 365,073,966 |
| `VerifyStagedPng/2048` | CPU | 14.546 ms | 753.55 µs | 14.549 ms | 288,353,415 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Verify.InspectInteriorVerticesAndMaskRuns` | 364.53 µs | 1.88 µs |
| `Verify.ReopenAndMeasureEvenWhenByteComparisonPasses` | 176.04 µs | 3.47 µs |

</details>

[All reports](../README.md) · [Reproduce locally](../../../benches/README.md)

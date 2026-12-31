# cleaner · workflows

<!-- current:start -->
[Current suite](../README.md#current-suite) · [Measurement method](../README.md#current-method)

## Current run

**9 file pairs · 20 kernel cases · 25 scenarios**. Open a file to see its results. CUDA marks cases taken from the GPU-enabled build.

<details>
<summary>batch.cpp · 4 kernels · 8 scenarios</summary>

[Benchmark](../../../apps/cleaner/benches/batch.cpp) · [Tests](../../../apps/cleaner/tests/batch.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `VerifyPng/32/0` | cpu | 79.876 µs | 1.134 µs | 79.872 µs | 12,819,808.8 |
| `VerifyPng/512/0` | cpu | 14.289 ms | 866.037 µs | 14.425 ms | 18,346,099.3 |
| `VerifyPng/32/1` | cpu | 81.847 µs | 3.456 µs | 81.843 µs | 12,511,190.6 |
| `VerifyPng/512/1` | cpu | 14.710 ms | 975.364 µs | 14.705 ms | 17,820,977.8 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Batch.VerifyEachImmutablePairAndStopOnChangedEvidence` | 9.998 ms | 392.801 µs |
| `Batch.InvalidLateProfileAndCancellationPreventStaging` | 128.071 µs | 8.246 µs |
| `Batch.ReadStoredExifOnceAndRemoveItFromTheNewPair` | 254.601 µs | 36.349 µs |
| `Batch.PropagateSinkFailure` | 84.068 µs | 331.000 ns |
| `Batch.RejectPartialLineBeforeAnyStaging` | 45.947 µs | 2.394 µs |
| `Batch.DuplicateTargetsAndStaleMiddleLabelsFailBeforeStaging` | 62.799 µs | 4.770 µs |
| `Batch.MixedFileAndMemoryJobsShareABoundedPreflightWindow` | 448.898 µs | 1.733 µs |
| `Batch.DuplicateTargetsFailBeforeReadingAnInvalidSource` | 20.489 µs | 391.000 ns |

</details>

<details>
<summary>correct.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/cleaner/benches/correct.cpp) · [Tests](../../../apps/cleaner/tests/correct.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ReflectStoredPixels/512` | cpu | 89.601 µs | 14.888 µs | 90.357 µs | 2,925,688,382.4 |
| `ReflectStoredPixels/2048` | cpu | 2.242 ms | 135.835 µs | 2.242 ms | 1,871,111,967.9 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Correct.RotateThenDoubleBothAxes` | 103.665 µs | 6.271 µs |
| `Correct.AllExifCornersAndRejection` | 249.391 µs | 9.077 µs |

</details>

<details>
<summary>duplicates.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/cleaner/benches/duplicates.cpp) · [Tests](../../../apps/cleaner/tests/duplicates.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `FindExactPrintPairs/4096` | cpu | 423.418 µs | 30.359 µs | 423.418 µs | 9,673,646.6 |
| `FindExactPrintPairs/65536` | cpu | 10.525 ms | 212.565 µs | 10.536 ms | 6,226,718.2 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Duplicates.BandSearchMatchesExhaustiveReference` | 2.852 ms | 88.297 µs |
| `Duplicates.HashCollisionNeedsPixelVerification` | 217.771 µs | 741.000 ns |

</details>

<details>
<summary>encode.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/cleaner/benches/encode.cpp) · [Tests](../../../apps/cleaner/tests/encode.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `EncodeLosslessFrames/512` | cpu | 4.130 ms | 216.422 µs | 4.196 ms | 63,473,438.5 |
| `EncodeLosslessFrames/2048` | cpu | 64.547 ms | 1.068 ms | 64.548 ms | 64,980,842.3 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Encode.FreshPayloadForEachCodec` | 276.492 µs | 13.676 µs |
| `Encode.LossMustBeExplicitAndFormatsCannotDropAlphaSilently` | 55.425 µs | 171.000 ns |

</details>

<details>
<summary>keep.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../apps/cleaner/benches/keep.cpp) · [Tests](../../../apps/cleaner/tests/keep.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `SelectReviewedDuplicate/4096` | cpu | 1.980 ms | 51.736 µs | 1.997 ms | 2,068,578.4 |
| `SelectReviewedDuplicate/65536` | cpu | 31.010 ms | 85.360 µs | 31.011 ms | 2,113,371.3 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Keep.SoleReviewOverridesSharpness` | 35.587 µs | 4.278 µs |
| `Keep.IncompleteAndNearOnlyAreReviewOnly` | 42.881 µs | 5.872 µs |
| `Keep.RejectContradictoryOrUnmeasuredCopies` | 24.767 µs | 2.164 µs |

</details>

<details>
<summary>quality.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/cleaner/benches/quality.cpp) · [Tests](../../../apps/cleaner/tests/quality.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `MeasureRampExposure/512` | cpu | 1.184 ms | 209.653 µs | 1.184 ms | 221,393,999.1 |
| `MeasureRampExposure/2048` | cpu | 21.503 ms | 1.784 ms | 21.726 ms | 195,055,365.4 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Quality.InclusiveCutoffsAndStrictFractions` | 30.457 µs | 1.322 µs |
| `Quality.FlatFieldAndInvalidPolicy` | 54.032 µs | 4.478 µs |

</details>

<details>
<summary>quarantine.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/cleaner/benches/quarantine.cpp) · [Tests](../../../apps/cleaner/tests/quarantine.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `PreviewQuarantineBatch/1024` | cpu | 331.756 µs | 11.012 µs | 331.704 µs | 3,086,603.0 |
| `PreviewQuarantineBatch/16384` | cpu | 8.339 ms | 549.903 µs | 8.420 ms | 1,964,843.8 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Quarantine.RestoreOriginalDocumentAndSampleCorrespondence` | 113.715 µs | 3.677 µs |
| `Quarantine.RejectMissingReviewOrWrongSurvivor` | 122.321 µs | 932.000 ns |

</details>

<details>
<summary>spatial.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/cleaner/benches/spatial.cpp) · [Tests](../../../apps/cleaner/tests/spatial.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `DetectIsolatedReturns/4096` | cpu | 1.652 ms | 53.478 µs | 1.652 ms | 2,479,615.4 |
| `DetectIsolatedReturns/65536` | cpu | 30.945 ms | 1.220 ms | 31.276 ms | 2,117,794.8 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Spatial.RadiusCrossesSignedCellsAndIgnoresCopies` | 39.966 µs | 110.000 ns |
| `Spatial.SignedDepthResidualAndIncompleteReference` | 248.259 µs | 7.144 µs |

</details>

<details>
<summary>verify.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/cleaner/benches/verify.cpp) · [Tests](../../../apps/cleaner/tests/verify.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `VerifyStagedPng/512` | cpu | 521.250 µs | 12.731 µs | 527.033 µs | 502,913,885.5 |
| `VerifyStagedPng/2048` | cpu | 11.047 ms | 192.737 µs | 11.047 ms | 379,679,700.8 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Verify.InspectInteriorVerticesAndMaskRuns` | 396.268 µs | 20.218 µs |
| `Verify.ReopenAndMeasureEvenWhenByteComparisonPasses` | 174.370 µs | 2.946 µs |

</details>

## Earlier measurements
<!-- current:end -->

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

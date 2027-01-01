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
| `VerifyPng/32/0` | cpu | 83.180 µs | 11.532 µs | 83.168 µs | 12,310,722.3 |
| `VerifyPng/512/0` | cpu | 14.368 ms | 843.205 µs | 14.368 ms | 18,245,330.5 |
| `VerifyPng/32/1` | cpu | 72.627 µs | 3.861 µs | 72.622 µs | 14,099,503.8 |
| `VerifyPng/512/1` | cpu | 13.399 ms | 195.748 µs | 13.399 ms | 19,564,839.4 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Batch.VerifyEachImmutablePairAndStopOnChangedEvidence` | 6.092 ms | 177.836 µs |
| `Batch.InvalidLateProfileAndCancellationPreventStaging` | 109.316 µs | 771.000 ns |
| `Batch.ReadStoredExifOnceAndRemoveItFromTheNewPair` | 193.385 µs | 161.000 ns |
| `Batch.PropagateSinkFailure` | 62.127 µs | 571.000 ns |
| `Batch.RejectPartialLineBeforeAnyStaging` | 37.491 µs | 170.000 ns |
| `Batch.DuplicateTargetsAndStaleMiddleLabelsFailBeforeStaging` | 48.131 µs | 121.000 ns |
| `Batch.MixedFileAndMemoryJobsShareABoundedPreflightWindow` | 370.980 µs | 4.198 µs |
| `Batch.DuplicateTargetsFailBeforeReadingAnInvalidSource` | 11.401 µs | 29.000 ns |

</details>

<details>
<summary>correct.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/cleaner/benches/correct.cpp) · [Tests](../../../apps/cleaner/tests/correct.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ReflectStoredPixels/512` | cpu | 73.421 µs | 1.179 µs | 73.414 µs | 3,570,432,934.0 |
| `ReflectStoredPixels/2048` | cpu | 2.161 ms | 90.634 µs | 2.161 ms | 1,940,636,511.8 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Correct.RotateThenDoubleBothAxes` | 71.265 µs | 10.691 µs |
| `Correct.AllExifCornersAndRejection` | 172.906 µs | 1.563 µs |

</details>

<details>
<summary>duplicates.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/cleaner/benches/duplicates.cpp) · [Tests](../../../apps/cleaner/tests/duplicates.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `FindExactPrintPairs/4096` | cpu | 403.012 µs | 4.046 µs | 402.970 µs | 10,163,466.3 |
| `FindExactPrintPairs/65536` | cpu | 9.753 ms | 618.833 µs | 9.753 ms | 6,719,580.0 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Duplicates.BandSearchMatchesExhaustiveReference` | 2.099 ms | 5.210 µs |
| `Duplicates.HashCollisionNeedsPixelVerification` | 169.009 µs | 13.205 µs |

</details>

<details>
<summary>encode.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/cleaner/benches/encode.cpp) · [Tests](../../../apps/cleaner/tests/encode.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `EncodeLosslessFrames/512` | cpu | 3.980 ms | 92.846 µs | 3.979 ms | 65,866,944.3 |
| `EncodeLosslessFrames/2048` | cpu | 61.210 ms | 835.361 µs | 61.223 ms | 68,523,154.5 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Encode.FreshPayloadForEachCodec` | 200.198 µs | 25.208 µs |
| `Encode.LossMustBeExplicitAndFormatsCannotDropAlphaSilently` | 34.986 µs | 241.000 ns |

</details>

<details>
<summary>keep.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../apps/cleaner/benches/keep.cpp) · [Tests](../../../apps/cleaner/tests/keep.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `SelectReviewedDuplicate/4096` | cpu | 1.876 ms | 53.047 µs | 1.876 ms | 2,183,634.8 |
| `SelectReviewedDuplicate/65536` | cpu | 31.189 ms | 1.422 ms | 31.189 ms | 2,101,266.1 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Keep.SoleReviewOverridesSharpness` | 25.738 µs | 2.234 µs |
| `Keep.IncompleteAndNearOnlyAreReviewOnly` | 38.623 µs | 3.377 µs |
| `Keep.RejectContradictoryOrUnmeasuredCopies` | 19.998 µs | 1.443 µs |

</details>

<details>
<summary>quality.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/cleaner/benches/quality.cpp) · [Tests](../../../apps/cleaner/tests/quality.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `MeasureRampExposure/512` | cpu | 1.008 ms | 13.999 µs | 1.008 ms | 260,000,160.0 |
| `MeasureRampExposure/2048` | cpu | 22.540 ms | 825.431 µs | 22.541 ms | 186,082,813.0 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Quality.InclusiveCutoffsAndStrictFractions` | 25.919 µs | 671.000 ns |
| `Quality.FlatFieldAndInvalidPolicy` | 46.999 µs | 140.000 ns |

</details>

<details>
<summary>quarantine.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/cleaner/benches/quarantine.cpp) · [Tests](../../../apps/cleaner/tests/quarantine.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `PreviewQuarantineBatch/1024` | cpu | 324.269 µs | 12.363 µs | 324.264 µs | 3,157,871.0 |
| `PreviewQuarantineBatch/16384` | cpu | 7.444 ms | 135.152 µs | 7.444 ms | 2,200,857.2 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Quarantine.RestoreOriginalDocumentAndSampleCorrespondence` | 105.569 µs | 17.463 µs |
| `Quarantine.RejectMissingReviewOrWrongSurvivor` | 106.411 µs | 10.260 µs |

</details>

<details>
<summary>spatial.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/cleaner/benches/spatial.cpp) · [Tests](../../../apps/cleaner/tests/spatial.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `DetectIsolatedReturns/4096` | cpu | 1.448 ms | 8.467 µs | 1.448 ms | 2,828,980.9 |
| `DetectIsolatedReturns/65536` | cpu | 31.804 ms | 3.106 ms | 31.805 ms | 2,060,600.4 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Spatial.RadiusCrossesSignedCellsAndIgnoresCopies` | 30.938 µs | 109.000 ns |
| `Spatial.SignedDepthResidualAndIncompleteReference` | 182.194 µs | 3.707 µs |

</details>

<details>
<summary>verify.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/cleaner/benches/verify.cpp) · [Tests](../../../apps/cleaner/tests/verify.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `VerifyStagedPng/512` | cpu | 503.807 µs | 38.114 µs | 503.742 µs | 520,325,780.4 |
| `VerifyStagedPng/2048` | cpu | 13.560 ms | 668.361 µs | 13.578 ms | 309,304,554.7 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Verify.InspectInteriorVerticesAndMaskRuns` | 268.457 µs | 2.655 µs |
| `Verify.ReopenAndMeasureEvenWhenByteComparisonPasses` | 124.756 µs | 241.000 ns |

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

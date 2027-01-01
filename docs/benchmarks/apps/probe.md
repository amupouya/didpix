# probe · workflows

<!-- current:start -->
[Current suite](../README.md#current-suite) · [Measurement method](../README.md#current-method)

## Current run

**12 file pairs · 24 kernel cases · 31 scenarios**. Open a file to see its results. CUDA marks cases taken from the GPU-enabled build.

<details>
<summary>affine.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../apps/probe/benches/affine.cpp) · [Tests](../../../apps/probe/tests/affine.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `EstimateChannelScaling/65536` | cpu | 1.295 ms | 67.667 µs | 1.296 ms | 50,593,932.1 |
| `EstimateChannelScaling/1048576` | cpu | 22.342 ms | 2.202 ms | 22.341 ms | 46,933,554.3 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Affine.IdentifyReverseChannelsAndOutputPadding` | 15.910 µs | 261.000 ns |
| `Affine.FlatEvidenceIsInsufficient` | 11.432 µs | 60.000 ns |
| `Affine.NegativeStrideAndNonfiniteSample` | 12.504 µs | 40.000 ns |

</details>

<details>
<summary>capture.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/probe/benches/capture.cpp) · [Tests](../../../apps/probe/tests/capture.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `InspectNpyInput/65536` | cpu | 864.289 µs | 46.940 µs | 865.020 µs | 75,826,497.4 |
| `InspectNpyInput/1048576` | cpu | 15.153 ms | 748.107 µs | 15.155 ms | 69,197,280.0 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Capture.NumericNpyAndWrongCapturePoint` | 33.964 µs | 571.000 ns |
| `Capture.KnownPerChannelQuantization` | 26.219 µs | 380.000 ns |

</details>

<details>
<summary>check.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/probe/benches/check.cpp) · [Tests](../../../apps/probe/tests/check.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `VerifyHeldInput/65536` | cpu | 1.508 ms | 2.479 µs | 1.508 ms | 43,465,044.5 |
| `VerifyHeldInput/1048576` | cpu | 24.947 ms | 2.025 ms | 24.948 ms | 42,031,927.4 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Check.FailDoubleScaleOnHeldInput` | 481.298 µs | 2.105 µs |
| `Check.RejectUnrelatedSourceStaleProfileAndPredictionOnly` | 464.076 µs | 231.000 ns |

</details>

<details>
<summary>diff.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../apps/probe/benches/diff.cpp) · [Tests](../../../apps/probe/tests/diff.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `DiffProbe/1024` | cpu | 21.711 µs | 2.720 µs | 21.710 µs | 47,164,285.6 |
| `DiffProbe/65536` | cpu | 1.444 ms | 97.299 µs | 1.444 ms | 45,371,864.1 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Diff.ExtraScaleIsSupportedOnlyByVaryingSignals` | 18.585 µs | 491.000 ns |
| `Diff.EqualPixelsInDifferentOrders` | 16.982 µs | 190.000 ns |
| `Diff.MixedNumericRepresentationsPreserveTheSameMismatch` | 1.175 ms | 7.324 µs |

</details>

<details>
<summary>export.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/probe/benches/export.cpp) · [Tests](../../../apps/probe/tests/export.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `GenerateOpenCvRecipes/1024` | cpu | 6.238 ms | 486.500 µs | 6.238 ms | 164,158.9 |
| `GenerateOpenCvRecipes/16384` | cpu | 106.218 ms | 7.172 ms | 106.232 ms | 154,249.2 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Export.GuardAmbiguityAndUnsupportedInputs` | 30.317 µs | 10.000 ns |
| `Export.FixedNearestCropEmitsBothBackends` | 47.810 µs | 3.417 µs |

</details>

<details>
<summary>geometry.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/probe/benches/geometry.cpp) · [Tests](../../../apps/probe/tests/geometry.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `RenderLetterbox/512` | cpu | 240.425 µs | 16.768 µs | 240.418 µs | 1,090,337,285.0 |
| `RenderLetterbox/2048` | cpu | 4.783 ms | 237.529 µs | 4.783 ms | 876,970,610.2 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Geometry.OddPaddingAndCentralCropUseActualRoundedExtents` | 16.781 µs | 140.000 ns |
| `Geometry.RenderActualCropAndLimitWorkspace` | 32.531 µs | 852.000 ns |

</details>

<details>
<summary>infer.cpp · 2 kernels · 5 scenarios</summary>

[Benchmark](../../../apps/probe/benches/infer.cpp) · [Tests](../../../apps/probe/tests/infer.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `RecoverPreprocessing/224` | cpu | 4.399 ms | 323.031 µs | 4.399 ms | 11,405,699.8 |
| `RecoverPreprocessing/640` | cpu | 38.082 ms | 1.651 ms | 38.084 ms | 10,755,597.8 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Infer.DistinguishSixSpatialAndChannelCombinations` | 7.923 ms | 215.507 µs |
| `Infer.GrayRequestsColorAndSquareResizeNeedsDifferentAspect` | 335.714 µs | 24.346 µs |
| `Infer.OutOfFamilyEvidenceDoesNotForceBestGuess` | 465.759 µs | 5.981 µs |
| `Infer.UnscaledViewsKeepEveryEquivalentHypothesisWithoutScratch` | 154.943 µs | 291.000 ns |
| `Infer.SinglePlaneAndMissingColorInformation` | 24.105 µs | 3.586 µs |

</details>

<details>
<summary>layout.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/probe/benches/layout.cpp) · [Tests](../../../apps/probe/tests/layout.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `SelectBatchImages/4096` | cpu | 1.758 ms | 162.456 µs | 1.758 ms | 2,330,493.2 |
| `SelectBatchImages/65536` | cpu | 24.022 ms | 326.443 µs | 24.021 ms | 2,728,169.1 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Layout.TwoCompatibleOrdersStayAmbiguous` | 16.311 µs | 241.000 ns |
| `Layout.SelectSecondNchwSampleWithoutPacking` | 10.921 µs | 421.000 ns |

</details>

<details>
<summary>profile.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../apps/probe/benches/profile.cpp) · [Tests](../../../apps/probe/tests/profile.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `RestoreCalibrationProfile/65536` | cpu | 2.246 ms | 186.423 µs | 2.246 ms | 29,180,365.7 |
| `RestoreCalibrationProfile/1048576` | cpu | 32.404 ms | 881.197 µs | 32.403 ms | 32,359,401.9 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Profile.ArchivePinsSourceReferenceAndTolerance` | 631.933 µs | 2.866 µs |
| `Profile.BfloatBitsAndNonfiniteBaseline` | 468.895 µs | 1.393 µs |
| `Profile.UnknownArchiveRevisionIsRejected` | 549.848 µs | 6.402 µs |

</details>

<details>
<summary>report.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/probe/benches/report.cpp) · [Tests](../../../apps/probe/tests/report.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `DiagnoseAmbiguousChannels/224` | cpu | 2.849 ms | 93.105 µs | 2.849 ms | 17,613,851.3 |
| `DiagnoseAmbiguousChannels/640` | cpu | 22.869 ms | 1.007 ms | 22.870 ms | 17,910,564.7 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Report.AmbiguousSignalsDoNotPublishAUniqueEstimate` | 102.223 µs | 301.000 ns |
| `Report.UnknownOutputAndMissingCheckAreExplicit` | 59.372 µs | 741.000 ns |

</details>

<details>
<summary>spatial.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../apps/probe/benches/spatial.cpp) · [Tests](../../../apps/probe/tests/spatial.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `InferDepthUnits/65536` | cpu | 348.887 µs | 7.809 µs | 349.170 µs | 187,842,794.4 |
| `InferDepthUnits/1048576` | cpu | 5.126 ms | 429.240 µs | 5.126 ms | 204,542,414.4 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Spatial.DepthAndHalfPixelEvidence` | 15.269 µs | 30.000 ns |
| `Spatial.VoxelAxesAndIndexBase` | 13.356 µs | 39.000 ns |
| `Spatial.PointAliasesRemainVisible` | 31.890 µs | 741.000 ns |

</details>

<details>
<summary>target.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/probe/benches/target.cpp) · [Tests](../../../apps/probe/tests/target.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `MakeCalibrationImage/512` | cpu | 4.702 ms | 119.081 µs | 4.705 ms | 55,753,886.5 |
| `MakeCalibrationImage/2048` | cpu | 76.247 ms | 4.551 ms | 76.261 ms | 55,009,159.3 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Target.KnownSignals` | 31.369 µs | 1.613 µs |
| `Target.RejectSmallAndOversizedTargets` | 14.317 µs | 831.000 ns |

</details>

## Earlier measurements
<!-- current:end -->

[All reports](../README.md) · [Method](../README.md#method) · [Tutorial](../../tutor/workflows.md) · [Component](../../../apps/probe)

**12 file pairs · 24 Release cases · 31 Debug scenarios**

Calibration targets, tensor layout and preprocessing hypotheses. The measurements operate on probes and captures supplied to the library.

## Measurements

[affine](#affine) · [capture](#capture) · [check](#check) · [diff](#diff) · [export](#export) · [geometry](#geometry) · [infer](#infer) · [layout](#layout) · [profile](#profile) · [report](#report) · [spatial](#spatial) · [target](#target)

Median and MAD use the indicated clock. Wall is the median elapsed time.
Units/s counts the work units defined in each source. Open a scenario table
for full test times including fixtures and assertions.

### affine

[Benchmark](../../../apps/probe/benches/affine.cpp) · [Correctness tests](../../../apps/probe/tests/affine.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `EstimateChannelScaling/65536` | CPU | 1.226 ms | 38.10 µs | 1.228 ms | 53,470,438 |
| `EstimateChannelScaling/1048576` | CPU | 20.562 ms | 759.78 µs | 20.563 ms | 50,995,503 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Affine.IdentifyReverseChannelsAndOutputPadding` | 24.43 µs | 301.0 ns |
| `Affine.FlatEvidenceIsInsufficient` | 14.39 µs | 1.03 µs |
| `Affine.NegativeStrideAndNonfiniteSample` | 15.00 µs | 230.0 ns |

</details>

### capture

[Benchmark](../../../apps/probe/benches/capture.cpp) · [Correctness tests](../../../apps/probe/tests/capture.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `InspectNpyInput/65536` | CPU | 849.37 µs | 11.90 µs | 849.35 µs | 77,158,321 |
| `InspectNpyInput/1048576` | CPU | 14.155 ms | 159.25 µs | 14.155 ms | 74,076,868 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Capture.NumericNpyAndWrongCapturePoint` | 57.97 µs | 9.61 µs |
| `Capture.KnownPerChannelQuantization` | 45.27 µs | 7.43 µs |

</details>

### check

[Benchmark](../../../apps/probe/benches/check.cpp) · [Correctness tests](../../../apps/probe/tests/check.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `VerifyHeldInput/65536` | CPU | 1.424 ms | 75.83 µs | 1.424 ms | 46,036,683 |
| `VerifyHeldInput/1048576` | CPU | 24.159 ms | 1.480 ms | 24.583 ms | 43,403,863 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Check.FailDoubleScaleOnHeldInput` | 606.25 µs | 22.01 µs |
| `Check.RejectUnrelatedSourceStaleProfileAndPredictionOnly` | 588.85 µs | 29.48 µs |

</details>

### diff

[Benchmark](../../../apps/probe/benches/diff.cpp) · [Correctness tests](../../../apps/probe/tests/diff.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `DiffProbe/1024` | CPU | 22.63 µs | 1.31 µs | 22.62 µs | 45,257,541 |
| `DiffProbe/65536` | CPU | 1.489 ms | 77.85 µs | 1.496 ms | 44,022,388 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Diff.ExtraScaleIsSupportedOnlyByVaryingSignals` | 22.58 µs | 3.52 µs |
| `Diff.EqualPixelsInDifferentOrders` | 20.04 µs | 30.0 ns |
| `Diff.MixedNumericRepresentationsPreserveTheSameMismatch` | 1.458 ms | 14.53 µs |

</details>

### export

[Benchmark](../../../apps/probe/benches/export.cpp) · [Correctness tests](../../../apps/probe/tests/export.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `GenerateOpenCvRecipes/1024` | CPU | 6.893 ms | 322.48 µs | 6.892 ms | 148,564 |
| `GenerateOpenCvRecipes/16384` | CPU | 101.278 ms | 8.886 ms | 101.282 ms | 161,773 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Export.GuardAmbiguityAndUnsupportedInputs` | 37.90 µs | 2.72 µs |
| `Export.FixedNearestCropEmitsBothBackends` | 52.90 µs | 1.78 µs |

</details>

### geometry

[Benchmark](../../../apps/probe/benches/geometry.cpp) · [Correctness tests](../../../apps/probe/tests/geometry.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `RenderLetterbox/512` | CPU | 307.51 µs | 55.94 µs | 307.52 µs | 852,477,191 |
| `RenderLetterbox/2048` | CPU | 5.741 ms | 789.65 µs | 5.741 ms | 730,623,888 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Geometry.OddPaddingAndCentralCropUseActualRoundedExtents` | 26.60 µs | 712.0 ns |
| `Geometry.RenderActualCropAndLimitWorkspace` | 47.61 µs | 1.10 µs |

</details>

### infer

[Benchmark](../../../apps/probe/benches/infer.cpp) · [Correctness tests](../../../apps/probe/tests/infer.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `RecoverPreprocessing/224` | CPU | 4.586 ms | 251.09 µs | 4.586 ms | 10,940,922 |
| `RecoverPreprocessing/640` | CPU | 37.730 ms | 1.529 ms | 37.729 ms | 10,856,223 |

<details>
<summary>Debug scenarios (5)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Infer.DistinguishSixSpatialAndChannelCombinations` | 10.075 ms | 182.50 µs |
| `Infer.GrayRequestsColorAndSquareResizeNeedsDifferentAspect` | 490.34 µs | 33.70 µs |
| `Infer.OutOfFamilyEvidenceDoesNotForceBestGuess` | 582.85 µs | 14.09 µs |
| `Infer.UnscaledViewsKeepEveryEquivalentHypothesisWithoutScratch` | 205.26 µs | 2.54 µs |
| `Infer.SinglePlaneAndMissingColorInformation` | 23.70 µs | 1.18 µs |

</details>

### layout

[Benchmark](../../../apps/probe/benches/layout.cpp) · [Correctness tests](../../../apps/probe/tests/layout.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `SelectBatchImages/4096` | CPU | 1.605 ms | 71.16 µs | 1.605 ms | 2,551,441 |
| `SelectBatchImages/65536` | CPU | 26.051 ms | 2.566 ms | 26.052 ms | 2,515,675 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Layout.TwoCompatibleOrdersStayAmbiguous` | 25.00 µs | 1.72 µs |
| `Layout.SelectSecondNchwSampleWithoutPacking` | 16.08 µs | 451.0 ns |

</details>

### profile

[Benchmark](../../../apps/probe/benches/profile.cpp) · [Correctness tests](../../../apps/probe/tests/profile.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `RestoreCalibrationProfile/65536` | CPU | 2.307 ms | 28.02 µs | 2.317 ms | 28,409,466 |
| `RestoreCalibrationProfile/1048576` | CPU | 35.045 ms | 2.614 ms | 35.045 ms | 29,920,746 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Profile.ArchivePinsSourceReferenceAndTolerance` | 908.13 µs | 69.05 µs |
| `Profile.BfloatBitsAndNonfiniteBaseline` | 666.99 µs | 33.48 µs |
| `Profile.UnknownArchiveRevisionIsRejected` | 828.18 µs | 98.35 µs |

</details>

### report

[Benchmark](../../../apps/probe/benches/report.cpp) · [Correctness tests](../../../apps/probe/tests/report.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `DiagnoseAmbiguousChannels/224` | CPU | 3.104 ms | 215.16 µs | 3.108 ms | 16,163,485 |
| `DiagnoseAmbiguousChannels/640` | CPU | 23.262 ms | 1.139 ms | 23.271 ms | 17,608,228 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Report.AmbiguousSignalsDoNotPublishAUniqueEstimate` | 132.92 µs | 2.23 µs |
| `Report.UnknownOutputAndMissingCheckAreExplicit` | 80.81 µs | 1.07 µs |

</details>

### spatial

[Benchmark](../../../apps/probe/benches/spatial.cpp) · [Correctness tests](../../../apps/probe/tests/spatial.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `InferDepthUnits/65536` | CPU | 248.75 µs | 19.51 µs | 248.71 µs | 263,456,307 |
| `InferDepthUnits/1048576` | CPU | 5.973 ms | 75.11 µs | 6.021 ms | 175,548,754 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Spatial.DepthAndHalfPixelEvidence` | 21.18 µs | 1.87 µs |
| `Spatial.VoxelAxesAndIndexBase` | 17.09 µs | 771.0 ns |
| `Spatial.PointAliasesRemainVisible` | 48.23 µs | 821.0 ns |

</details>

### target

[Benchmark](../../../apps/probe/benches/target.cpp) · [Correctness tests](../../../apps/probe/tests/target.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `MakeCalibrationImage/512` | CPU | 4.975 ms | 406.33 µs | 4.975 ms | 52,691,308 |
| `MakeCalibrationImage/2048` | CPU | 73.560 ms | 143.58 µs | 73.577 ms | 57,018,649 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Target.KnownSignals` | 41.56 µs | 4.06 µs |
| `Target.RejectSmallAndOversizedTargets` | 20.22 µs | 2.56 µs |

</details>

[All reports](../README.md) · [Reproduce locally](../../../benches/README.md)

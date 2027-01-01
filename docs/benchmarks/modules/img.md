# img · modules

<!-- current:start -->
[Current suite](../README.md#current-suite) · [Measurement method](../README.md#current-method)

## Current run

**12 file pairs · 30 kernel cases · 37 scenarios**. Open a file to see its results. CUDA marks cases taken from the GPU-enabled build.

<details>
<summary>blend.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../modules/img/benches/blend.cpp) · [Tests](../../../modules/img/tests/blend.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `CompositeOpacity/512` | cpu | 869.532 µs | 109.827 µs | 869.498 µs | 301,477,141.2 |
| `CompositeOpacity/2048` | cpu | 13.449 ms | 1.010 ms | 13.450 ms | 311,868,185.5 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Blend.OverAndDifference` | 16.862 µs | 251.000 ns |
| `Blend.SparseAndDensePreserveGaps` | 24.366 µs | 521.000 ns |

</details>

<details>
<summary>color.cpp · 2 kernels · 5 scenarios</summary>

[Benchmark](../../../modules/img/benches/color.cpp) · [Tests](../../../modules/img/tests/color.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `GrayscaleRed/512` | cpu | 183.772 µs | 17.235 µs | 183.750 µs | 1,426,464,080.0 |
| `GrayscaleRed/2048` | cpu | 2.973 ms | 157.836 µs | 2.972 ms | 1,411,009,056.0 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Color.PrimaryWeightsAndAlpha` | 11.271 µs | 160.000 ns |
| `Color.AllPairsAndKnownHue` | 251.845 µs | 230.000 ns |
| `Color.RejectsUnsupportedDepth` | 13.074 µs | 810.000 ns |
| `Color.DerivedSpaceAcrossPartialTiles` | 734.386 µs | 3.406 µs |
| `Color.HighDepthAndFloatAlpha` | 11.813 µs | 181.000 ns |

</details>

<details>
<summary>edge.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../modules/img/benches/edge.cpp) · [Tests](../../../modules/img/tests/edge.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `SobelRamp/512` | cpu | 233.905 µs | 37.910 µs | 233.901 µs | 1,120,728,576.9 |
| `SobelRamp/2048` | cpu | 4.997 ms | 261.814 µs | 4.996 ms | 839,440,265.6 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Edge.SignedRampAndImpulse` | 20.068 µs | 932.000 ns |
| `Edge.VerticalStep` | 46.267 µs | 951.000 ns |

</details>

<details>
<summary>filter.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../modules/img/benches/filter.cpp) · [Tests](../../../modules/img/tests/filter.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `GaussianRamp/512` | cpu | 141.026 µs | 5.674 µs | 141.013 µs | 1,858,828,973.4 |
| `GaussianRamp/2048` | cpu | 2.146 ms | 42.332 µs | 2.148 ms | 1,954,913,212.8 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Filter.KnownImpulseResponse` | 15.960 µs | 531.000 ns |
| `Filter.AsymmetricKernelAndValidation` | 22.693 µs | 120.000 ns |

</details>

<details>
<summary>hash.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../modules/img/benches/hash.cpp) · [Tests](../../../modules/img/tests/hash.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `HashConstantFrames/512` | cpu | 694.441 µs | 27.413 µs | 694.399 µs | 377,489,005.9 |
| `HashConstantFrames/2048` | cpu | 12.219 ms | 139.131 µs | 12.219 ms | 343,251,216.0 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Hash.KnownBitOrder` | 13.676 µs | 200.000 ns |
| `Hash.ConstantAndHorizontalFrequency` | 61.375 µs | 4.968 µs |
| `Hash.ExplicitGrayOnly` | 10.861 µs | 712.000 ns |

</details>

<details>
<summary>hist.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../modules/img/benches/hist.cpp) · [Tests](../../../modules/img/tests/hist.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `GrayHistogram/1024` | cpu | 2.017 µs | 13.956 ns | 2.017 µs | 507,590,195.9 |
| `GrayHistogram/65536` | cpu | 124.126 µs | 1.715 µs | 124.116 µs | 527,977,538.6 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Hist.CountsAndStrictBoundary` | 50.025 µs | 4.377 µs |
| `Hist.KnownCdfAndLocalMean` | 32.502 µs | 111.000 ns |
| `Hist.CountBeyondFloatPrecision` | 174.378 ms | 8.827 ms |

</details>

<details>
<summary>morph.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../modules/img/benches/morph.cpp) · [Tests](../../../modules/img/tests/morph.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `DilateRamp/512` | cpu | 52.307 µs | 2.642 µs | 52.306 µs | 5,011,637,463.4 |
| `DilateRamp/2048` | cpu | 1.389 ms | 132.309 µs | 1.389 ms | 3,019,582,772.8 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Morph.PointAndHole` | 34.085 µs | 602.000 ns |
| `Morph.InvalidElements` | 13.746 µs | 822.000 ns |

</details>

<details>
<summary>prep.cpp · 8 kernels · 6 scenarios</summary>

[Benchmark](../../../modules/img/benches/prep.cpp) · [Tests](../../../modules/img/tests/prep.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `PackInt8<false, Axes::hwc>/1` | cpu | 4.445 ms | 233.745 µs | 4.445 ms | 110,582,500.3 |
| `PackInt8<false, Axes::hwc>/8` | cpu | 32.549 ms | 849.546 µs | 32.567 ms | 120,808,355.7 |
| `PackInt8<true, Axes::hwc>/1` | cpu | 816.628 µs | 69.444 µs | 816.610 µs | 601,889,616.8 |
| `PackInt8<true, Axes::hwc>/8` | cpu | 6.411 ms | 186.354 µs | 6.411 ms | 613,320,332.6 |
| `PackInt8<false, Axes::chw>/1` | cpu | 4.159 ms | 389.517 µs | 4.159 ms | 118,187,626.2 |
| `PackInt8<false, Axes::chw>/8` | cpu | 31.716 ms | 2.077 ms | 31.732 ms | 123,979,676.5 |
| `PackInt8<true, Axes::chw>/1` | cpu | 850.043 µs | 165.071 µs | 850.081 µs | 578,229,878.0 |
| `PackInt8<true, Axes::chw>/8` | cpu | 6.125 ms | 724.138 µs | 6.125 ms | 642,032,755.4 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Prep.FusedBatchAndChannelOrder` | 24.686 µs | 580.000 ns |
| `Prep.CalibrationHasKnownSpatialSignals` | 12.072 µs | 51.000 ns |
| `Prep.RawSixteenBitAndFloat` | 11.792 µs | 30.000 ns |
| `Prep.StreamedQuantizationUsesLogicalAxesAndReusedPixels` | 58.380 µs | 160.000 ns |
| `Prep.EncodedStorageAndPreflight` | 49.313 µs | 40.000 ns |
| `Prep.ByteTableMatchesEveryCodeAcrossRepeatedChannelsAndPadding` | 178.838 µs | 462.000 ns |

</details>

<details>
<summary>quality.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../modules/img/benches/quality.cpp) · [Tests](../../../modules/img/tests/quality.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `MeasureExposure/512` | cpu | 118.967 µs | 18.105 µs | 118.961 µs | 2,203,501,940.1 |
| `MeasureExposure/2048` | cpu | 8.963 ms | 461.739 µs | 9.147 ms | 467,971,935.5 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Quality.ExactExposureAndPSNR` | 36.369 µs | 7.253 µs |
| `Quality.ImpulseAcrossBothTileSeams` | 1.464 ms | 122.752 µs |

</details>

<details>
<summary>tone.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../modules/img/benches/tone.cpp) · [Tests](../../../modules/img/tests/tone.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `InvertLuma/512` | cpu | 115.871 µs | 10.223 µs | 115.858 µs | 2,262,387,432.8 |
| `InvertLuma/2048` | cpu | 1.993 ms | 200.738 µs | 1.993 ms | 2,104,445,892.5 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Tone.TransferAndAlpha` | 54.262 µs | 100.000 ns |
| `Tone.GrayFromRedAndBadCurves` | 13.847 µs | 11.000 ns |

</details>

<details>
<summary>view.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../modules/img/benches/view.cpp) · [Tests](../../../modules/img/tests/view.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `BorrowCrops/4096` | cpu | 49.910 µs | 3.019 µs | 49.906 µs | 82,067,905.7 |
| `BorrowCrops/65536` | cpu | 863.844 µs | 65.248 µs | 863.779 µs | 75,865,591.6 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `View.PaddedCropBorrowsExactBytes` | 16.401 µs | 752.000 ns |
| `View.RejectsInvalidStorageAndFormats` | 35.818 µs | 60.000 ns |
| `View.FrameAndShapeContract` | 365.580 µs | 86.193 µs |

</details>

<details>
<summary>warp.cpp · 2 kernels · 5 scenarios</summary>

[Benchmark](../../../modules/img/benches/warp.cpp) · [Tests](../../../modules/img/tests/warp.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ReflectFrame/512` | cpu | 65.699 µs | 2.428 µs | 65.733 µs | 3,990,096,787.9 |
| `ReflectFrame/2048` | cpu | 2.188 ms | 43.199 µs | 2.187 ms | 1,917,332,458.8 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Warp.AllOrientationsAndLabels` | 43.252 µs | 171.000 ns |
| `Warp.LetterboxOddAndPad` | 17.913 µs | 349.000 ns |
| `Warp.PixelCentersAndPerspective` | 52.439 µs | 491.000 ns |
| `Warp.AverageAndCrop` | 11.702 µs | 120.000 ns |
| `Warp.RejectsOversizedFixedPointSamplingBeforeWrites` | 17.053 µs | 169.000 ns |

</details>

## Earlier measurements
<!-- current:end -->

[All reports](../README.md) · [Method](../README.md#method) · [Tutorial](../../tutor/images.md) · [Component](../../../modules/img)

**12 file pairs · 30 Release cases · 37 Debug scenarios**

Image transforms, filters, quality metrics and input packing. Check the layout and channel order before comparing preprocessing paths.

### Eight 320 × 512 images

Two paths produce the same signed HWC codes from preallocated buffers.
The staged path materializes normalized floats. Direct packing computes
codes without that intermediate tensor.

```text
Direct               █████                        6.407 ms
Staged               ████████████████████████    33.789 ms
```

## Measurements

[blend](#blend) · [color](#color) · [edge](#edge) · [filter](#filter) · [hash](#hash) · [hist](#hist) · [morph](#morph) · [prep](#prep) · [quality](#quality) · [tone](#tone) · [view](#view) · [warp](#warp)

Median and MAD use the indicated clock. Wall is the median elapsed time.
Units/s counts the work units defined in each source. Open a scenario table
for full test times including fixtures and assertions.

### blend

[Benchmark](../../../modules/img/benches/blend.cpp) · [Correctness tests](../../../modules/img/tests/blend.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `CompositeOpacity/512` | CPU | 787.82 µs | 18.69 µs | 787.84 µs | 332,747,706 |
| `CompositeOpacity/2048` | CPU | 12.908 ms | 583.37 µs | 12.924 ms | 324,940,422 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Blend.OverAndDifference` | 21.93 µs | 2.33 µs |
| `Blend.SparseAndDensePreserveGaps` | 27.88 µs | 1.76 µs |

</details>

### color

[Benchmark](../../../modules/img/benches/color.cpp) · [Correctness tests](../../../modules/img/tests/color.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `GrayscaleRed/512` | CPU | 175.53 µs | 2.21 µs | 175.51 µs | 1,493,474,282 |
| `GrayscaleRed/2048` | CPU | 2.968 ms | 174.65 µs | 2.968 ms | 1,413,016,270 |

<details>
<summary>Debug scenarios (5)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Color.PrimaryWeightsAndAlpha` | 15.43 µs | 1.39 µs |
| `Color.AllPairsAndKnownHue` | 315.31 µs | 7.13 µs |
| `Color.RejectsUnsupportedDepth` | 24.76 µs | 1.81 µs |
| `Color.DerivedSpaceAcrossPartialTiles` | 1.076 ms | 111.35 µs |
| `Color.HighDepthAndFloatAlpha` | 23.39 µs | 4.98 µs |

</details>

### edge

[Benchmark](../../../modules/img/benches/edge.cpp) · [Correctness tests](../../../modules/img/tests/edge.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `SobelRamp/512` | CPU | 237.31 µs | 19.97 µs | 237.29 µs | 1,104,650,872 |
| `SobelRamp/2048` | CPU | 4.634 ms | 82.24 µs | 4.634 ms | 905,071,811 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Edge.SignedRampAndImpulse` | 27.96 µs | 2.64 µs |
| `Edge.VerticalStep` | 66.61 µs | 3.41 µs |

</details>

### filter

[Benchmark](../../../modules/img/benches/filter.cpp) · [Correctness tests](../../../modules/img/tests/filter.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `GaussianRamp/512` | CPU | 149.41 µs | 24.64 µs | 149.39 µs | 1,754,586,399 |
| `GaussianRamp/2048` | CPU | 2.319 ms | 360.89 µs | 2.319 ms | 1,808,404,721 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Filter.KnownImpulseResponse` | 19.97 µs | 160.0 ns |
| `Filter.AsymmetricKernelAndValidation` | 30.45 µs | 1.54 µs |

</details>

### hash

[Benchmark](../../../modules/img/benches/hash.cpp) · [Correctness tests](../../../modules/img/tests/hash.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `HashConstantFrames/512` | CPU | 674.79 µs | 34.93 µs | 675.26 µs | 388,479,818 |
| `HashConstantFrames/2048` | CPU | 12.084 ms | 227.99 µs | 12.084 ms | 347,106,665 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Hash.KnownBitOrder` | 11.06 µs | 461.0 ns |
| `Hash.ConstantAndHorizontalFrequency` | 50.06 µs | 91.0 ns |
| `Hash.ExplicitGrayOnly` | 9.48 µs | 250.0 ns |

</details>

### hist

[Benchmark](../../../modules/img/benches/hist.cpp) · [Correctness tests](../../../modules/img/tests/hist.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `GrayHistogram/1024` | CPU | 2.08 µs | 144.4 ns | 2.08 µs | 493,155,143 |
| `GrayHistogram/65536` | CPU | 122.11 µs | 1.73 µs | 122.10 µs | 536,715,382 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Hist.CountsAndStrictBoundary` | 50.17 µs | 1.80 µs |
| `Hist.KnownCdfAndLocalMean` | 38.72 µs | 1.71 µs |
| `Hist.CountBeyondFloatPrecision` | 222.957 ms | 1.480 ms |

</details>

### morph

[Benchmark](../../../modules/img/benches/morph.cpp) · [Correctness tests](../../../modules/img/tests/morph.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `DilateRamp/512` | CPU | 49.26 µs | 3.60 µs | 49.26 µs | 5,321,181,005 |
| `DilateRamp/2048` | CPU | 1.345 ms | 85.79 µs | 1.345 ms | 3,119,224,073 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Morph.PointAndHole` | 46.54 µs | 2.15 µs |
| `Morph.InvalidElements` | 17.53 µs | 170.0 ns |

</details>

### prep

[Benchmark](../../../modules/img/benches/prep.cpp) · [Correctness tests](../../../modules/img/tests/prep.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `PackInt8<false, Axes::hwc>/1` | CPU | 3.956 ms | 299.62 µs | 3.955 ms | 124,253,883 |
| `PackInt8<false, Axes::hwc>/8` | CPU | 33.789 ms | 2.169 ms | 33.811 ms | 116,373,300 |
| `PackInt8<true, Axes::hwc>/1` | CPU | 574.68 µs | 19.36 µs | 574.67 µs | 855,293,328 |
| `PackInt8<true, Axes::hwc>/8` | CPU | 6.407 ms | 177.42 µs | 6.406 ms | 613,767,915 |
| `PackInt8<false, Axes::chw>/1` | CPU | 3.713 ms | 269.99 µs | 3.717 ms | 132,360,788 |
| `PackInt8<false, Axes::chw>/8` | CPU | 30.067 ms | 557.85 µs | 30.067 ms | 130,781,769 |
| `PackInt8<true, Axes::chw>/1` | CPU | 635.82 µs | 31.37 µs | 635.79 µs | 773,049,346 |
| `PackInt8<true, Axes::chw>/8` | CPU | 6.673 ms | 169.89 µs | 6.674 ms | 589,285,864 |

<details>
<summary>Debug scenarios (6)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Prep.FusedBatchAndChannelOrder` | 56.78 µs | 5.26 µs |
| `Prep.CalibrationHasKnownSpatialSignals` | 27.76 µs | 2.38 µs |
| `Prep.RawSixteenBitAndFloat` | 21.01 µs | 2.54 µs |
| `Prep.StreamedQuantizationUsesLogicalAxesAndReusedPixels` | 114.64 µs | 1.37 µs |
| `Prep.EncodedStorageAndPreflight` | 90.81 µs | 8.15 µs |
| `Prep.ByteTableMatchesEveryCodeAcrossRepeatedChannelsAndPadding` | 375.22 µs | 8.77 µs |

</details>

### quality

[Benchmark](../../../modules/img/benches/quality.cpp) · [Correctness tests](../../../modules/img/tests/quality.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `MeasureExposure/512` | CPU | 98.46 µs | 5.97 µs | 98.45 µs | 2,662,309,424 |
| `MeasureExposure/2048` | CPU | 8.845 ms | 272.12 µs | 8.845 ms | 474,200,646 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Quality.ExactExposureAndPSNR` | 27.52 µs | 842.0 ns |
| `Quality.ImpulseAcrossBothTileSeams` | 1.273 ms | 5.17 µs |

</details>

### tone

[Benchmark](../../../modules/img/benches/tone.cpp) · [Correctness tests](../../../modules/img/tests/tone.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `InvertLuma/512` | CPU | 121.06 µs | 10.33 µs | 121.05 µs | 2,165,445,131 |
| `InvertLuma/2048` | CPU | 2.087 ms | 34.58 µs | 2.086 ms | 2,009,391,331 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Tone.TransferAndAlpha` | 66.62 µs | 250.0 ns |
| `Tone.GrayFromRedAndBadCurves` | 16.53 µs | 211.0 ns |

</details>

### view

[Benchmark](../../../modules/img/benches/view.cpp) · [Correctness tests](../../../modules/img/tests/view.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `BorrowCrops/4096` | CPU | 53.90 µs | 1.53 µs | 53.90 µs | 75,991,606 |
| `BorrowCrops/65536` | CPU | 851.98 µs | 83.54 µs | 851.92 µs | 76,921,794 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `View.PaddedCropBorrowsExactBytes` | 21.98 µs | 4.78 µs |
| `View.RejectsInvalidStorageAndFormats` | 46.29 µs | 1.77 µs |
| `View.FrameAndShapeContract` | 285.69 µs | 16.07 µs |

</details>

### warp

[Benchmark](../../../modules/img/benches/warp.cpp) · [Correctness tests](../../../modules/img/tests/warp.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ReflectFrame/512` | CPU | 69.92 µs | 7.71 µs | 69.91 µs | 3,749,186,909 |
| `ReflectFrame/2048` | CPU | 1.927 ms | 120.59 µs | 1.927 ms | 2,176,421,252 |

<details>
<summary>Debug scenarios (5)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Warp.AllOrientationsAndLabels` | 61.50 µs | 1.26 µs |
| `Warp.LetterboxOddAndPad` | 28.20 µs | 4.95 µs |
| `Warp.PixelCentersAndPerspective` | 73.58 µs | 822.0 ns |
| `Warp.AverageAndCrop` | 21.37 µs | 2.33 µs |
| `Warp.RejectsOversizedFixedPointSamplingBeforeWrites` | 30.57 µs | 8.24 µs |

</details>

[All reports](../README.md) · [Reproduce locally](../../../benches/README.md)

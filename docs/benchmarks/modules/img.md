# img · modules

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

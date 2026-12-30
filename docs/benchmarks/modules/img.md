# img · modules

[All reports](../README.md) · [Method](../README.md#method) · [Tutorial](../../tutor/images.md) · [Component](../../../modules/img)

**12 file pairs · 30 Release cases · 37 Debug scenarios**

Image transforms, filters, quality metrics and input packing. Check the layout and channel order before comparing preprocessing paths.

### Eight 320 × 512 images

Two paths produce the same signed HWC codes from preallocated buffers.
The staged path materializes normalized floats. Direct packing computes
codes without that intermediate tensor.

```text
Direct               ███                          8.102 ms
Staged               ████████████████████████    58.802 ms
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
| `CompositeOpacity/512` | CPU | 1.143 ms | 46.74 µs | 1.143 ms | 229,402,863 |
| `CompositeOpacity/2048` | CPU | 18.990 ms | 1.121 ms | 18.990 ms | 220,867,914 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Blend.OverAndDifference` | 20.88 µs | 440.0 ns |
| `Blend.SparseAndDensePreserveGaps` | 29.34 µs | 702.0 ns |

</details>

### color

[Benchmark](../../../modules/img/benches/color.cpp) · [Correctness tests](../../../modules/img/tests/color.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `GrayscaleRed/512` | CPU | 259.54 µs | 3.78 µs | 259.52 µs | 1,010,042,425 |
| `GrayscaleRed/2048` | CPU | 4.171 ms | 92.08 µs | 4.171 ms | 1,005,605,533 |

<details>
<summary>Debug scenarios (5)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Color.PrimaryWeightsAndAlpha` | 13.65 µs | 361.0 ns |
| `Color.AllPairsAndKnownHue` | 305.93 µs | 6.38 µs |
| `Color.RejectsUnsupportedDepth` | 16.69 µs | 641.0 ns |
| `Color.DerivedSpaceAcrossPartialTiles` | 1.017 ms | 14.34 µs |
| `Color.HighDepthAndFloatAlpha` | 13.96 µs | 401.0 ns |

</details>

### edge

[Benchmark](../../../modules/img/benches/edge.cpp) · [Correctness tests](../../../modules/img/tests/edge.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `SobelRamp/512` | CPU | 394.67 µs | 35.82 µs | 394.64 µs | 664,203,957 |
| `SobelRamp/2048` | CPU | 5.974 ms | 246.92 µs | 5.974 ms | 702,059,969 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Edge.SignedRampAndImpulse` | 25.29 µs | 931.0 ns |
| `Edge.VerticalStep` | 63.34 µs | 1.97 µs |

</details>

### filter

[Benchmark](../../../modules/img/benches/filter.cpp) · [Correctness tests](../../../modules/img/tests/filter.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `GaussianRamp/512` | CPU | 215.40 µs | 1.07 µs | 215.38 µs | 1,217,013,003 |
| `GaussianRamp/2048` | CPU | 3.046 ms | 15.61 µs | 3.046 ms | 1,377,179,377 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Filter.KnownImpulseResponse` | 18.66 µs | 411.0 ns |
| `Filter.AsymmetricKernelAndValidation` | 27.48 µs | 79.0 ns |

</details>

### hash

[Benchmark](../../../modules/img/benches/hash.cpp) · [Correctness tests](../../../modules/img/tests/hash.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `HashConstantFrames/512` | CPU | 831.00 µs | 10.98 µs | 830.94 µs | 315,454,306 |
| `HashConstantFrames/2048` | CPU | 14.000 ms | 883.87 µs | 13.999 ms | 299,603,436 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Hash.KnownBitOrder` | 13.56 µs | 119.0 ns |
| `Hash.ConstantAndHorizontalFrequency` | 71.81 µs | 59.0 ns |
| `Hash.ExplicitGrayOnly` | 11.94 µs | 180.0 ns |

</details>

### hist

[Benchmark](../../../modules/img/benches/hist.cpp) · [Correctness tests](../../../modules/img/tests/hist.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `GrayHistogram/1024` | CPU | 2.44 µs | 68.3 ns | 2.44 µs | 419,957,551 |
| `GrayHistogram/65536` | CPU | 154.93 µs | 11.97 µs | 154.91 µs | 423,015,168 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Hist.CountsAndStrictBoundary` | 50.37 µs | 541.0 ns |
| `Hist.KnownCdfAndLocalMean` | 37.51 µs | 1.20 µs |
| `Hist.CountBeyondFloatPrecision` | 226.251 ms | 4.842 ms |

</details>

### morph

[Benchmark](../../../modules/img/benches/morph.cpp) · [Correctness tests](../../../modules/img/tests/morph.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `DilateRamp/512` | CPU | 88.86 µs | 4.73 µs | 88.86 µs | 2,949,981,465 |
| `DilateRamp/2048` | CPU | 1.898 ms | 205.39 µs | 1.899 ms | 2,209,390,123 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Morph.PointAndHole` | 45.82 µs | 1.20 µs |
| `Morph.InvalidElements` | 17.00 µs | 701.0 ns |

</details>

### prep

[Benchmark](../../../modules/img/benches/prep.cpp) · [Correctness tests](../../../modules/img/tests/prep.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `PackInt8<false, Axes::hwc>/1` | CPU | 7.305 ms | 596.62 µs | 7.305 ms | 67,287,051 |
| `PackInt8<false, Axes::hwc>/8` | CPU | 58.802 ms | 3.776 ms | 58.803 ms | 66,870,730 |
| `PackInt8<true, Axes::hwc>/1` | CPU | 1.008 ms | 76.62 µs | 1.008 ms | 487,395,869 |
| `PackInt8<true, Axes::hwc>/8` | CPU | 8.102 ms | 619.61 µs | 8.102 ms | 485,351,097 |
| `PackInt8<false, Axes::chw>/1` | CPU | 6.283 ms | 293.57 µs | 6.283 ms | 78,226,690 |
| `PackInt8<false, Axes::chw>/8` | CPU | 55.998 ms | 4.613 ms | 56.000 ms | 70,220,259 |
| `PackInt8<true, Axes::chw>/1` | CPU | 989.85 µs | 52.83 µs | 989.68 µs | 496,559,615 |
| `PackInt8<true, Axes::chw>/8` | CPU | 7.953 ms | 142.24 µs | 7.953 ms | 494,424,341 |

<details>
<summary>Debug scenarios (6)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Prep.FusedBatchAndChannelOrder` | 29.93 µs | 402.0 ns |
| `Prep.CalibrationHasKnownSpatialSignals` | 15.41 µs | 50.0 ns |
| `Prep.RawSixteenBitAndFloat` | 14.60 µs | 330.0 ns |
| `Prep.StreamedQuantizationUsesLogicalAxesAndReusedPixels` | 74.91 µs | 461.0 ns |
| `Prep.EncodedStorageAndPreflight` | 60.95 µs | 602.0 ns |
| `Prep.ByteTableMatchesEveryCodeAcrossRepeatedChannelsAndPadding` | 256.42 µs | 80.0 ns |

</details>

### quality

[Benchmark](../../../modules/img/benches/quality.cpp) · [Correctness tests](../../../modules/img/tests/quality.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `MeasureExposure/512` | CPU | 167.29 µs | 5.59 µs | 167.27 µs | 1,567,040,589 |
| `MeasureExposure/2048` | CPU | 9.023 ms | 184.83 µs | 9.023 ms | 464,828,890 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Quality.ExactExposureAndPSNR` | 18.27 µs | 420.0 ns |
| `Quality.ImpulseAcrossBothTileSeams` | 1.431 ms | 1.54 µs |

</details>

### tone

[Benchmark](../../../modules/img/benches/tone.cpp) · [Correctness tests](../../../modules/img/tests/tone.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `InvertLuma/512` | CPU | 163.44 µs | 5.35 µs | 163.43 µs | 1,603,896,946 |
| `InvertLuma/2048` | CPU | 2.821 ms | 118.23 µs | 2.821 ms | 1,486,821,544 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Tone.TransferAndAlpha` | 78.26 µs | 151.0 ns |
| `Tone.GrayFromRedAndBadCurves` | 20.22 µs | 40.0 ns |

</details>

### view

[Benchmark](../../../modules/img/benches/view.cpp) · [Correctness tests](../../../modules/img/tests/view.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `BorrowCrops/4096` | CPU | 76.82 µs | 2.13 µs | 76.81 µs | 53,322,498 |
| `BorrowCrops/65536` | CPU | 1.260 ms | 86.13 µs | 1.260 ms | 52,015,931 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `View.PaddedCropBorrowsExactBytes` | 18.97 µs | 2.79 µs |
| `View.RejectsInvalidStorageAndFormats` | 43.80 µs | 1.12 µs |
| `View.FrameAndShapeContract` | 350.31 µs | 5.77 µs |

</details>

### warp

[Benchmark](../../../modules/img/benches/warp.cpp) · [Correctness tests](../../../modules/img/tests/warp.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ReflectFrame/512` | CPU | 91.07 µs | 2.88 µs | 91.15 µs | 2,878,337,402 |
| `ReflectFrame/2048` | CPU | 2.524 ms | 133.01 µs | 2.524 ms | 1,661,920,284 |

<details>
<summary>Debug scenarios (5)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Warp.AllOrientationsAndLabels` | 60.35 µs | 1.34 µs |
| `Warp.LetterboxOddAndPad` | 23.37 µs | 882.0 ns |
| `Warp.PixelCentersAndPerspective` | 72.26 µs | 481.0 ns |
| `Warp.AverageAndCrop` | 14.79 µs | 9.0 ns |
| `Warp.RejectsOversizedFixedPointSamplingBeforeWrites` | 21.58 µs | 140.0 ns |

</details>

[All reports](../README.md) · [Reproduce locally](../../../benches/README.md)

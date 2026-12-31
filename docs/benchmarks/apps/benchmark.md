# Benchmark workflow measurements

<!-- current:start -->
[Current suite](../README.md#current-suite) · [Measurement method](../README.md#current-method)

## Current run

**13 file pairs · 13 kernel cases · 30 scenarios**. Open a file to see its results. CUDA marks cases taken from the GPU-enabled build.

<details>
<summary>check.cpp · 1 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/benchmark/benches/check.cpp) · [Tests](../../../apps/benchmark/tests/check.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `CompareMillionValues` | cpu | 12.544 ms | 472.068 µs | 12.576 ms | 83,591,483.6 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Check.AppliesExplicitNaNPolicyAndTolerance` | 39.454 µs | 141.000 ns |
| `Check.RequiresFiniteLinkedEvaluation` | 12.874 µs | 170.000 ns |

</details>

<details>
<summary>compare.cpp · 1 kernels · 3 scenarios</summary>

[Benchmark](../../../apps/benchmark/benches/compare.cpp) · [Tests](../../../apps/benchmark/tests/compare.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `BootstrapPairedBlocks` | cpu | 1.249 ms | 113.415 µs | 1.260 ms | 3,280,580.7 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Compare.PairedImprovementAndRegressionRequireAnIndependentControl` | 4.527 ms | 248.108 µs |
| `Compare.NoWinnerOnUnverifiedQualityBudgetOrUndeclaredAxis` | 4.011 ms | 478.022 µs |
| `Compare.IndependentEvidenceAndMemoryRequirements` | 2.508 ms | 73.679 µs |

</details>

<details>
<summary>memory.cpp · 1 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/benchmark/benches/memory.cpp) · [Tests](../../../apps/benchmark/tests/memory.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `TrackTransientPeaks` | cpu | 242.858 µs | 24.572 µs | 244.693 µs | 269,853,274.5 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Memory.PreservesTransientPeaksAndMethod` | 4.688 µs | 149.000 ns |
| `Memory.RejectsInvalidScopeAndReversedTime` | 10.350 µs | 20.000 ns |

</details>

<details>
<summary>model.cpp · 1 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/benchmark/benches/model.cpp) · [Tests](../../../apps/benchmark/tests/model.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `PreparedAffine` | cpu | 359.817 µs | 26.902 µs | 359.826 µs | 22,767,106.3 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Model.NamedSharedBiasAndSelectedOutputsWithNoReload` | 1.168 ms | 18.996 µs |
| `Model.UnbatchedTensorRepresentsOneIndependentSample` | 764.323 µs | 51.336 µs |

</details>

<details>
<summary>model_cuda.cpp · 1 kernels · 2 scenarios · CUDA</summary>

[Benchmark](../../../apps/benchmark/benches/model_cuda.cpp) · [Tests](../../../apps/benchmark/tests/model_cuda.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ResidentAffine/real_time` | wall | 108.338 µs | 17.494 µs | 108.338 µs | 604,921,310.4 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Model.ResidentConvolutionUsesPreparedDeviceBuffers` | 49.233 ms | 14.675 ms |
| `Model.Binary16HostOutputsOnStrictCuda` | 44.523 ms | 9.932 ms |

</details>

<details>
<summary>pipeline.cpp · 1 kernels · 1 scenarios</summary>

[Benchmark](../../../apps/benchmark/benches/pipeline.cpp) · [Tests](../../../apps/benchmark/tests/pipeline.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `PreparedDetector` | cpu | 303.118 µs | 14.872 µs | 303.125 µs | 3,378,225.1 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Pipeline.DecodeOnceThenRenderAndRejectWrongId` | 979.168 µs | 9.788 µs |

</details>

<details>
<summary>plan.cpp · 1 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/benchmark/benches/plan.cpp) · [Tests](../../../apps/benchmark/tests/plan.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `PairedSchedule` | cpu | 4.648 ms | 290.005 µs | 4.722 ms | 7,050,796.9 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Plan.AlternatesAndPreservesUnsupportedCases` | 38.573 µs | 241.000 ns |
| `Plan.NeverTruncatesTimingsToFit` | 21.070 µs | 441.000 ns |

</details>

<details>
<summary>report.cpp · 1 kernels · 3 scenarios</summary>

[Benchmark](../../../apps/benchmark/benches/report.cpp) · [Tests](../../../apps/benchmark/tests/report.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `SavedEvidenceReader` | cpu | 103.248 ms | 7.078 ms | 103.265 ms | 79,343.3 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Report.PreservesFailedPartialAndCompleteWithoutExecutableText` | 3.739 ms | 282.223 µs |
| `Report.RejectsInvalidVersionLimitsAndPaths` | 2.653 ms | 34.856 µs |
| `Report.RejectsDuplicateKeysNegativeCountersAndUnplannedBatches` | 3.429 ms | 29.616 µs |

</details>

<details>
<summary>run.cpp · 1 kernels · 5 scenarios</summary>

[Benchmark](../../../apps/benchmark/benches/run.cpp) · [Tests](../../../apps/benchmark/tests/run.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `SchedulePreparedBatches` | cpu | 4.067 ms | 431.215 µs | 4.115 ms | 16,112,992.8 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Run.OneFactoryAndSeparateStartupWithShortTail` | 58.029 µs | 2.664 µs |
| `Run.CancelAndRetainFailure` | 97.123 µs | 2.244 µs |
| `Run.ConcurrentWorkersCoverEachRowOnce` | 267.585 µs | 8.396 µs |
| `Run.BackpressureAndMonitorUseDifferentBoundaries` | 55.274 µs | 1.513 µs |
| `Run.NoSetupForCancelledOrExcludedWork` | 40.046 µs | 852.000 ns |

</details>

<details>
<summary>spec.cpp · 1 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/benchmark/benches/spec.cpp) · [Tests](../../../apps/benchmark/tests/spec.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `IdentifyChangedSidecar` | cpu | 34.138 µs | 1.309 µs | 34.134 µs | 29,995,928.1 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Spec.ChangedWeightsBehindSameNameAndHybridDevice` | 14.958 µs | 1.092 µs |
| `Spec.RejectsPartialOrUnmatchedConfigurations` | 19.456 µs | 1.742 µs |

</details>

<details>
<summary>stats.cpp · 1 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/benchmark/benches/stats.cpp) · [Tests](../../../apps/benchmark/tests/stats.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `NearestRankAndDeviation` | cpu | 78.302 ms | 894.630 µs | 79.172 ms | 12,771,049.4 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Stats.ExactRanksAndTailSupport` | 223.212 µs | 4.569 µs |
| `Stats.UsesOnlyDeliveredRealUnitsAndOuterWall` | 21.331 µs | 131.000 ns |

</details>

<details>
<summary>trace.cpp · 1 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/benchmark/benches/trace.cpp) · [Tests](../../../apps/benchmark/tests/trace.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `RecordOverlap` | cpu | 297.608 ns | 10.792 ns | 300.390 ns | 36,961,315.9 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Trace.OverlapAndIndependentDeviceEpoch` | 16.471 µs | 641.000 ns |
| `Trace.PartialReceiptsAndWrappedTimesAreInvalid` | 9.307 µs | 70.000 ns |

</details>

<details>
<summary>workload.cpp · 1 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/benchmark/benches/workload.cpp) · [Tests](../../../apps/benchmark/tests/workload.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `PartitionVariableDensity` | cpu | 8.324 ms | 482.357 µs | 8.441 ms | 12,013,535.5 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Workload.PreservesOrderShapeBoundariesAndRealTail` | 20.363 ms | 1.958 ms |
| `Workload.InvalidCountersAndRepeatedIdentity` | 48.261 µs | 2.685 µs |

</details>

## Earlier measurements
<!-- current:end -->

[Benchmark index](../README.md) · [C++ usage](../../../apps/benchmark/README.md) · [Direct comparison](../../../apps/benchmark/val/README.md)

Native revision [`bd121ca`](https://github.com/amupouya/didpix/commit/bd121ca1a2c0096bc2209bc08b3f747c124ae56e) on an AMD Ryzen 7 3750H and NVIDIA GTX 1650 running Linux.
This page covers the Benchmark application. The earlier whole-library suite
has its own revision and counts.

## Prepared inference

Both clients ran the same model on the same float32 tensors. Every raw
output value was compared outside the timed interval, before thresholding,
ranking or suppression. The two datasets contain 8,925 distinct validation
images. Each image appears in two provider configurations.

| Model | Provider | Images | Calls per client | DidPix | Direct ORT | Time change | Different / checked |
| --- | --- | ---: | ---: | ---: | ---: | ---: | ---: |
| MobileNetV2 | CPU | 3,925 | 491 | — | — | — | 0 / 3,925,000 |
| MobileNetV2 | CUDA + CPU | 3,925 | 491 | 12.301 s | 12.797 s | -3.88% | 0 / 3,925,000 |
| YOLOX-Tiny | CPU | 5,000 | 5,000 | — | — | — | 0 / 1,508,325,000 |
| YOLOX-Tiny | Strict CUDA | 5,000 | 5,000 | 48.387 s | 47.110 s | +2.71% | 0 / 1,508,325,000 |

CPU rows retain the numerical checks only. Their timing preceded the final
unbatched-input adapter and is omitted from this revision. Each timing is
the sum of synchronous call intervals. The change is
100 × (DidPix time / direct client time − 1). Positive values mean more
elapsed time. The experiment excluded file reads, image transforms, buffer
allocation, and output comparison. Both clients reused a session, used
one CPU thread per session and wrote into caller-owned host buffers.
DidPix also checked the named bindings and recorded the completed call.
The two clients used the same ONNX Runtime 1.23.2 GPU SDK, including
its CPU provider. The classifier used batches of eight with a tail of five.
The detector used a fixed batch of one.

Strict CUDA rejected the classifier because some nodes required CPU
placement. Its GPU-enabled row used the explicitly requested hybrid
configuration. The detector accepted strict CUDA. Host time includes
runtime-managed transfer. No device-event time was inferred.

The runs used development libraries and low-priority processes on a shared
machine. The timed CUDA validation client used Debug compilation.
Some measurements overlapped
compilation or another experiment. Each configuration has one alternating
pass after four warmups. These totals describe the observed calls and
cannot establish a speed advantage or isolate a CPU versus GPU effect.

## Repeated model experiment

Two passes used the same first 257 Imagenette records, a prepared hybrid
MobileNetV2 session per case and eight alternating rounds. Each pass
compared batch eight with batch four and an independently prepared
batch-four control. All three configurations preserved the one-image tail.
The reference was the final baseline logits. Each check used absolute
and relative tolerances of 0.0001, with no unequal elements outside tolerance.
The first pass overlapped other validation work. The repeat ran after the
other GPU checks. CPU activity continued during both.

| Time ratio | Throughput ratio | Time MAD | 95% interval | A/A deviation | Verdict |
| ---: | ---: | ---: | ---: | ---: | --- |
| 0.9057 | 1.0874 | 0.0480 | 0.8563–0.9804 | 34.60% | Inconclusive |
| 0.9673 | 0.9774 | 0.0327 | 0.9404–1.1385 | 10.58% | Inconclusive |

Ratios are candidate divided by baseline. Medians use nearest rank, so
the separately computed time and throughput medians need not be reciprocals.
The uncertainty estimate resamples paired rounds rather than individual
images. The decision also checks the largest absolute deviation in the
independent control.

## Other workload checks

| Input | Check |
| --- | --- |
| SlimSAM | Replayed 379 image histories. The native runner made 379 reads, 379 encoder calls and 1,134 decoder calls on the explicitly hybrid backend. |
| ShapeNetPart | Checked all 5,885,952 point predictions on 2,874 test shapes against the independent table lookup. Each shape carried 2,048 point features. |
| OpenCV vtest | Decoded all 795 presentation frames and checked the frame byte count and clean end of stream. |
| MOT17-02 | Replayed 6,188 stored boxes across 600 frames, six passes. This measures association only. |
| Synthetic occupancy | 10,001 regions of 16 × 16 × 16 cells at variable density. Each configuration processed 245,784,576 cells in six rounds, with a final batch of 17. |
| Interrupted host transfer | Of 8,192 offered frames, 7,955 completed, 84 lacked a required sensor and 153 were dropped. The run retained RSS samples and a cancellation marker. |

Interactive refinement measured the native call from a prepared prompt to
usable spans. First-click P50 and P95 were 677.09 and 766.88 ms over 379
images. Further clicks on a cached image had P50 and P95 of 41.57 and
61.66 ms over 755 clicks. The two groups measure different work. Both
fall below the reporting floor for P99. See the [underlying validation
protocol](../../../apps/autolabel/val/extended/README.md) for quality checks.

## Isolated operations

The Release client used prepared inputs, one logical CPU and five
Google Benchmark repetitions. Median absolute deviation (MAD) is computed
across the five per-operation wall times. Each operation has an independent
correctness check. The input sizes in the linked source files differ.

| Operation | Median | MAD |
| --- | ---: | ---: |
| [CompareMillionValues](../../../apps/benchmark/benches/check.cpp) | 24.410 ms | 547.846 µs |
| [BootstrapPairedBlocks](../../../apps/benchmark/benches/compare.cpp) | 3.153 ms | 431.800 µs |
| [TrackTransientPeaks](../../../apps/benchmark/benches/memory.cpp) | 549.645 µs | 19.882 µs |
| [PreparedAffine](../../../apps/benchmark/benches/model.cpp) | 840.000 µs | 15.426 µs |
| [PreparedDetector](../../../apps/benchmark/benches/pipeline.cpp) | 748.317 µs | 25.421 µs |
| [PairedSchedule](../../../apps/benchmark/benches/plan.cpp) | 9.944 ms | 42.953 µs |
| [SavedEvidenceReader](../../../apps/benchmark/benches/report.cpp) | 253.611 ms | 22.013 ms |
| [SchedulePreparedBatches](../../../apps/benchmark/benches/run.cpp) | 10.016 ms | 420.065 µs |
| [IdentifyChangedSidecar](../../../apps/benchmark/benches/spec.cpp) | 66.671 µs | 2.130 µs |
| [NearestRankAndDeviation](../../../apps/benchmark/benches/stats.cpp) | 180.962 ms | 17.964 ms |
| [RecordOverlap](../../../apps/benchmark/benches/trace.cpp) | 742.100 ns | 33.913 ns |
| [PartitionVariableDensity](../../../apps/benchmark/benches/workload.cpp) | 16.924 ms | 626.389 µs |

The fresh correctness runs passed 25 offline cases, 28 CPU cases, 30 CUDA
cases and 61 architecture checks. The builds share many of these cases.

The optional CUDA operation dispatches 65,536 rows between resident buffers.
A separate convolution test checks the actual values after download. The
GPU test also covers host-bound binary16 outputs. These checks do not
establish operator placement or transfer cost for arbitrary models.

## Reproduce

Use the [engineering runner](../../../benches/README.md) with
`--only 'bench[.]apps[.]benchmark$'`. For individual measurements,
build `bench.apps.benchmark` and pass `--benchmark_repetitions=5` and
`--benchmark_min_time=0.1s` to the executable. The [correctness cases](../../../apps/benchmark/tests)
are timed separately with `DIDPIX_SCENARIOS=1`. Their durations include
fixture construction and assertions. Follow the [paired client guide](../../../apps/benchmark/val/README.md)
for the full image sets. Repeat on an idle host before drawing deployment
conclusions.

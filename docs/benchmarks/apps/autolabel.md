# AutoLabel measurements

[All benchmarks](../README.md) · [Using AutoLabel](../../../apps/README.md#autolabel) · [Source](../../../apps/autolabel)

Native revision [`163640e`](https://github.com/amupouya/didpix/commit/163640e31e9874bb83d058db23db2d2f1492f488) · 13 source pairs · 22 Release cases · 31 Debug scenarios

## What was measured

A single prepared ONNX detector processed 10,241 requests in 1,281 calls.
The last call contained one item. The fixture repeats a known 2×2 image
to check IDs, scores and batch boundaries. A separate interactive fixture
used **one image read, one encode and 100 decodes**. Undo left the model
invocation count unchanged. These are execution counts, not a measure of
model quality.

The service tests used an in-process transport. They cover permission,
revocation, expiration, response order, missing results and substitutions.
They do not measure a remote provider or network latency.

## Held-out images

The [fixture builder](../../../apps/autolabel/benches/volume/prepare.py)
fits a ten-class linear classifier to 9,469 Imagenette training images.
It prepares the first 3,920 validation images in archive order as 8×8 RGB
inputs. That is exactly 490 full batches. The fixture stores independent
NumPy logits. The [native driver](../../../apps/autolabel/benches/volume/main.cpp)
checks every sample and channel, compares all 39,200 probabilities with
a separate softmax and verifies the session call count.

The timed region includes packing, execution and score interpretation,
including the first dispatch. File reads, prior JPEG resizing, session
construction and the reference comparison are outside that region.
The graph is intentionally small. Device transfer and launch overhead
can dominate. These results do not predict the relative speed of large
detectors or establish where every graph operator executed.

| Provider | Dispatch time for 490 calls | Range across three runs | Largest absolute score error |
|:---|---:|---:|---:|
| CPU | 8.585 ms | 7.184–9.729 ms | 2.37e-08 |
| CUDA · GTX 1650 | 107.697 ms | 106.081–112.084 ms | 8.03e-08 |

## Isolated operations

Three single-threaded Release runs on an AMD Ryzen 7 3750H under Linux.
The table reports median CPU time and median absolute deviation per
workload. Counts belong to each named case. A scheduling measurement
excludes inference. A prepared tile collector excludes image decoding.
The prompt cache case uses a prepared feature tensor. The native session
tests independently check encoder and decoder invocations.

| Release case | Median | MAD |
|:---|---:|---:|
| [`StreamBatches/10241`](../../../apps/autolabel/benches/batch.cpp) | 5.229 ms | 147.298 µs |
| [`StreamBatches/1000000`](../../../apps/autolabel/benches/batch.cpp) | 512.657 ms | 2.266 ms |
| [`PreviewDecisions/1`](../../../apps/autolabel/benches/decide.cpp) | 888.787 ns | 0.784 ns |
| [`PreviewDecisions/100`](../../../apps/autolabel/benches/decide.cpp) | 109.418 µs | 6.880 µs |
| [`PreviewDecisions/10000`](../../../apps/autolabel/benches/decide.cpp) | 37.218 ms | 2.939 ms |
| [`RetainEvidence/100000`](../../../apps/autolabel/benches/evidence.cpp) | 87.242 ms | 10.279 µs |
| [`RetuneCoco`](../../../apps/autolabel/benches/filter.cpp) | 34.222 ms | 5.339 ms |
| [`RetuneRetained/36335`](../../../apps/autolabel/benches/filter.cpp) | 1.387 ms | 152.004 µs |
| [`AdmitReplies/100000`](../../../apps/autolabel/benches/inbox.cpp) | 37.086 ms | 521.220 µs |
| [`LocalPreflight/8`](../../../apps/autolabel/benches/local.cpp) | 545.616 ns | 4.536 ns |
| [`LocalPreflight/8192`](../../../apps/autolabel/benches/local.cpp) | 726.675 µs | 6.586 µs |
| [`ReuseMapping/10000`](../../../apps/autolabel/benches/profile.cpp) | 32.087 µs | 1.082 µs |
| [`ReuseMapping/1000000`](../../../apps/autolabel/benches/profile.cpp) | 3.355 ms | 51.107 µs |
| [`ReusePromptFeatures`](../../../apps/autolabel/benches/prompt.cpp) | 18.004 µs | 226.533 ns |
| [`HostedAdmission/8`](../../../apps/autolabel/benches/run.cpp) | 2.924 µs | 108.214 ns |
| [`HostedAdmission/8192`](../../../apps/autolabel/benches/run.cpp) | 7.940 ms | 1.193 ms |
| [`PlanSubjects/100000`](../../../apps/autolabel/benches/scope.cpp) | 41.207 ms | 839.668 µs |
| [`PlanSubjects/1000000`](../../../apps/autolabel/benches/scope.cpp) | 414.982 ms | 4.975 ms |
| [`LabelPoints/1000000`](../../../apps/autolabel/benches/spatial.cpp) | 32.618 ms | 1.905 ms |
| [`CollectWindows/8192`](../../../apps/autolabel/benches/tiles.cpp) | 100.406 µs | 1.763 µs |
| [`CollectWindows/65536`](../../../apps/autolabel/benches/tiles.cpp) | 7.817 ms | 138.009 µs |
| [`ExtendSequence/100000`](../../../apps/autolabel/benches/track.cpp) | 9.312 ms | 53.053 µs |

The real-box case reuses the [COCO workload](../../../modules/predict/benches/atlas.py)
with 36,335 real annotations, synthetic confidence scores and a shared
atlas coordinate system. The check compares every surviving row with an
independent OpenCV reference. The separate dense-overlap case uses
synthetic boxes to exercise a different suppression pattern.

All 35,642 surviving indices matched. The direct [predict.nms control](../../../modules/predict/benches/nms.cpp)
took 29.187 ms at the median. AutoLabel took 34.222 ms including
score interpretation checks and threshold selection. These were separate
runs with CPU scaling enabled. They do not measure a change against a
previous AutoLabel release. OpenCV supplied the reference indices only.

Peak resident memory across the Release runner and its largest child was
about 1.33 GiB. This includes the million-subject input fixture and its
materialized selection. It is not a per-batch memory measurement.

## Correctness scenarios

The Debug runner measures setup, assertions and teardown together. Its
times help locate expensive paths and should be kept separate from kernel
measurements. Each source below also has a [Release benchmark](../../../apps/autolabel/benches).
The [four session tests](../../../tests/autolabel/run.cpp) run separately
with the CPU and CUDA providers.

| Debug scenario | Median | MAD |
|:---|---:|---:|
| [`Scope.PreservesRankAndExclusionsWithoutReadingMedia`](../../../apps/autolabel/tests/scope.cpp) | 54.222 µs | 2.123 µs |
| [`Scope.MissingNegativeAndReviewedAreDifferent`](../../../apps/autolabel/tests/scope.cpp) | 23.213 µs | 690.000 ns |
| [`Profile.TextHasAnOrderedVocabularyAndNoImplicitRemoteFallback`](../../../apps/autolabel/tests/profile.cpp) | 46.688 µs | 471.000 ns |
| [`Evidence.ImmutableSourceAndClassMapping`](../../../apps/autolabel/tests/evidence.cpp) | 66.836 µs | 751.000 ns |
| [`Evidence.TypedHandoffOutlivesInferenceAndPreservesRow`](../../../apps/autolabel/tests/evidence.cpp) | 42.581 µs | 51.000 ns |
| [`Inbox.DeliveryOrderDoesNotChangeTheWinningGeneration`](../../../apps/autolabel/tests/inbox.cpp) | 392.331 µs | 10.069 µs |
| [`Inbox.RepeatsCollisionsAndPagedEviction`](../../../apps/autolabel/tests/inbox.cpp) | 194.647 µs | 3.156 µs |
| [`Inbox.RejectedGeometryIsScopedAndDatasetsStayDistinct`](../../../apps/autolabel/tests/inbox.cpp) | 127.180 µs | 1.413 µs |
| [`Decide.CorrectRejectUndoAndRedoRetainBothVersions`](../../../apps/autolabel/tests/decide.cpp) | 162.647 µs | 2.274 µs |
| [`Decide.DeferredResumeAndFailingLastRowAreAtomic`](../../../apps/autolabel/tests/decide.cpp) | 157.317 µs | 1.693 µs |
| [`Decide.ProtectedNegativeDoesNotChangeDocument`](../../../apps/autolabel/tests/decide.cpp) | 132.560 µs | 1.633 µs |
| [`Decide.StaleCommitAndOpaqueEvidenceNeverCreateRecords`](../../../apps/autolabel/tests/decide.cpp) | 178.177 µs | 4.007 µs |
| [`Decide.PanopticCollisionRollsBackWholeSelection`](../../../apps/autolabel/tests/decide.cpp) | 210.227 µs | 761.000 ns |
| [`Filter.ReportsMissingRowsAndPreservesSuppressionWitnesses`](../../../apps/autolabel/tests/filter.cpp) | 77.206 µs | 902.000 ns |
| [`Prompt.CropPolarityUndoAndBranchStayOnTarget`](../../../apps/autolabel/tests/prompt.cpp) | 71.265 µs | 271.000 ns |
| [`Prompt.SharedEncodeLeasesInvalidationAndCancellation`](../../../apps/autolabel/tests/prompt.cpp) | 173.397 µs | 11.853 µs |
| [`Run.ExplicitGrantAndReorderedResponses`](../../../apps/autolabel/tests/run.cpp) | 100.721 µs | 1.452 µs |
| [`Run.NoPartialAdmissionAfterRevocationOrSubstitution`](../../../apps/autolabel/tests/run.cpp) | 105.289 µs | 2.735 µs |
| [`Spatial.ReorderedPointIdsAndConflicts`](../../../apps/autolabel/tests/spatial.cpp) | 42.280 µs | 10.000 ns |
| [`Spatial.InvalidDepthUnknownVoxelsAndAuthoredVisibility`](../../../apps/autolabel/tests/spatial.cpp) | 77.426 µs | 1.282 µs |
| [`Track.VariableRateAssociationStopsAtProtectedAnchor`](../../../apps/autolabel/tests/track.cpp) | 43.212 µs | 1.724 µs |
| [`Track.BackwardGapAndUnknownAssociation`](../../../apps/autolabel/tests/track.cpp) | 28.173 µs | 241.000 ns |
| [`Batch.ExactOrderedLedgerIncludingTailAndBackpressure`](../../../apps/autolabel/tests/batch.cpp) | 29.612 ms | 394.063 µs |
| [`Batch.LostAcknowledgementReconcilesBeforeRetry`](../../../apps/autolabel/tests/batch.cpp) | 75.853 µs | 270.000 ns |
| [`Batch.ExplicitExclusionsOversizeAndFixedTail`](../../../apps/autolabel/tests/batch.cpp) | 67.167 µs | 0.000 ns |
| [`Batch.LateCompletionAfterCancellationCannotAdvanceTheCursor`](../../../apps/autolabel/tests/batch.cpp) | 17.373 µs | 261.000 ns |
| [`Local.MixedProfilesAndFixedTailRefusedBeforeDispatch`](../../../apps/autolabel/tests/local.cpp) | 29.426 µs | 100.000 ns |
| [`Tiles.CompleteOrderStableSuppressionAndUnresolvedContacts`](../../../apps/autolabel/tests/tiles.cpp) | 55.254 µs | 921.000 ns |
| [`Tiles.Anchored8KAndEmptyLastWindow`](../../../apps/autolabel/tests/tiles.cpp) | 19.607 µs | 80.000 ns |
| [`Tiles.CorrespondenceRequiredEvenForAdjacentMasks`](../../../apps/autolabel/tests/tiles.cpp) | 116.340 µs | 782.000 ns |
| [`Tiles.PolygonStorageIsBoundedAndFailedTileCanBeRetried`](../../../apps/autolabel/tests/tiles.cpp) | 43.071 µs | 841.000 ns |

## Reproduce

Use the [native benchmark setup](../../../benches/README.md) and enable
ONNX Runtime for the session checks. The optional volume driver requires
a local Imagenette archive and NumPy, Pillow and ONNX in the project
virtual environment. Use a new destination directory for each fixture.
No images or model weights are fetched by the scripts.

```sh
cmake --build build/release --target bench.apps.autolabel bench.autolabel.volume --parallel 1
cmake --build build/debug --target didpix_apps.autolabel_tests didpix_autolabel_workflow_tests --parallel 1
ctest --test-dir build/debug -R '^apps[.]autolabel[.]' --output-on-failure
python benches build/debug --config Debug --scenarios --only '^didpix_apps[.]autolabel_tests$' --repeat 3
python benches build/release --only '^bench[.]apps[.]autolabel$' --seconds 0.04 --repeat 3
python apps/autolabel/benches/volume/prepare.py "$IMAGENETTE_ARCHIVE" build/autolabel-validation
build/release/benches/bench.autolabel.volume build/autolabel-validation cpu
```

For the additional real-box case, set `DIDPIX_BENCH_NMS` to the prepared
atlas path before running the Release command. For GPU checks use a
CUDA-enabled build and the matching ONNX Runtime. Pass `cuda` to the
volume driver and set `DIDPIX_TEST_LOCAL_CUDA=1` for the workflow tests.

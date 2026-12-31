# AutoLabel external checks

Run four offline quality checks with pinned inputs. Python handles external
model adapters and reference metrics. The C++ driver is a consumer of the
public AutoLabel API. No extra package or model ships with the library.

## Reproduce

From the checkout root, activate the Python 3.12 environment and follow the
[validation setup](../../../../val/README.md) using the CPU or GPU edition
of ONNX Runtime. Use the same environment for the additional packages.
The C++ runtime needs ONNX Runtime even for replay of the two small heads.

```sh
suite=apps/autolabel/val/extended
uv pip install --target "$VIRTUAL_ENV/opt/didpix-extra" --constraint val/requirements.txt -r "$suite/requirements.txt"
export PYTHONPATH="$VIRTUAL_ENV/opt/didpix-extra:$PYTHONPATH:val:apps/autolabel/val"
cmake -S . -B build/release -DDIDPIX_BUILD_VAL=ON -DDIDPIX_WITH_ORT=ON \
    -DDIDPIX_AUTOLABEL_LOCAL=ON -DCMAKE_BUILD_TYPE=Release
cmake --build build/release --target val_autolabel val_autolabel_extended --parallel 1
python -m unittest discover -s "$suite"
python val autolabel --extended --collect
python val autolabel --extended
```

Add `--cuda` to the collection command for CUDA collection. Some operators may execute on
CPU. Native replay uses one CPU session per learned head. Replay checks
the evidence hashes before reading model outputs. It runs without the
original photos or large encoders. Keep evidence from trusted local runs.
Numerical variation between fresh GPU runs can alter the simulated next
click. Compare frozen evidence when testing a change in native code.

Place the following files in `build/val/inputs/extended` before collection, keeping
their basenames. Only the two image datasets belong in `build/val/inputs`.
Use a dedicated work directory. A new collection replaces generated files.

| Source | Files |
| --- | --- |
| [SlimSAM](https://huggingface.co/Xenova/slimsam-77-uniform/tree/5850ab45f587c112167512ffef949107115e26a0/onnx) | `vision_encoder.onnx`, `prompt_encoder_mask_decoder.onnx` |
| [CLIP](https://huggingface.co/Xenova/clip-vit-base-patch32/tree/6b7c523703ae26e39be4b03774966f8571c7f523) | `tokenizer.json`, `onnx/text_model.onnx`, `onnx/vision_model.onnx` |
| [ShapeNetPart](https://huggingface.co/datasets/larryshaw0079/ShapeNetPart/tree/005709c8d65118ac332bafcf511a91ff339d57ff) | Shards train0–5 and test0–1, each with its .h5 and _id2file.json file |
| [MOT17](https://huggingface.co/datasets/trackbench/mot17/tree/8b0a3a906881b823d9060e62111276b1b7dfc20f) | `annotations/boxes.parquet` |
| [Archived BoT-SORT associations](https://huggingface.co/datasets/kaishercbck/mot17-botsort-results/tree/51a2e57e7e98de99dcbe2ab37c954929679a4877) | `checkpoints/MOT17-02-FRCNN.txt` |
| [Existing image inputs](../README.md) | `imagenette2-160.tgz`, `val-00000-of-00001.parquet` |

The runner checks [SHA-256 digests](inputs.sha256) for all 25 inputs.
Open `build/val/autolabel/extended/report.html` alongside `results.json` and
`evidence.json`. These results measure quality. They do not measure throughput.

## What each result covers

- **Zero-shot classification.** Ten fixed English prompts and all 3,925
  Imagenette validation images. The host generates normalized CLIP text and
  image features. AutoLabel runs a cosine similarity head with a vocabulary
  input. Every top class must agree with NumPy. The classification task is
  closed to ten choices. Prior exposure during pretraining is unknown.
- **Interactive masks.** Scan all 1,449 VOC validation images. In 379 images
  the largest connected person region covers at least 1% of the image.
  Target this semantic region, which can include touching people. Pick the
  deepest false negative or false positive, excluding void pixels. The
  decoder selects by predicted quality. Ground truth only drives clicks
  and scoring. Carry perfect results forward when a session ends early.
  SlimSAM runs on the host with one encode per image. Its variable-length
  clicks and low-resolution embeddings differ from the dense guidance
  contract of `Local::Refine`. Replay checks every click, undo and redo,
  one cache example, and all low-resolution mask decisions. Source-size
  IoU uses interpolated logits on the host.
- **3D parts.** Learn a 16³ histogram per object category with Gaussian
  smoothing of 0.9 cells per axis. The train and test manifests share 23
  object IDs. Exclude these from training, leaving 12,114 shapes. Evaluate
  all 2,874 test shapes with 2,048 points each. Compare to the most frequent
  part per category. Verify the learned ONNX lookup against NumPy and check
  every original point ID. The model requires aligned shapes and a known
  category. Pooled part IoU is different from mean per-shape IoU.
- **Tracking.** Use 600 frames of MOT17-02. Match pedestrians one-to-one
  at IoU ≥ 0.5, maximizing match count first and overlap second. Ignore
  unmatched predictions overlapping ignored boxes by at least 0.5 IoU.
  Compare archived identities to frame-to-frame assignment on identical
  boxes. Count identity changes only for consecutive matched frames.
  AutoLabel consumes associations. Replay checks the coordinates, times,
  untouched anchors and stops at every gap. This diagnostic does not rerun
  the external tracker or produce official MOTChallenge metrics.

## Observed results

Two collections used ONNX Runtime 1.23.2 with CUDA on a GeForce GTX 1650.
The table reports the second collection. All native comparisons used CPU.

| Check | Result | Reference or limitation |
| --- | ---: | --- |
| CLIP top-1 | 98.50% | 3,866 correct. All 3,925 native choices matched NumPy. |
| SlimSAM mean IoU | 50.68% → 77.20% → 83.79% | Simulated budgets of one, two and three clicks. 332 improved and 47 worsened from the first to the last budget. |
| ShapeNetPart point accuracy | 85.47% | 58.42% category baseline. Pooled part mIoU was 60.76% versus 21.56%. |
| MOT17-02 precision / recall | 94.56% / 29.28% | 13,140 missed pedestrians across frames. One archived identity switch versus two with adjacent-frame IoU over 5,112 consecutive matches. |

Across the two collections CLIP top classes were identical. Two images had
different click IoUs, with a maximum absolute change below 0.00077. The first
collection had 48 regressions. Native replay reproduced all 74,317,824 mask
decisions and all 5,885,952 point classes. Of 6,188 track observations, 332
were anchors and 5,856 were propagated. The driver verified 225 gap stops.
These observations do not establish superiority over an end-to-end annotation tool.

## Direct SlimSAM and native tracking

After collecting the reference evidence above, add
[SDP and FRCNN detections](https://huggingface.co/datasets/trackbench/mot17/tree/8b0a3a906881b823d9060e62111276b1b7dfc20f/detections)
to `build/val/inputs/extended`. Keep both Parquet basenames.
The [detection manifest](detections.sha256) pins these two files.
Build the three validation drivers. For a restricted component build,
include `apps.autolabel` and `predict.track`.

```sh
cmake --build build/release --parallel 1 --target val_autolabel val_autolabel_extended val_autolabel_sam
python val autolabel --extended --native cpu
python val autolabel --extended --native replay
```

With a [CUDA build](../../../../docs/tutor/build.md), pass its directory
via `--build` and select `--native hybrid` to allow CPU operators in SlimSAM.
The default CUDA backend remains strict. Use the same build for replay.
The paired report is in `build/val/autolabel/extended/native/report.html`.
The original host-only comparison is preserved alongside it.

### Model execution

Prepare `predict::Sam` once with the two original FP32 sessions. Set the
local refinement profile to the combined model digest, matching device,
`slimsam-rgb-v1` preprocessing, `NCHW` input and click support.
Use [Local::refine](sam.cpp) with source-space clicks and an RGB8 reader.
A feature slot needs at least `predict::Sam::cache_bytes`. It retains the
image and positional embeddings as one entry. Different image revisions
and sizes invalidate reuse. Source and prompt generation checks reject
stale requests. The existing dense guidance API is unchanged.

The paired CUDA and CPU run used the same 379 source images and 1,134
clicks as the reference. Two prepared sessions handled 379 image reads,
379 encodes and 1,134 decodes. Mean source-space IoU at three clicks was
83.664% in C++ and 83.788% in the host reference. Image resizing differs
between OpenCV and Pillow. No claim of bitwise parity is made.

### Tracking quality

Use one `predict::Tracker` per stream and class. Supply chronological,
source-space detections and call `cut()` at a discontinuity. A skipped
frame, empty frame or tied best match cannot propagate an identity.
The tracker retains only the previous frame. It computes pairwise IoU
in linear scratch space. Pass verified associations to AutoLabel's
`extend` for proposal generation. Saved external identities remain supported.

We compared ten detector and threshold combinations on MOT17-04 and 09.
The chosen SDP threshold of 0.4 maximized worst-scene recall with at least
95% precision on both calibration sequences. Detection and association
both change relative to the archived tracker. The native run consumes
public detector outputs. It does not execute a pedestrian detector.

| MOT17-02 on 600 frames | Precision | Recall | Matched | Identity switches / adjacent matches |
| --- | ---: | ---: | ---: | ---: |
| Archived BoT-SORT | 94.56% | 29.28% | 5,441 | 1 / 5,112 |
| Native, all links | 91.74% | 48.25% | 8,965 | 97 / 7,813 |
| Native, at least 12 consecutive observations | 98.31% | 40.11% | 7,453 | 12 / 6,962 |

The 12-frame offline review policy was introduced after observing
fragmentation on MOT17-02. It keeps whole qualifying tracks, including
their anchors. Short tracks remain available in the unfiltered result.
On the additional MOT17-11 holdout, the same policy reached 99.06%
precision and 66.64% recall with 11 switches over 6,144 adjacent matches.
On the MOT17-13 stress sequence it reached 98.62% precision and 33.63%
recall with 21 switches over 3,741 adjacent matches. These diagnostic
switch counts exclude gaps. They do not measure long-range identity recovery.

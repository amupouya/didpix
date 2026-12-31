# AutoLabel validation protocol

[Build and run](../../../val/README.md) with the following files in
`build/val/inputs/`. Local symlinks are supported. The collector checks the
[SHA-256 manifest](inputs.sha256) before using any input.

| File | Source |
|---|---|
| `tiny.onnx` | [YOLOX-Tiny, 0.1.1rc0](https://github.com/Megvii-BaseDetection/YOLOX/releases/download/0.1.1rc0/yolox_tiny.onnx) |
| `mobile.onnx` | [MobileNetV2](https://media.githubusercontent.com/media/onnx/models/main/validated/vision/classification/mobilenet/model/mobilenetv2-12.onnx) |
| `synset.txt` | [ImageNet channel order](https://raw.githubusercontent.com/onnx/models/main/validated/vision/classification/synset.txt) |
| `fcn.onnx` | [FCN-ResNet50](https://media.githubusercontent.com/media/onnx/models/main/validated/vision/object_detection_segmentation/fcn/model/fcn-resnet50-11.onnx) |
| `val2017.zip`, `instances_val2017.json` | [COCO 2017 validation images and instances](https://cocodataset.org/#download) |
| `imagenette2-160.tgz` | [Imagenette 160](https://github.com/fastai/imagenette) |

## What a comparison means

Both competitors receive the same frozen output from one ONNX session per
model. This isolates postprocessing. It does not rank complete annotation
products, runtime speeds, preprocessing implementations or model architectures.
The inference budget is equal. The extra processing is measured separately.
Use independent data for release decisions if a validation set has already
informed product choices.

COCO membership is deterministic by image ID, including empty frames. A
hash bucket selects about one fifth for calibration. Tune the settings on
that partition only. Keep the remaining images for paired evaluation.
The same image belongs to the same partition across tasks. Do not select
winners by class from the final table.

### Detection

YOLOX-Tiny uses a 416-square BGR input, top-left placement and 114 padding.
Decode the grid once, score the highest-scoring class per anchor by objectness
times class probability, retain scores of at least 0.01 and clip to source
bounds. OpenCV batched NMS and AutoLabel each use class-aware suppression
with up to 100 detections per image. Calibration maximizes COCO bbox AP
over IoU thresholds 0.45, 0.55 and 0.65. Previous uses fixed NMS at 0.45.
The evaluator uses faster-coco-eval with the standard ten IoU levels.

Vote opts into `predict::voted_boxes(rows, selection, 0.65)` after selection.
It preserves each winner's score and origin. Each suppressed same-class
box with sufficient overlap contributes its confidence times each edge to
a weighted mean. Only original suppression witnesses contribute. Time is
linear in the number of input rows and witnesses, with linear scratch storage.
Keep original rows and witnesses with the configuration revision for review.
Do not pass polygon envelopes, previously refined coordinates or a selection
from a different input. Voting can move boundaries away from a correct box.

### Classification

MobileNetV2 uses an RGB short-side resize to 256 and a 224 center crop.
The ten Imagenette synsets are fixed before reading labels. OpenCV ranks those
ten logits and the native class mapping keeps only those eligible labels.
The native softmax still includes all 1,000 channels. The unrestricted score
describes a different task. Do not restrict the vocabulary for open-world data.
The additional probes fit a linear OpenCV SVM and ridge regression on the same
9,469 training vectors, centered per row and L2-normalized. Neither probe
uses validation labels for fitting. The fitted weights stay in the local run.

### Person masks

FCN-ResNet50 scores the first 512 COCO images by sorted ID at 256 square.
Compare the person logit with the strongest competing class. Calibrate the
inclusive margin over 0, ±0.5, ±1 and ±2 on foreground IoU. DidPix thresholds
the sigmoid margin into sparse runs. OpenCV compares the logits directly.
Every output pixel must agree. Nearest-neighbor reference masks exclude crowd
pixels. IoU and Dice pool counts over images, including negatives.

### Remaining paths

The suite does not establish real-model accuracy for interactive prompts,
open vocabulary, tiles, 3D sensors, identity association or hosted adapters.
Unit tests cover their contracts separately. Ground truth never enters the
review inbox. Approval, correction and undo stay under explicit user control.

## Local comparison on 31 December 2026

The run used ONNX Runtime 1.23.2 with CUDA requested, OpenCV 4.13.0 and
faster-coco-eval 1.8.1. Some shape operations ran on CPU. Two collections
produced byte-identical evidence. COCO val2017 had previously been scored
in aggregate. This is a retrospective comparison on a new partition of
known data. It cannot establish performance on a new distribution.

| Task | Fit or tune | Evaluation | OpenCV | DidPix |
|---|---:|---:|---:|---:|
| YOLOX-Tiny box AP | 1,017 | 3,983 | 32.789 | 32.789 plain, 32.980 with voting |
| MobileNetV2 ten-class top-1 | No fit | 3,925 | 98.013% | 98.013% |
| FCN person IoU | 110 | 402 | 76.710% | 76.710% |

Both tuned NMS paths selected 0.65 and returned 145,747 proposals at the
0.01 score floor. Voting improved AP for 60 categories, reduced it for 18
and tied for two. The largest declines were snowboard and dog. The previous
0.45 setting returned 115,229 proposals at 32.437 AP. More returned candidates
can increase review cost. Voting remains opt-in.

On Imagenette, an unrestricted 1,000-class prediction reached 67.847% top-1.
With 9,469 training vectors the OpenCV SVM reached 97.783% and ridge reached
97.758%. Keep the simple mapped policy for this closed vocabulary. For masks
the original zero margin won calibration, so no threshold change was justified.

## Frozen external evaluation

Use `python val autolabel --holdout --collect` to score a fixed policy on
different datasets. Add `--cuda` to request the CUDA provider. For replay,
use `python val autolabel --holdout`. The output is isolated in
`build/val/autolabel/holdout/`. The holdout never searches thresholds or
fits a head. The existing model files and previous image archives remain
necessary for collection and exact overlap checks.

Place the following Hugging Face files alongside the original inputs. Preserve
each downloaded file name. The collector verifies [these hashes](holdout.sha256).
Review the upstream terms before using or redistributing any dataset. Images,
annotations, weights and generated evidence are not part of this repository.

| Input | Pinned dataset file |
|---|---|
| VOC 2007 test | [VOCtest_06-Nov-2007.tar](https://huggingface.co/datasets/davin11/VOC2007/blob/fa6fc00e5e617859ce9b7aa7abd581c7bd8ffa15/VOCtest_06-Nov-2007.tar) |
| VOC 2012 segmentation validation | [val-00000-of-00001.parquet](https://huggingface.co/datasets/nateraw/pascal-voc-2012/blob/65505efaf0a3c4afe512dfc27c3abe2eac397bf9/data/val-00000-of-00001.parquet) |
| ImageNetV2 matched frequency | [imagenetv2-matched-frequency.tar.gz](https://huggingface.co/datasets/vaishaal/ImageNetV2/blob/d626240be2538720e83103a0e1178d24aca8b12c/imagenetv2-matched-frequency.tar.gz) |

The run on 31 December 2026 used one prepared ONNX session per model.
All methods within each task received the same model evidence.

| Evaluation | Samples | Reference | Native |
|---|---:|---:|---:|
| YOLOX-Tiny, COCO-style box AP | 4,952 | OpenCV 52.382 | Plain 52.382, voting 52.547 |
| FCN-ResNet50, person IoU | 1,449 | OpenCV 84.688% | 84.688% |
| MobileNetV2, top-1 over all 1,000 channels | 10,000 | NumPy 59.08% | 59.08% |
| MobileNetV2, top-5 | 10,000 | NumPy 81.21% | 81.21% |

For detection, keep the winning COCO channel per anchor, then map only
the twenty VOC channels before suppression. Convert one-based inclusive
boxes to zero-based half-open coordinates. Score all objects, including
2,944 marked difficult. This uses COCO interpolation and IoU levels, so
the numbers cannot be compared directly to VOC 2007 eleven-point AP.
Voting improved 15 of 20 categories with the same 98,601 returned boxes
as tuned OpenCV. The original 0.45 setting returned 72,727 boxes at 51.768 AP.

For segmentation, ignore palette index 255 and compare the person channel
at a zero logit margin. For classification, retain all 1,000 ImageNet classes
and break ties by channel order. The ten-class Imagenette results describe
a different task.

Across the three tasks there were 16,297 distinct decoded images. The two
VOC splits shared 104 photographs. None matched the prior 18,394 COCO and
Imagenette images by decoded shape and pixel digest. Resized copies, visual
near-duplicates and overlap with model pretraining are still possible.

A separate CUDA run of the prepared C++ detector used one session for
4,952 invocations. All 98,601 proposals passed through the inbox. The
4,945 nonempty samples went through simulated acceptance, undo and redo
in temporary documents. The other seven were empty. Direct detection
and replay produced equal AP. In image 007752, two same-class scores near
0.014 tied in the float replay and reversed order relative to the direct
run. One-to-one matching by class and nearest edges found a maximum edge
difference below 0.00008 pixels across the full set.

An independent pycocotools check reproduced 52.547 AP. At score 0.50 and
matching IoU 0.50, 10,341 of 12,352 proposals matched 14,976 reference
objects, giving 83.72% precision and 69.05% recall. At score 0.75 the
figures were 94.93% precision and 49.96% recall. These are descriptive
operating points. The run did not change production defaults.

## Extended checks

See [interactive masks, zero-shot classification, tracking and 3D parts](extended/README.md) for additional model and dataset checks.

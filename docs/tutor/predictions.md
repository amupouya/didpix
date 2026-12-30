# Decode model outputs

[Tutorial](README.md) · [Benchmark reports](../benchmarks/README.md)

Use [contract](../../modules/predict/tests/contract.cpp) to pin roles and axis
labels before inference. [Score](../../modules/predict/tests/score.cpp) maps model
channels to a versioned annotation schema. Set the activation and thresholds
explicitly. An excluded background channel still participates in softmax.

| Input | Component and behavior |
| --- | --- |
| Class scores | [classify](../../modules/predict/tests/classify.cpp) keeps source IDs and selects one or more labels per sample, point or voxel. |
| Prepared detector | [run](../../modules/predict/tests/run.cpp) packs RGB or other declared pixels, binds a single image input, executes one selected session and restores standard or rotated detections to source coordinates. Ranking is per channel, including many-to-one class maps. |
| Decoded box coordinates | [detect](../../modules/predict/tests/detect.cpp) reads corners, origin and size, center and size, or oriented rectangles. [batch](../../modules/predict/tests/batch.cpp) consumes a named host result in either axis order. |
| Cropped or tiled images | [map](../../modules/predict/tests/map.cpp) clips against each stage's real support. [nms](../../modules/predict/tests/nms.cpp) records suppressed and limited indices separately. |
| Segmentation | [segment](../../modules/predict/tests/segment.cpp) thresholds planes or volumes, combines prototype channels and samples a source window into sparse runs. |
| Spatial outputs | [spatial](../../modules/predict/tests/spatial.cpp) handles skeletons, cuboids and depth with explicit frames, units and validity. |
| Interactive assistance | [prompt](../../modules/predict/tests/prompt.cpp) prepares supported guidance and reuses a versioned embedding. [proposal](../../modules/predict/tests/proposal.cpp) filters stale or previously rejected suggestions. |

The box decoder expects coordinates already decoded by the model or an
adapter. Tokenization and model-specific prompt encoding belong to the
adapter. Host decoding works with results from either execution provider.
A device-resident result needs an explicit download before host processing.
No prediction modifies a human annotation.

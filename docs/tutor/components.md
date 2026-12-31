# Installed C++ components

[Install](install.md) · [Module guide](modules.md) · [Workflows](workflows.md) · [Build options](build.md)

The full CPU build exports **179 targets**. Enabling CUDA adds two more. Follow the links to inspect all 366 public headers. The 27 targets marked **Portable** are included by the portable preset. Other targets require a custom selection or a full build. See [SDK requirements](build.md) before configuring.

Use the name in the first column with `find_package`. Prefix the same name with `didpix::` when linking. Only providers needed by that selection are resolved.

[ann](#ann) · [apps](#apps) · [buf](#buf) · [data](#data) · [eval](#eval) · [fmt](#fmt) · [geo](#geo) · [img](#img) · [io](#io) · [mask](#mask) · [media](#media) · [model](#model) · [pipe](#pipe) · [predict](#predict) · [raster](#raster) · [scene](#scene) · [tensor](#tensor)

## ann

| Component | Build | Public headers |
| --- | --- | --- |
| `ann.attr` | Custom | [attr.hpp](../../modules/ann/include/didpix/ann/attr.hpp) |
| `ann.coverage` | Custom | [coverage.hpp](../../modules/ann/include/didpix/ann/coverage.hpp) |
| `ann.edit` | Custom | [edit.hpp](../../modules/ann/include/didpix/ann/edit.hpp) |
| `ann.object` | Custom | [object.hpp](../../modules/ann/include/didpix/ann/object.hpp) |
| `ann.policy` | Custom | [policy.hpp](../../modules/ann/include/didpix/ann/policy.hpp) |
| `ann.proposal` | Custom | [proposal.hpp](../../modules/ann/include/didpix/ann/proposal.hpp) |
| `ann.review` | Custom | [review.hpp](../../modules/ann/include/didpix/ann/review.hpp) |
| `ann.revision` | Custom | [revision.hpp](../../modules/ann/include/didpix/ann/revision.hpp) |
| `ann.schema` | Custom | [schema.hpp](../../modules/ann/include/didpix/ann/schema.hpp) |
| `ann.shape` | Custom | [shape.hpp](../../modules/ann/include/didpix/ann/shape.hpp) |
| `ann.track` | Custom | [track.hpp](../../modules/ann/include/didpix/ann/track.hpp) |
| `ann.visibility` | Custom | [visibility.hpp](../../modules/ann/include/didpix/ann/visibility.hpp) |

## apps

| Component | Build | Public headers |
| --- | --- | --- |
| `apps.annotator` | Custom | [annotator.hpp](../../apps/annotator/include/didpix/apps/annotator.hpp) · [view.hpp](../../apps/annotator/include/didpix/apps/annotator/view.hpp) · [gallery.hpp](../../apps/annotator/include/didpix/apps/annotator/gallery.hpp) · [schema.hpp](../../apps/annotator/include/didpix/apps/annotator/schema.hpp) · [labels.hpp](../../apps/annotator/include/didpix/apps/annotator/labels.hpp) · [boxes.hpp](../../apps/annotator/include/didpix/apps/annotator/boxes.hpp) · [polys.hpp](../../apps/annotator/include/didpix/apps/annotator/polys.hpp) · [pose.hpp](../../apps/annotator/include/didpix/apps/annotator/pose.hpp) · [brush.hpp](../../apps/annotator/include/didpix/apps/annotator/brush.hpp) · [tiles.hpp](../../apps/annotator/include/didpix/apps/annotator/tiles.hpp) · [track.hpp](../../apps/annotator/include/didpix/apps/annotator/track.hpp) · [spatial.hpp](../../apps/annotator/include/didpix/apps/annotator/spatial.hpp) · [edit.hpp](../../apps/annotator/include/didpix/apps/annotator/edit.hpp) · [draft.hpp](../../apps/annotator/include/didpix/apps/annotator/draft.hpp) |
| `apps.augmentor` | Custom | [augmentor.hpp](../../apps/augmentor/include/didpix/apps/augmentor.hpp) · [recipe.hpp](../../apps/augmentor/include/didpix/apps/augmentor/recipe.hpp) · [sample.hpp](../../apps/augmentor/include/didpix/apps/augmentor/sample.hpp) · [replay.hpp](../../apps/augmentor/include/didpix/apps/augmentor/replay.hpp) · [image.hpp](../../apps/augmentor/include/didpix/apps/augmentor/image.hpp) · [labels.hpp](../../apps/augmentor/include/didpix/apps/augmentor/labels.hpp) · [policy.hpp](../../apps/augmentor/include/didpix/apps/augmentor/policy.hpp) · [report.hpp](../../apps/augmentor/include/didpix/apps/augmentor/report.hpp) · [batch.hpp](../../apps/augmentor/include/didpix/apps/augmentor/batch.hpp) · [spatial.hpp](../../apps/augmentor/include/didpix/apps/augmentor/spatial.hpp) · [dropout.hpp](../../apps/augmentor/include/didpix/apps/augmentor/dropout.hpp) · [synthetic.hpp](../../apps/augmentor/include/didpix/apps/augmentor/synthetic.hpp) · [export.hpp](../../apps/augmentor/include/didpix/apps/augmentor/export.hpp) |
| `apps.autolabel` | Custom | [autolabel.hpp](../../apps/autolabel/include/didpix/apps/autolabel.hpp) · [saved.hpp](../../apps/autolabel/include/didpix/apps/autolabel/saved.hpp) · [scope.hpp](../../apps/autolabel/include/didpix/apps/autolabel/scope.hpp) · [profile.hpp](../../apps/autolabel/include/didpix/apps/autolabel/profile.hpp) · [evidence.hpp](../../apps/autolabel/include/didpix/apps/autolabel/evidence.hpp) · [inbox.hpp](../../apps/autolabel/include/didpix/apps/autolabel/inbox.hpp) · [decide.hpp](../../apps/autolabel/include/didpix/apps/autolabel/decide.hpp) · [filter.hpp](../../apps/autolabel/include/didpix/apps/autolabel/filter.hpp) · [prompt.hpp](../../apps/autolabel/include/didpix/apps/autolabel/prompt.hpp) · [run.hpp](../../apps/autolabel/include/didpix/apps/autolabel/run.hpp) · [spatial.hpp](../../apps/autolabel/include/didpix/apps/autolabel/spatial.hpp) · [track.hpp](../../apps/autolabel/include/didpix/apps/autolabel/track.hpp) · [batch.hpp](../../apps/autolabel/include/didpix/apps/autolabel/batch.hpp) · [local.hpp](../../apps/autolabel/include/didpix/apps/autolabel/local.hpp) · [tiles.hpp](../../apps/autolabel/include/didpix/apps/autolabel/tiles.hpp) |
| `apps.benchmark` | Custom | [benchmark.hpp](../../apps/benchmark/include/didpix/apps/benchmark.hpp) · [saved.hpp](../../apps/benchmark/include/didpix/apps/benchmark/saved.hpp) · [spec.hpp](../../apps/benchmark/include/didpix/apps/benchmark/spec.hpp) · [workload.hpp](../../apps/benchmark/include/didpix/apps/benchmark/workload.hpp) · [plan.hpp](../../apps/benchmark/include/didpix/apps/benchmark/plan.hpp) · [trace.hpp](../../apps/benchmark/include/didpix/apps/benchmark/trace.hpp) · [memory.hpp](../../apps/benchmark/include/didpix/apps/benchmark/memory.hpp) · [stats.hpp](../../apps/benchmark/include/didpix/apps/benchmark/stats.hpp) · [check.hpp](../../apps/benchmark/include/didpix/apps/benchmark/check.hpp) · [run.hpp](../../apps/benchmark/include/didpix/apps/benchmark/run.hpp) · [compare.hpp](../../apps/benchmark/include/didpix/apps/benchmark/compare.hpp) · [report.hpp](../../apps/benchmark/include/didpix/apps/benchmark/report.hpp) · [model.hpp](../../apps/benchmark/include/didpix/apps/benchmark/model.hpp) · [pipeline.hpp](../../apps/benchmark/include/didpix/apps/benchmark/pipeline.hpp) |
| `apps.cleaner` | Custom | [cleaner.hpp](../../apps/cleaner/include/didpix/apps/cleaner.hpp) · [quality.hpp](../../apps/cleaner/include/didpix/apps/cleaner/quality.hpp) · [duplicates.hpp](../../apps/cleaner/include/didpix/apps/cleaner/duplicates.hpp) · [keep.hpp](../../apps/cleaner/include/didpix/apps/cleaner/keep.hpp) · [quarantine.hpp](../../apps/cleaner/include/didpix/apps/cleaner/quarantine.hpp) · [spatial.hpp](../../apps/cleaner/include/didpix/apps/cleaner/spatial.hpp) · [correct.hpp](../../apps/cleaner/include/didpix/apps/cleaner/correct.hpp) · [encode.hpp](../../apps/cleaner/include/didpix/apps/cleaner/encode.hpp) · [verify.hpp](../../apps/cleaner/include/didpix/apps/cleaner/verify.hpp) · [batch.hpp](../../apps/cleaner/include/didpix/apps/cleaner/batch.hpp) |
| `apps.converter` | Custom | [converter.hpp](../../apps/converter/include/didpix/apps/converter.hpp) · [profile.hpp](../../apps/converter/include/didpix/apps/converter/profile.hpp) · [mapping.hpp](../../apps/converter/include/didpix/apps/converter/mapping.hpp) · [source.hpp](../../apps/converter/include/didpix/apps/converter/source.hpp) · [detect.hpp](../../apps/converter/include/didpix/apps/converter/detect.hpp) · [plan.hpp](../../apps/converter/include/didpix/apps/converter/plan.hpp) · [stage.hpp](../../apps/converter/include/didpix/apps/converter/stage.hpp) · [verify.hpp](../../apps/converter/include/didpix/apps/converter/verify.hpp) · [batch.hpp](../../apps/converter/include/didpix/apps/converter/batch.hpp) · [local.hpp](../../apps/converter/include/didpix/apps/converter/local.hpp) |
| `apps.debugger` | Custom | [debugger.hpp](../../apps/debugger/include/didpix/apps/debugger.hpp) · [session.hpp](../../apps/debugger/include/didpix/apps/debugger/session.hpp) · [capture.hpp](../../apps/debugger/include/didpix/apps/debugger/capture.hpp) · [timeline.hpp](../../apps/debugger/include/didpix/apps/debugger/timeline.hpp) · [object.hpp](../../apps/debugger/include/didpix/apps/debugger/object.hpp) · [filter.hpp](../../apps/debugger/include/didpix/apps/debugger/filter.hpp) · [coords.hpp](../../apps/debugger/include/didpix/apps/debugger/coords.hpp) · [spatial.hpp](../../apps/debugger/include/didpix/apps/debugger/spatial.hpp) · [diff.hpp](../../apps/debugger/include/didpix/apps/debugger/diff.hpp) · [branch.hpp](../../apps/debugger/include/didpix/apps/debugger/branch.hpp) · [replay.hpp](../../apps/debugger/include/didpix/apps/debugger/replay.hpp) · [case.hpp](../../apps/debugger/include/didpix/apps/debugger/case.hpp) · [report.hpp](../../apps/debugger/include/didpix/apps/debugger/report.hpp) |
| `apps.doctor` | Custom | [doctor.hpp](../../apps/doctor/include/didpix/apps/doctor.hpp) · [report.hpp](../../apps/doctor/include/didpix/apps/doctor/report.hpp) · [files.hpp](../../apps/doctor/include/didpix/apps/doctor/files.hpp) · [labels.hpp](../../apps/doctor/include/didpix/apps/doctor/labels.hpp) · [shapes.hpp](../../apps/doctor/include/didpix/apps/doctor/shapes.hpp) · [spatial.hpp](../../apps/doctor/include/didpix/apps/doctor/spatial.hpp) · [leaks.hpp](../../apps/doctor/include/didpix/apps/doctor/leaks.hpp) · [baseline.hpp](../../apps/doctor/include/didpix/apps/doctor/baseline.hpp) · [repair.hpp](../../apps/doctor/include/didpix/apps/doctor/repair.hpp) |
| `apps.evaluator` | Custom | [evaluator.hpp](../../apps/evaluator/include/didpix/apps/evaluator.hpp) · [roster.hpp](../../apps/evaluator/include/didpix/apps/evaluator/roster.hpp) · [protocol.hpp](../../apps/evaluator/include/didpix/apps/evaluator/protocol.hpp) · [evidence.hpp](../../apps/evaluator/include/didpix/apps/evaluator/evidence.hpp) · [detect.hpp](../../apps/evaluator/include/didpix/apps/evaluator/detect.hpp) · [curve.hpp](../../apps/evaluator/include/didpix/apps/evaluator/curve.hpp) · [confusion.hpp](../../apps/evaluator/include/didpix/apps/evaluator/confusion.hpp) · [segment.hpp](../../apps/evaluator/include/didpix/apps/evaluator/segment.hpp) · [depth.hpp](../../apps/evaluator/include/didpix/apps/evaluator/depth.hpp) · [pose.hpp](../../apps/evaluator/include/didpix/apps/evaluator/pose.hpp) · [track.hpp](../../apps/evaluator/include/didpix/apps/evaluator/track.hpp) · [slice.hpp](../../apps/evaluator/include/didpix/apps/evaluator/slice.hpp) · [threshold.hpp](../../apps/evaluator/include/didpix/apps/evaluator/threshold.hpp) · [compare.hpp](../../apps/evaluator/include/didpix/apps/evaluator/compare.hpp) |
| `apps.explorer` | Custom | [explorer.hpp](../../apps/explorer/include/didpix/apps/explorer.hpp) · [page.hpp](../../apps/explorer/include/didpix/apps/explorer/page.hpp) · [inventory.hpp](../../apps/explorer/include/didpix/apps/explorer/inventory.hpp) · [preview.hpp](../../apps/explorer/include/didpix/apps/explorer/preview.hpp) · [search.hpp](../../apps/explorer/include/didpix/apps/explorer/search.hpp) · [handoff.hpp](../../apps/explorer/include/didpix/apps/explorer/handoff.hpp) |
| `apps.inference` | Custom | [inference.hpp](../../apps/inference/include/didpix/apps/inference.hpp) · [source.hpp](../../apps/inference/include/didpix/apps/inference/source.hpp) · [sample.hpp](../../apps/inference/include/didpix/apps/inference/sample.hpp) · [stream.hpp](../../apps/inference/include/didpix/apps/inference/stream.hpp) · [timing.hpp](../../apps/inference/include/didpix/apps/inference/timing.hpp) · [run.hpp](../../apps/inference/include/didpix/apps/inference/run.hpp) · [tune.hpp](../../apps/inference/include/didpix/apps/inference/tune.hpp) · [tiles.hpp](../../apps/inference/include/didpix/apps/inference/tiles.hpp) · [compare.hpp](../../apps/inference/include/didpix/apps/inference/compare.hpp) · [overlay.hpp](../../apps/inference/include/didpix/apps/inference/overlay.hpp) · [spatial.hpp](../../apps/inference/include/didpix/apps/inference/spatial.hpp) · [evidence.hpp](../../apps/inference/include/didpix/apps/inference/evidence.hpp) · [handoff.hpp](../../apps/inference/include/didpix/apps/inference/handoff.hpp) |
| `apps.inspector` | Custom | [inspector.hpp](../../apps/inspector/include/didpix/apps/inspector.hpp) · [artifact.hpp](../../apps/inspector/include/didpix/apps/inspector/artifact.hpp) · [files.hpp](../../apps/inspector/include/didpix/apps/inspector/files.hpp) · [ports.hpp](../../apps/inspector/include/didpix/apps/inspector/ports.hpp) · [graph.hpp](../../apps/inspector/include/didpix/apps/inspector/graph.hpp) · [quant.hpp](../../apps/inspector/include/didpix/apps/inspector/quant.hpp) · [memory.hpp](../../apps/inspector/include/didpix/apps/inspector/memory.hpp) · [adapter.hpp](../../apps/inspector/include/didpix/apps/inspector/adapter.hpp) · [spatial.hpp](../../apps/inspector/include/didpix/apps/inspector/spatial.hpp) · [compat.hpp](../../apps/inspector/include/didpix/apps/inspector/compat.hpp) · [trial.hpp](../../apps/inspector/include/didpix/apps/inspector/trial.hpp) · [parity.hpp](../../apps/inspector/include/didpix/apps/inspector/parity.hpp) · [report.hpp](../../apps/inspector/include/didpix/apps/inspector/report.hpp) |
| `apps.playground` | Custom | [playground.hpp](../../apps/playground/include/didpix/apps/playground.hpp) · [recipe.hpp](../../apps/playground/include/didpix/apps/playground/recipe.hpp) · [plan.hpp](../../apps/playground/include/didpix/apps/playground/plan.hpp) · [run.hpp](../../apps/playground/include/didpix/apps/playground/run.hpp) · [preview.hpp](../../apps/playground/include/didpix/apps/playground/preview.hpp) · [diff.hpp](../../apps/playground/include/didpix/apps/playground/diff.hpp) · [labels.hpp](../../apps/playground/include/didpix/apps/playground/labels.hpp) · [spatial.hpp](../../apps/playground/include/didpix/apps/playground/spatial.hpp) · [align.hpp](../../apps/playground/include/didpix/apps/playground/align.hpp) · [preset.hpp](../../apps/playground/include/didpix/apps/playground/preset.hpp) · [export.hpp](../../apps/playground/include/didpix/apps/playground/export.hpp) · [batch.hpp](../../apps/playground/include/didpix/apps/playground/batch.hpp) · [output.hpp](../../apps/playground/include/didpix/apps/playground/output.hpp) |
| `apps.probe` | Custom | [probe.hpp](../../apps/probe/include/didpix/apps/probe.hpp) · [target.hpp](../../apps/probe/include/didpix/apps/probe/target.hpp) · [capture.hpp](../../apps/probe/include/didpix/apps/probe/capture.hpp) · [layout.hpp](../../apps/probe/include/didpix/apps/probe/layout.hpp) · [geometry.hpp](../../apps/probe/include/didpix/apps/probe/geometry.hpp) · [affine.hpp](../../apps/probe/include/didpix/apps/probe/affine.hpp) · [infer.hpp](../../apps/probe/include/didpix/apps/probe/infer.hpp) · [diff.hpp](../../apps/probe/include/didpix/apps/probe/diff.hpp) · [spatial.hpp](../../apps/probe/include/didpix/apps/probe/spatial.hpp) · [profile.hpp](../../apps/probe/include/didpix/apps/probe/profile.hpp) · [check.hpp](../../apps/probe/include/didpix/apps/probe/check.hpp) · [export.hpp](../../apps/probe/include/didpix/apps/probe/export.hpp) · [report.hpp](../../apps/probe/include/didpix/apps/probe/report.hpp) |
| `apps.review` | Custom | [review.hpp](../../apps/review/include/didpix/apps/review.hpp) · [scope.hpp](../../apps/review/include/didpix/apps/review/scope.hpp) · [budget.hpp](../../apps/review/include/didpix/apps/review/budget.hpp) · [rank.hpp](../../apps/review/include/didpix/apps/review/rank.hpp) · [queue.hpp](../../apps/review/include/didpix/apps/review/queue.hpp) · [resume.hpp](../../apps/review/include/didpix/apps/review/resume.hpp) · [match.hpp](../../apps/review/include/didpix/apps/review/match.hpp) · [spatial.hpp](../../apps/review/include/didpix/apps/review/spatial.hpp) · [passes.hpp](../../apps/review/include/didpix/apps/review/passes.hpp) · [decision.hpp](../../apps/review/include/didpix/apps/review/decision.hpp) · [audit.hpp](../../apps/review/include/didpix/apps/review/audit.hpp) · [stats.hpp](../../apps/review/include/didpix/apps/review/stats.hpp) · [rules.hpp](../../apps/review/include/didpix/apps/review/rules.hpp) |
| `apps.splitter` | Custom | [splitter.hpp](../../apps/splitter/include/didpix/apps/splitter.hpp) · [targets.hpp](../../apps/splitter/include/didpix/apps/splitter/targets.hpp) · [groups.hpp](../../apps/splitter/include/didpix/apps/splitter/groups.hpp) · [locks.hpp](../../apps/splitter/include/didpix/apps/splitter/locks.hpp) · [random.hpp](../../apps/splitter/include/didpix/apps/splitter/random.hpp) · [balance.hpp](../../apps/splitter/include/didpix/apps/splitter/balance.hpp) · [time.hpp](../../apps/splitter/include/didpix/apps/splitter/time.hpp) · [allocate.hpp](../../apps/splitter/include/didpix/apps/splitter/allocate.hpp) · [report.hpp](../../apps/splitter/include/didpix/apps/splitter/report.hpp) |

## buf

| Component | Build | Public headers |
| --- | --- | --- |
| `buf` | Portable | [buf.hpp](../../modules/buf/include/didpix/buf.hpp) · [size.hpp](../../modules/buf/include/didpix/buf/size.hpp) · [view.hpp](../../modules/buf/include/didpix/buf/view.hpp) · [access.hpp](../../modules/buf/include/didpix/buf/access.hpp) · [batch.hpp](../../modules/buf/include/didpix/buf/batch.hpp) |

## data

| Component | Build | Public headers |
| --- | --- | --- |
| `data.change` | Custom | [change.hpp](../../modules/data/include/didpix/data/change.hpp) |
| `data.diff` | Custom | [diff.hpp](../../modules/data/include/didpix/data/diff.hpp) |
| `data.group` | Custom | [group.hpp](../../modules/data/include/didpix/data/group.hpp) |
| `data.lineage` | Custom | [lineage.hpp](../../modules/data/include/didpix/data/lineage.hpp) |
| `data.sample` | Custom | [sample.hpp](../../modules/data/include/didpix/data/sample.hpp) |
| `data.select` | Custom | [select.hpp](../../modules/data/include/didpix/data/select.hpp) |
| `data.snapshot` | Custom | [snapshot.hpp](../../modules/data/include/didpix/data/snapshot.hpp) |
| `data.split` | Custom | [split.hpp](../../modules/data/include/didpix/data/split.hpp) |
| `data.stats` | Custom | [stats.hpp](../../modules/data/include/didpix/data/stats.hpp) |

## eval

| Component | Build | Public headers |
| --- | --- | --- |
| `eval.compare` | Custom | [compare.hpp](../../modules/eval/include/didpix/eval/compare.hpp) |
| `eval.confusion` | Custom | [confusion.hpp](../../modules/eval/include/didpix/eval/confusion.hpp) |
| `eval.curve` | Custom | [curve.hpp](../../modules/eval/include/didpix/eval/curve.hpp) |
| `eval.depth` | Custom | [depth.hpp](../../modules/eval/include/didpix/eval/depth.hpp) |
| `eval.match` | Custom | [match.hpp](../../modules/eval/include/didpix/eval/match.hpp) |
| `eval.metric` | Custom | [metric.hpp](../../modules/eval/include/didpix/eval/metric.hpp) |
| `eval.overlap` | Custom | [overlap.hpp](../../modules/eval/include/didpix/eval/overlap.hpp) |
| `eval.pose` | Custom | [pose.hpp](../../modules/eval/include/didpix/eval/pose.hpp) |
| `eval.segment` | Custom | [segment.hpp](../../modules/eval/include/didpix/eval/segment.hpp) |
| `eval.slice` | Custom | [slice.hpp](../../modules/eval/include/didpix/eval/slice.hpp) |
| `eval.threshold` | Custom | [threshold.hpp](../../modules/eval/include/didpix/eval/threshold.hpp) |
| `eval.track` | Custom | [track.hpp](../../modules/eval/include/didpix/eval/track.hpp) |

## fmt

| Component | Build | Public headers |
| --- | --- | --- |
| `fmt.coco` | Custom | [coco.hpp](../../modules/fmt/include/didpix/fmt/coco.hpp) |
| `fmt.custom` | Custom | [custom.hpp](../../modules/fmt/include/didpix/fmt/custom.hpp) |
| `fmt.cvat` | Custom | [cvat.hpp](../../modules/fmt/include/didpix/fmt/cvat.hpp) |
| `fmt.ids` | Custom | [ids.hpp](../../modules/fmt/include/didpix/fmt/ids.hpp) |
| `fmt.kitti` | Custom | [kitti.hpp](../../modules/fmt/include/didpix/fmt/kitti.hpp) |
| `fmt.labelme` | Custom | [labelme.hpp](../../modules/fmt/include/didpix/fmt/labelme.hpp) |
| `fmt.layout` | Custom | [layout.hpp](../../modules/fmt/include/didpix/fmt/layout.hpp) |
| `fmt.loss` | Custom | [loss.hpp](../../modules/fmt/include/didpix/fmt/loss.hpp) |
| `fmt.nus` | Custom | [nus.hpp](../../modules/fmt/include/didpix/fmt/nus.hpp) |
| `fmt.oid` | Custom | [oid.hpp](../../modules/fmt/include/didpix/fmt/oid.hpp) |
| `fmt.openlabel` | Custom | [openlabel.hpp](../../modules/fmt/include/didpix/fmt/openlabel.hpp) |
| `fmt.profile` | Custom | [profile.hpp](../../modules/fmt/include/didpix/fmt/profile.hpp) |
| `fmt.record` | Custom | [record.hpp](../../modules/fmt/include/didpix/fmt/record.hpp) |
| `fmt.rle` | Custom | [rle.hpp](../../modules/fmt/include/didpix/fmt/rle.hpp) |
| `fmt.sidecar` | Custom | [sidecar.hpp](../../modules/fmt/include/didpix/fmt/sidecar.hpp) |
| `fmt.tf` | Custom | [tf.hpp](../../modules/fmt/include/didpix/fmt/tf.hpp) |
| `fmt.voc` | Custom | [voc.hpp](../../modules/fmt/include/didpix/fmt/voc.hpp) |
| `fmt.yolo` | Custom | [yolo.hpp](../../modules/fmt/include/didpix/fmt/yolo.hpp) |
| `fmt.yolo_txt` | Custom | [yolo_txt.hpp](../../modules/fmt/include/didpix/fmt/yolo_txt.hpp) |

## geo

| Component | Build | Public headers |
| --- | --- | --- |
| `geo.boxes` | Portable | [boxes.hpp](../../modules/geo/include/didpix/geo/boxes.hpp) |
| `geo.camera` | Custom | [camera.hpp](../../modules/geo/include/didpix/geo/camera.hpp) |
| `geo.coords` | Portable | [coords.hpp](../../modules/geo/include/didpix/geo/coords.hpp) |
| `geo.cuboids` | Custom | [cuboids.hpp](../../modules/geo/include/didpix/geo/cuboids.hpp) |
| `geo.frames` | Portable | [frames.hpp](../../modules/geo/include/didpix/geo/frames.hpp) |
| `geo.grid` | Custom | [grid.hpp](../../modules/geo/include/didpix/geo/grid.hpp) |
| `geo.maps` | Portable | [maps.hpp](../../modules/geo/include/didpix/geo/maps.hpp) |
| `geo.mesh` | Custom | [mesh.hpp](../../modules/geo/include/didpix/geo/mesh.hpp) |
| `geo.obb` | Custom | [obb.hpp](../../modules/geo/include/didpix/geo/obb.hpp) |
| `geo.paths` | Custom | [paths.hpp](../../modules/geo/include/didpix/geo/paths.hpp) |
| `geo.polys` | Custom | [polys.hpp](../../modules/geo/include/didpix/geo/polys.hpp) |
| `geo.pred` | Custom | [pred.hpp](../../modules/geo/include/didpix/geo/pred.hpp) |
| `geo.warp` | Custom | [warp.hpp](../../modules/geo/include/didpix/geo/warp.hpp) |

## img

| Component | Build | Public headers |
| --- | --- | --- |
| `img.blend` | Custom | [blend.hpp](../../modules/img/include/didpix/img/blend.hpp) |
| `img.color` | Custom | [color.hpp](../../modules/img/include/didpix/img/color.hpp) |
| `img.edge` | Custom | [edge.hpp](../../modules/img/include/didpix/img/edge.hpp) |
| `img.filter` | Custom | [filter.hpp](../../modules/img/include/didpix/img/filter.hpp) |
| `img.hash` | Custom | [hash.hpp](../../modules/img/include/didpix/img/hash.hpp) |
| `img.hist` | Custom | [hist.hpp](../../modules/img/include/didpix/img/hist.hpp) |
| `img.morph` | Custom | [morph.hpp](../../modules/img/include/didpix/img/morph.hpp) |
| `img.prep` | Custom | [prep.hpp](../../modules/img/include/didpix/img/prep.hpp) · [pack.hpp](../../modules/img/include/didpix/img/pack.hpp) |
| `img.quality` | Custom | [quality.hpp](../../modules/img/include/didpix/img/quality.hpp) |
| `img.tone` | Custom | [tone.hpp](../../modules/img/include/didpix/img/tone.hpp) |
| `img.view` | Custom | [view.hpp](../../modules/img/include/didpix/img/view.hpp) |
| `img.warp` | Custom | [warp.hpp](../../modules/img/include/didpix/img/warp.hpp) |

## io

| Component | Build | Public headers |
| --- | --- | --- |
| `io.atomic` | Portable | [atomic.hpp](../../modules/io/include/didpix/io/atomic.hpp) |
| `io.file` | Portable | [file.hpp](../../modules/io/include/didpix/io/file.hpp) |
| `io.range` | Portable | [range.hpp](../../modules/io/include/didpix/io/range.hpp) |
| `io.reader` | Portable | [reader.hpp](../../modules/io/include/didpix/io/reader.hpp) |
| `io.stream` | Portable | [stream.hpp](../../modules/io/include/didpix/io/stream.hpp) |

## mask

| Component | Build | Public headers |
| --- | --- | --- |
| `mask.components` | Portable | [components.hpp](../../modules/mask/include/didpix/mask/components.hpp) |
| `mask.dense` | Portable | [dense.hpp](../../modules/mask/include/didpix/mask/dense.hpp) |
| `mask.edit` | Portable | [edit.hpp](../../modules/mask/include/didpix/mask/edit.hpp) |
| `mask.measure` | Portable | [measure.hpp](../../modules/mask/include/didpix/mask/measure.hpp) |
| `mask.ops` | Portable | [ops.hpp](../../modules/mask/include/didpix/mask/ops.hpp) |
| `mask.overlap` | Portable | [overlap.hpp](../../modules/mask/include/didpix/mask/overlap.hpp) |
| `mask.regions` | Portable | [regions.hpp](../../modules/mask/include/didpix/mask/regions.hpp) |
| `mask.runs` | Portable | [runs.hpp](../../modules/mask/include/didpix/mask/runs.hpp) |
| `mask.tiles` | Portable | [tiles.hpp](../../modules/mask/include/didpix/mask/tiles.hpp) |

## media

| Component | Build | Public headers |
| --- | --- | --- |
| `media.array` | Custom | [array.hpp](../../modules/media/include/didpix/media/array.hpp) |
| `media.cloud` | Custom | [cloud.hpp](../../modules/media/include/didpix/media/cloud.hpp) |
| `media.depth` | Custom | [depth.hpp](../../modules/media/include/didpix/media/depth.hpp) |
| `media.image` | Custom | [image.hpp](../../modules/media/include/didpix/media/image.hpp) |
| `media.live` | Custom | [live.hpp](../../modules/media/include/didpix/media/live.hpp) |
| `media.mesh` | Custom | [mesh.hpp](../../modules/media/include/didpix/media/mesh.hpp) |
| `media.meta` | Custom | [meta.hpp](../../modules/media/include/didpix/media/meta.hpp) |
| `media.probe` | Custom | [probe.hpp](../../modules/media/include/didpix/media/probe.hpp) · [encoded.hpp](../../modules/media/include/didpix/media/encoded.hpp) |
| `media.seq` | Custom | [seq.hpp](../../modules/media/include/didpix/media/seq.hpp) |
| `media.tiff` | Custom | [tiff.hpp](../../modules/media/include/didpix/media/tiff.hpp) |
| `media.time` | Custom | [time.hpp](../../modules/media/include/didpix/media/time.hpp) |
| `media.video` | Custom | [video.hpp](../../modules/media/include/didpix/media/video.hpp) |
| `media.volume` | Custom | [volume.hpp](../../modules/media/include/didpix/media/volume.hpp) |

## model

| Component | Build | Public headers |
| --- | --- | --- |
| `model.backend` | Custom | [backend.hpp](../../modules/model/include/didpix/model/backend.hpp) |
| `model.batch` | Custom | [batch.hpp](../../modules/model/include/didpix/model/batch.hpp) |
| `model.bind` | Custom | [bind.hpp](../../modules/model/include/didpix/model/bind.hpp) |
| `model.compat` | Custom | [compat.hpp](../../modules/model/include/didpix/model/compat.hpp) |
| `model.cuda` | CUDA | [cuda.hpp](../../modules/model/include/didpix/model/cuda.hpp) |
| `model.graph` | Custom | [graph.hpp](../../modules/model/include/didpix/model/graph.hpp) |
| `model.inspect` | Custom | [inspect.hpp](../../modules/model/include/didpix/model/inspect.hpp) |
| `model.meta` | Custom | [meta.hpp](../../modules/model/include/didpix/model/meta.hpp) |
| `model.run` | Custom | [run.hpp](../../modules/model/include/didpix/model/run.hpp) · [invocation.hpp](../../modules/model/include/didpix/model/invocation.hpp) |
| `model.session` | Custom | [session.hpp](../../modules/model/include/didpix/model/session.hpp) |
| `model.signature` | Custom | [signature.hpp](../../modules/model/include/didpix/model/signature.hpp) |

## pipe

| Component | Build | Public headers |
| --- | --- | --- |
| `pipe.batch` | Custom | [batch.hpp](../../modules/pipe/include/didpix/pipe/batch.hpp) |
| `pipe.graph` | Custom | [graph.hpp](../../modules/pipe/include/didpix/pipe/graph.hpp) |
| `pipe.image` | Custom | [image.hpp](../../modules/pipe/include/didpix/pipe/image.hpp) |
| `pipe.labels` | Custom | [labels.hpp](../../modules/pipe/include/didpix/pipe/labels.hpp) |
| `pipe.map` | Custom | [map.hpp](../../modules/pipe/include/didpix/pipe/map.hpp) |
| `pipe.plan` | Custom | [plan.hpp](../../modules/pipe/include/didpix/pipe/plan.hpp) |
| `pipe.replay` | Custom | [replay.hpp](../../modules/pipe/include/didpix/pipe/replay.hpp) |
| `pipe.run` | Custom | [run.hpp](../../modules/pipe/include/didpix/pipe/run.hpp) |
| `pipe.sample` | Custom | [sample.hpp](../../modules/pipe/include/didpix/pipe/sample.hpp) |
| `pipe.spatial` | Custom | [spatial.hpp](../../modules/pipe/include/didpix/pipe/spatial.hpp) |
| `pipe.trace` | Custom | [trace.hpp](../../modules/pipe/include/didpix/pipe/trace.hpp) |

## predict

| Component | Build | Public headers |
| --- | --- | --- |
| `predict.batch` | Custom | [batch.hpp](../../modules/predict/include/didpix/predict/batch.hpp) |
| `predict.classify` | Custom | [classify.hpp](../../modules/predict/include/didpix/predict/classify.hpp) |
| `predict.contract` | Custom | [contract.hpp](../../modules/predict/include/didpix/predict/contract.hpp) |
| `predict.detect` | Custom | [detect.hpp](../../modules/predict/include/didpix/predict/detect.hpp) |
| `predict.local` | Custom | [local.hpp](../../modules/predict/include/didpix/predict/local.hpp) |
| `predict.map` | Custom | [map.hpp](../../modules/predict/include/didpix/predict/map.hpp) |
| `predict.nms` | Custom | [nms.hpp](../../modules/predict/include/didpix/predict/nms.hpp) |
| `predict.payload` | Custom | [payload.hpp](../../modules/predict/include/didpix/predict/payload.hpp) |
| `predict.prompt` | Custom | [prompt.hpp](../../modules/predict/include/didpix/predict/prompt.hpp) |
| `predict.proposal` | Custom | [proposal.hpp](../../modules/predict/include/didpix/predict/proposal.hpp) |
| `predict.run` | Custom | [run.hpp](../../modules/predict/include/didpix/predict/run.hpp) |
| `predict.sam` | Custom | [sam.hpp](../../modules/predict/include/didpix/predict/sam.hpp) |
| `predict.score` | Custom | [score.hpp](../../modules/predict/include/didpix/predict/score.hpp) |
| `predict.segment` | Custom | [segment.hpp](../../modules/predict/include/didpix/predict/segment.hpp) |
| `predict.spatial` | Custom | [spatial.hpp](../../modules/predict/include/didpix/predict/spatial.hpp) |
| `predict.tiles` | Custom | [tiles.hpp](../../modules/predict/include/didpix/predict/tiles.hpp) |
| `predict.track` | Custom | [track.hpp](../../modules/predict/include/didpix/predict/track.hpp) |

## raster

| Component | Build | Public headers |
| --- | --- | --- |
| `raster.audit` | Custom | [audit.hpp](../../modules/raster/include/didpix/raster/audit.hpp) |
| `raster.contours` | Custom | [contours.hpp](../../modules/raster/include/didpix/raster/contours.hpp) |
| `raster.fill` | Custom | [fill.hpp](../../modules/raster/include/didpix/raster/fill.hpp) |

## scene

| Component | Build | Public headers |
| --- | --- | --- |
| `scene.attr` | Custom | [attr.hpp](../../modules/scene/include/didpix/scene/attr.hpp) |
| `scene.calib` | Custom | [calib.hpp](../../modules/scene/include/didpix/scene/calib.hpp) |
| `scene.clock` | Custom | [clock.hpp](../../modules/scene/include/didpix/scene/clock.hpp) |
| `scene.cloud` | Custom | [cloud.hpp](../../modules/scene/include/didpix/scene/cloud.hpp) |
| `scene.depth` | Custom | [depth.hpp](../../modules/scene/include/didpix/scene/depth.hpp) |
| `scene.mesh` | Custom | [mesh.hpp](../../modules/scene/include/didpix/scene/mesh.hpp) |
| `scene.sensor` | Custom | [sensor.hpp](../../modules/scene/include/didpix/scene/sensor.hpp) |
| `scene.sync` | Custom | [sync.hpp](../../modules/scene/include/didpix/scene/sync.hpp) |
| `scene.volume` | Custom | [volume.hpp](../../modules/scene/include/didpix/scene/volume.hpp) |

## tensor

| Component | Build | Public headers |
| --- | --- | --- |
| `tensor.cast` | Portable | [cast.hpp](../../modules/tensor/include/didpix/tensor/cast.hpp) |
| `tensor.compare` | Portable | [compare.hpp](../../modules/tensor/include/didpix/tensor/compare.hpp) |
| `tensor.copy` | Portable | [copy.hpp](../../modules/tensor/include/didpix/tensor/copy.hpp) |
| `tensor.cuda` | CUDA | [cuda.hpp](../../modules/tensor/include/didpix/tensor/cuda.hpp) |
| `tensor.device` | Portable | [device.hpp](../../modules/tensor/include/didpix/tensor/device.hpp) |
| `tensor.layout` | Portable | [layout.hpp](../../modules/tensor/include/didpix/tensor/layout.hpp) · [size.hpp](../../modules/tensor/include/didpix/tensor/size.hpp) |
| `tensor.quant` | Portable | [quant.hpp](../../modules/tensor/include/didpix/tensor/quant.hpp) · [encode.hpp](../../modules/tensor/include/didpix/tensor/encode.hpp) |
| `tensor.slice` | Portable | [slice.hpp](../../modules/tensor/include/didpix/tensor/slice.hpp) |
| `tensor.view` | Portable | [view.hpp](../../modules/tensor/include/didpix/tensor/view.hpp) |

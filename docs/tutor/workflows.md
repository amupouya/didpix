# Combine C++ workflows

[Tutorial](README.md) · [Workflow reference](../../apps/README.md)

An app is a linkable C++ library. It does not start a graphical interface or
a database. A host owns storage, devices, queues and final publication.
Use the links below for the include path, CMake target and a C++ example
for each workflow.

## Prepare a dataset

1. [Explorer](../../apps/README.md#explorer) pages through a pinned snapshot.
   Follow the continuation even when a page is empty. Keep the selected
   sample keys and revisions.
2. [Doctor](../../apps/README.md#doctor) reports missing files and label
   problems. Recheck a proposed repair against the same source revision.
3. [Cleaner](../../apps/README.md#cleaner) identifies duplicates and stages
   corrected copies. Compare decoded pixels and transformed labels before
   replacing any output.
4. [Splitter](../../apps/README.md#splitter) assigns related samples together.
   Treat a locked holdout as fixed. An exhausted search budget cannot prove
   that no assignment exists.
5. [Converter](../../apps/README.md#converter) maps categories and reports
   representation loss. Verify staged output by reopening it before publication.

For a [local conversion](../../apps/converter/tests/local.cpp), call
`run_local(plans, manifest, mapping, directory, options)` with a fresh path
under an existing parent. Keep exclusive access until publication. A request
for `val/14.txt` produces `labels/val/14.txt` and `identity/val/14.txt.json`.
Both files count toward `options.bytes`. The returned `Batch::bytes` counts
label bytes only. Publish only after `passed()` and a final version check.
On failure, discard the directory created for this run. An existing directory
is never reused.

## Explain a missing detection

Start in [Evaluator](../../apps/README.md#evaluator). Keep the prediction
and ground-truth revisions, sample roster, score threshold and matching
protocol fixed. Select a false negative and send its sample and object
identities to [Review](../../apps/README.md#review). A reviewer can identify
a missed object, a bad label or insufficient evidence.

Apply an approved correction through [Annotator](../../apps/README.md#annotator).
Retain its undo record and a fresh revision. Re-evaluate the **same saved
predictions** against both label revisions. Then hold labels fixed to compare
two models. This keeps corrections separate from model changes.

## Reproduce an unexpected augmentation

Use [Playground](../../apps/README.md#playground) to inspect a deterministic
crop. In [Augmentor](../../apps/README.md#augmentor), record the seed,
resolved choices, settings revision and input identity. If the object
disappears, follow its ID in [Pipeline Debugger](../../apps/README.md#pipeline-debugger).
Find the first stage that clipped the geometry or changed the decision.
Replay with the recorded parameters before changing the visibility policy.
Without a captured checkpoint, mark the value unknown.

## Investigate deployment differences

Check the graph signature, dynamic axes and execution provider in
[Model Inspector](../../apps/README.md#model-inspector). Use
[PixelProbe](../../apps/README.md#pixelprobe) to compare aligned model inputs.
A channel swap or repeated normalization can change every score without a
change in weights. Freeze an accepted capture before trying another runtime.

Run [Inference Playground](../../apps/README.md#inference-playground) with a
prepared worker, the same frames and an explicit output mapping. Compare raw
outputs before postprocessing. Keep the dropped-frame count for live input
and the complete request ledger for an offline batch. Route suggestions to
a reviewer. A prediction alone cannot approve a label.

## Review model suggestions

An editor can open saved predictions on a machine without an inference
runtime. Configure the [AutoLabel library](../../apps/README.md#autolabel)
with `DIDPIX_AUTOLABEL_LOCAL=OFF` for this path.

Suppose two overlapping windows contain the same car and a nearby bicycle.
Restore both windows to source coordinates before suppression. Keep the
winning car, the suppressed row and the bicycle's independent proposal ID.
Change the bicycle threshold on retained rows. If the result requests a
new decode, return to the original output tensor. Ask for a new model run
only if the required observations are unavailable.

When a user adjusts a mask, advance the prompt generation and keep the
encoder features for the same source, crop and preprocessing. Compare each
reply with the current source, even if it contains zero objects. If the user
moved the bicycle while a request was in flight, discard that old reply.

For group review, freeze the selected proposal IDs and preview the changes.
If one target is locked, show the conflict and leave the document untouched.
The reviewer can choose a smaller group and preview it again. Keep the
original model suggestion alongside any correction. A completed inference
run never establishes that an image is a confirmed negative.

The [native workflow test](../../tests/autolabel/run.cpp) follows a prepared
detector through batching, threshold selection, a typed handoff, human
approval and undo. The [resume tests](../../apps/autolabel/tests/batch.cpp)
show how to reconcile a lost receipt without sending a batch twice.

## Compare deployments

Freeze the input manifest and the processing profiles. In [Benchmark](../../apps/benchmark/README.md)
supply a baseline, a candidate and an independently prepared copy of the
baseline. Start with one changing axis. Record every real batch size, including
the tail. Check output parity on a separate pass. When the model itself changes,
attach quality measurements from the same evaluation protocol. Read the
reported exclusions, dropped requests and uncertainty before choosing a device.

## Resume a fixed review budget

1. Use [split locks](../../apps/splitter/tests/locks.cpp) to exclude the
   holdout, then [group](../../apps/splitter/tests/groups.cpp) related captures.
2. Set a [budget](../../apps/review/tests/budget.cpp) before ranking.
   Keep the randomly sampled audit separate from the [ranked queue](../../apps/review/tests/queue.cpp).
3. Store the [resume state](../../apps/review/tests/resume.cpp) with the
   source revision. Reject stale entries on return. Compare confirmed
   issues at [equal cost](../../apps/review/tests/stats.cpp), including time
   spent on deferred decisions.

## Correct a synchronized scene

Pair observations using [sensor time](../../modules/scene/tests/sync.cpp)
and the [calibration](../../modules/scene/tests/calib.cpp) valid at that
instant. Keep source point IDs, coordinate frame and units with the proposal.
Inspect [linked views](../../apps/annotator/tests/spatial.cpp) before applying
a correction. Preserve [manual keyframes](../../apps/annotator/tests/track.cpp)
and review visibility separately for each camera. Use the same
[observations and protocol](../../apps/evaluator/tests/detect.cpp) when
comparing the corrected and original cuboids.

## Extend a split without leaking identities

Follow [lineage](../../modules/data/tests/lineage.cpp) for each new sweep,
crop or augmented copy and retain its original group. Submit the existing
assignments and locks to [Splitter](../../apps/splitter/tests/allocate.cpp).
If an incoming group spans conflicting locked splits, show the
[conflict report](../../apps/splitter/tests/report.cpp) and keep the prior
version. Validate the [resulting split](../../modules/data/tests/split.cpp)
before publishing a new revision.

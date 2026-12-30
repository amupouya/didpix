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

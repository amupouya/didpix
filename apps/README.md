# DidPix workflows

A module provides an operation such as clipping a box. An app decides when
to use that operation and what the result means for a task. A client presents
the result through a terminal, an API or an editor. The host application owns
project persistence, including autosave, conflict checks against saved revisions
and recovery after a restart. Workflows accept inputs in memory.

**Status · dev** — Explorer, Doctor, Converter, Splitter, Cleaner, Annotator, Review, Evaluator, Playground, Augmentor, Pipeline Debugger, PixelProbe, Model Inspector, Inference Playground, AutoLabel and Benchmark are C++20 libraries.

## Explorer

Link `didpix::apps.explorer` and include `<didpix/apps/explorer.hpp>`.
For a selective build set `DIDPIX_COMPONENTS=apps.explorer`. The host supplies
the file inventory, format evidence and access to requested resources.

```cpp
#include <didpix/apps/explorer.hpp>

didpix::data::Selection wide_images(const didpix::data::Snapshot &dataset) {
    namespace explorer = didpix::apps::explorer;
    explorer::Query query{.role = 1, .width = {{1920, 3841}}};
    auto visible = explorer::page(dataset, query, 32);
    return explorer::select(visible);
}
```

This returns just the first page of matches with known widths in [1920, 3841).
Follow `next` even after an empty page. The scan budget may have been reached.
Use `collect` for an explicit full scan of a complete snapshot.
A consumer can reopen a saved `data::Selection` without linking Explorer.

| Operation | Behavior |
| --- | --- |
| [Inventory](explorer/include/didpix/apps/explorer/inventory.hpp) | Compare supplied layout rules, inspect format evidence and apply versioned index updates. Inspect partial read support before importing. |
| [Preview](explorer/include/didpix/apps/explorer/preview.hpp) | Request an image or depth plane. TIFF decodes intersecting blocks. PNG, JPEG and WebP decode a bounded frame. Render with EXIF orientation once. Keep overlays in original coordinates and link sensor views by source ID. |
| [Search](explorer/include/didpix/apps/explorer/search.hpp) | Count classes on a page, compare snapshots and rank perceptual hashes from a selected cohort. A low distance is a candidate for inspection. |
| [Handoff](explorer/include/didpix/apps/explorer/handoff.hpp) | Inspect changed, missing or ambiguous subjects before reusing a queue. |

## Doctor

Link `didpix::apps.doctor` and include `<didpix/apps/doctor.hpp>`. Select
`DIDPIX_COMPONENTS=apps.doctor` to build the workflow independently.
Run only the checks relevant to the supplied evidence.

```cpp
#include <didpix/apps/doctor.hpp>

didpix::apps::doctor::Queue inspect_boxes() {
    namespace doc = didpix::apps::doctor;
    doc::Report report({1, 3});
    didpix::data::Ref sample{{1, 4}, 2};
    doc::Box rows[]{{{2, {9, 1}}, 4, 7, {-2, 1, 6, 5}}};
    didpix::geo::XYXY window{0, 0, 10, 10};
    doc::boxes(report, sample, rows, window);
    auto proposal = doc::preview(report, 0, sample, rows[0], window);
    // The preview retains 75% of the original area. The source remains unchanged.
    return doc::review(report);
}
```

| Operation | Evidence and output |
| --- | --- |
| [Report](doctor/include/didpix/apps/doctor/report.hpp) | Set rule severities, a dataset version and a cohort identifier. Count all findings and retain bounded evidence. |
| [Files](doctor/include/didpix/apps/doctor/files.hpp) | Check paired sidecars and format evidence. Decode supplied PNG, JPEG, WebP or TIFF inputs. Other media require their own checks. |
| [Labels](doctor/include/didpix/apps/doctor/labels.hpp) | Inspect annotation classes and assignment counts. Distinguish missing files, unexamined scopes and explicit negatives. |
| [Shapes](doctor/include/didpix/apps/doctor/shapes.hpp) | Check bounds and minimum area, volume or cell count. Find exact repeated boxes in the same class and document. |
| [Spatial](doctor/include/didpix/apps/doctor/spatial.hpp) | Trace nonfinite points to original IDs. Check pose gaps, calibration validity, units, repeated observations and track continuity. |
| [Leaks](doctor/include/didpix/apps/doctor/leaks.hpp) | Compare supplied byte evidence within fingerprint groups. Inspect existing split constraints and trace conflicts through their witnesses. |
| [Baseline](doctor/include/didpix/apps/doctor/baseline.hpp) | Compare findings by stable location. Only newly added errors count as regressions. A partial comparison cannot pass. |
| [Repair](doctor/include/didpix/apps/doctor/repair.hpp) | Preview clipping and removal of identical repeated assignments. Export a versioned sample queue and keep unbound issues visible. |

A report covers the checks and inputs the host supplies. Pin the cohort and
advance the policy version when thresholds or check settings change. Inspect
`complete()` alongside totals. A limited witness list or interrupted scan cannot
establish a clean result. Use `compare` for like-for-like checks in CI.
The host owns serialization, exit codes, approval and persistence. Doctor has
no write or apply operation.

## Converter

Link `didpix::apps.converter` and include `<didpix/apps/converter.hpp>`.
Use `DIDPIX_COMPONENTS=apps.converter` for a selective build. The integrated
route reads **COCO Instances** and stages **YOLO Detect** text labels plus
a versioned row map. Original images and the source document stay untouched.

This example maps COCO image 13 to sample 113. Class 91 has wire index 1.
The reader must expose an immutable COCO document for the duration of the call.

```cpp
#include <didpix/apps/converter.hpp>

namespace cvt = didpix::apps::converter;

cvt::Plan preview(didpix::io::Reader input) {
    cvt::Source source(input, {10, 7});
    cvt::Mapping classes({3, 1}, {11, 91});
    auto target = didpix::fmt::yolo::profile(didpix::fmt::yolo::Task::detect);
    didpix::fmt::ExportKey key{target.key, {10, 7}, {2, 1}, {3, 1},
                               {4, 1}, {5, 1}, "edges", {{6, 1}}};
    cvt::Image image{{{1, 113}, 2}, 13};
    return cvt::Plan(cvt::detect(source, classes, {image, "13.txt", key}));
}
```

| Step | What to check |
| --- | --- |
| [Profiles](converter/include/didpix/apps/converter/profile.hpp) | Use `profiles()` for exact task, dialect and operation evidence. Pass `fmt::tf::profile(schema)` and `fmt::custom::profile(mapping)` for configured schemas. `adapters_only` requires caller orchestration. |
| [Mapping](converter/include/didpix/apps/converter/mapping.hpp) | Supply the exact class order. Inspect schema changes, resolve splits per object and approve merges explicitly. |
| [Source](converter/include/didpix/apps/converter/source.hpp) | Index once per document. Reuse the source across images. A known empty image produces an empty label with its own identity record. |
| [Detection](converter/include/didpix/apps/converter/detect.hpp) | Inspect tight bounds for occupied mask runs or polygon shells. Replacing a different authored box needs a separate decision. Empty regions block export. |
| [Plan](converter/include/didpix/apps/converter/plan.hpp) | Inspect `report()` and the full `preview().findings()`. Construct a new plan with the original request and only the approved findings. Each changed revision invalidates the approval. |
| [Staging](converter/include/didpix/apps/converter/stage.hpp) | Save both the temporary label bytes and the supplied sidecar. Copy borrowed values before returning. Throw on storage failure. |
| [Verification](converter/include/didpix/apps/converter/verify.hpp) | Reopen both artifacts. A pixel tolerance applies only to box edges. Class, image, row count and object identity checks remain exact. |
| [Batches](converter/include/didpix/apps/converter/batch.hpp) | Call `preflight` for aggregate losses before approval. `run` checks the whole ordered manifest, stages each image and verifies after the final write. |
| [Local files](converter/include/didpix/apps/converter/local.hpp) | Use `run_local` with a new directory under a trusted parent. `verify_local` checks the JSON row map against the plan before measuring label errors. |

For a whole document, call `detect_all(source, classes, make_request, receive, options)`.
The request builder gets the decoded image, including its filename. Return a
`Request` for that same ID. The receiver takes ownership of each `Detection`.
Both callbacks follow catalog ID order. Keep each image's objects in source
order, including when annotations from different images alternate. Discard
all previews if the operation fails. For a sparse selection, use `detect`.

Choose `Bounds::authored` in `Options` when the source bbox is authoritative.
The reader still checks COCO field structure. Converter skips region geometry
and reports each omitted mask or polygon for approval. With the default
`Bounds::region`, a malformed polygon can stop conversion. Inspect the
annotation ID and byte offset in `fmt::coco::Invalid` before correcting the input.

For a single ordered row map, use `run_manifest` with the same arguments as
`run_local`. It creates `labels/` and `identity.v1.jsonl` in a fresh staging
directory. Each line holds the canonical identity for one image, including
negatives. The batch reopens and checks the entire map before verifying label
files. Use `verify_manifest` to recheck the identity file alone. Keep
`run_local` for consumers that need a separate JSON file beside each label set.

Use immutable versions for the source, selection, class mapping, destination
resources, prepared values and sidecar. The host supplies the complete
selection and a fresh staging location. Discard staged files on any exception
or failed verification. Recheck persisted versions before publishing.
The label route leaves category definitions, licenses and dataset metadata
in the original document. The sidecar keeps the source reference, image
attributes, license ID and per-row source and destination IDs.

## Splitter

Link `didpix::apps.splitter` and include `<didpix/apps/splitter.hpp>`.
For an independent build set `DIDPIX_COMPONENTS=apps.splitter`.
This example requests 80/10/10, balances class support and keeps frames
from each video and synchronized camera views together.

```cpp
#include <didpix/apps/splitter.hpp>

namespace split = didpix::apps::splitter;

split::Allocation partition(std::span<const didpix::data::Assignment> rows,
                            std::span<const didpix::data::Membership> links,
                            std::span<const didpix::data::Support> labels) {
    namespace data = didpix::data;
    data::Partition parts[] = {{0}, {1}, {2}};
    split::Weight weights[] = {{0, 8}, {1, 1}, {2, 1}};
    data::Relation hard[] = {data::Relation::video, data::Relation::views};
    data::Rules rules{parts, hard, {}, labels};
    return split::allocate({rows, weights, rules, links},
                           {.seed = 42, .stratified = true});
}
```

Use the full candidate selection, including previous holdout members. Supply
exact sample revisions. The host checks the persisted selection and versions
before saving a proposal. Splitter never changes input records.

| Step | Contract |
| --- | --- |
| [Targets](splitter/include/didpix/apps/splitter/targets.hpp) | Provide one integer weight per partition. Largest remainders conserve the sample count. Use capacity or explicit bans for hard limits. |
| [Groups](splitter/include/didpix/apps/splitter/groups.hpp) | Choose hard relations such as video, drive, scene, location, subject or ancestry. Supply synchronized views or adjacent sweeps as shared memberships. A similarity threshold selects confirmed duplicate memberships at or above the cutoff. Unconfirmed links stay advisory. |
| [Locks](splitter/include/didpix/apps/splitter/locks.hpp) | Populate `previous` for incremental splits. The proposal replaces `assigned`. Default preservation pins prior destinations. With `preserve=false`, explicit locks and closed holdouts still apply. A closed holdout permits no arrivals or departures. |
| [Random](splitter/include/didpix/apps/splitter/random.hpp) | Use a seed to shuffle canonical units. Identical constraints and evidence are repeatable under row reordering. |
| [Balance](splitter/include/didpix/apps/splitter/balance.hpp) | Supply counts per sample and class in a consistent unit. Stratification favors rare labels. Explicit minimum and maximum quotas are hard constraints. |
| [Time](splitter/include/didpix/apps/splitter/time.hpp) | Set `chronological`, give partitions increasing `order` values and supply half-open windows on one clock. Equal ranks allow overlap. The gap uses the same ticks as the windows. |
| [Allocation](splitter/include/didpix/apps/splitter/allocate.hpp) | Search whole units under a placement budget. Inspect `constraints` for proven class or capacity conflicts and counts of rejected choices. |
| [Report](splitter/include/didpix/apps/splitter/report.hpp) | Call `split::report(result)` for achieved shares, class counts and overlapping groups. Inspect `result.check.report()` for violations and changed members. Follow `result.check.components().path(a, b)` for a chain of evidence. |

Check `result.valid()` before applying assignments. `matched` meets integer
sample counts. `approximate` satisfies hard constraints but misses a preferred
share. Class balance is heuristic. `limited` means the placement budget stopped
further search. With no valid proposal, `exhausted` leaves feasibility open,
`infeasible` indicates a proven conflict and `incomplete` indicates missing
time or ancestry evidence. Failed proposals are for diagnosis only.

## Cleaner

Link `didpix::apps.cleaner` and include `<didpix/apps/cleaner.hpp>`.
Select `DIDPIX_COMPONENTS=apps.cleaner` to build this workflow on its own.

The example rotates a three-column image clockwise. The bright pixel and its
unit box move together from the upper left to the upper right. Pass a decoded
image by move to reuse its storage when no correction is needed.

```cpp
#include <didpix/apps/cleaner.hpp>

int main() {
    namespace clean = didpix::apps::cleaner;
    using namespace didpix;
    media::Image image{{3, 2, img::Format::gray, img::DType::u8},
                       {img::DType::u8, {2, 3}, 6}};
    image.pixels.write().flat()[0] = std::byte{255};
    ann::Attachment box{7, {1, 2}, 3, {9}, geo::XYXY{0, 0, 1, 1}};
    pipe::Label label{{9, 1}, box, 5};
    auto result = clean::correct({9, 1}, std::move(image), {&label, 1}, {6});
    auto png = clean::encode(result.image.view());
    auto reopened = media::decode_image(io::Reader(png));
    auto bounds = std::get<geo::XYXY>(result.labels.at(0).geometry.value());
    return reopened.view().row(0)[1] == std::byte{255} &&
                   bounds == geo::XYXY{1, 0, 2, 1}
               ? 0
               : 1;
}
```

| API | Use |
| --- | --- |
| [Quality](cleaner/include/didpix/apps/cleaner/quality.hpp) | Calibrate blur and dark or bright pixel fractions on gray u8 images. Inspect the measurements alongside each flag. |
| [Duplicates](cleaner/include/didpix/apps/cleaner/duplicates.hpp) | Compute perceptual fingerprints with one gray conversion. Search by Hamming radius, then compare aligned integer images of matching shape, type and channel order. Exact matches have identical decoded pixels. Near matches are review candidates. |
| [Keep](cleaner/include/didpix/apps/cleaner/keep.hpp) | Supply complete document-scoped reviewed identities. Inspect the sharpest image, missing objects and optional protected representative. No annotation is merged automatically. |
| [Quarantine](cleaner/include/didpix/apps/cleaner/quarantine.hpp) | Inspect a versioned exclusion preview. Preserve it for compensation under a fresh revision. Supply updated side tables when referenced versions change. |
| [Spatial](cleaner/include/didpix/apps/cleaner/spatial.hpp) | Inspect coincident and isolated points in one frame. Check aligned depth readings and signed residuals in meters. Findings refer to original elements without resampling. |
| [Correct](cleaner/include/didpix/apps/cleaner/correct.hpp) | Apply EXIF orientation and optional resize to pixels and stored edge coordinates. Inspect the composite placement and derived shapes. |
| [Encode](cleaner/include/didpix/apps/cleaner/encode.hpp) | Write fresh PNG, JPEG or WebP from pixels. No color profile is copied. Convert colors first if needed. Specify a PSNR floor for lossy output. |
| [Verify](cleaner/include/didpix/apps/cleaner/verify.hpp) | Check the staged stream against the encoder output. Decode again, measure pixel fidelity and compare ordered planar labels and witnesses exactly. |
| [Batch](cleaner/include/didpix/apps/cleaner/batch.hpp) | Call `run` with immutable inputs, a temporary sink and an independent reader. Each destination pair must stay immutable after staging. |

Check `Batch::passed()` and recheck source revisions before publishing. The
host owns the complete review evidence, durable undo history and output
namespace. Discard the whole temporary batch on a failed check or exception.
Original media and labels are never overwritten.

## Annotator

Link `didpix::apps.annotator` and include `<didpix/apps/annotator.hpp>`.
Select `DIDPIX_COMPONENTS=apps.annotator` for an independent C++20 build.
Manual editing works offline without a model or another app.

The example draws at 400% zoom and nudges the box one **source** pixel to
the right. Subtract the current page offset before passing pointer positions.

```cpp
#include <didpix/apps/annotator.hpp>

int main() {
    namespace editor = didpix::apps::annotator;
    editor::View view(4, {8, 12});
    auto start = view.source({12, 20});
    auto end = view.source({32, 40});
    auto drawn = editor::box(start, end);
    auto nudged = editor::drag(drawn, {1, 0});
    return nudged == didpix::geo::XYXY{2, 2, 7, 7} ? 0 : 1;
}
```

| API | Use |
| --- | --- |
| [View](annotator/include/didpix/apps/annotator/view.hpp) | Zoom around the cursor, fit an object, pan and capture a drag in source coordinates. Convert screen handle sizes with `radius`. |
| [Gallery](annotator/include/didpix/apps/annotator/gallery.hpp) | Filter by class, area or issue. Resume using queue, sample, document and object identity. Reconcile changed revisions before editing. |
| [Schema](annotator/include/didpix/apps/annotator/schema.hpp) | Compare pinned vocabularies and inspect affected assignments across splits. A rename keeps class IDs. Ambiguous mappings need a decision. |
| [Labels](annotator/include/didpix/apps/annotator/labels.hpp) | Validate class assignments, required attributes and aliases. Keep uncertainty, ignored scopes and file presence distinct from negative intent. |
| [Boxes](annotator/include/didpix/apps/annotator/boxes.hpp) | Draw, nudge, resize by handle and rotate. Drag deltas use source pixels even for rotated boxes. |
| [Polys](annotator/include/didpix/apps/annotator/polys.hpp) | Edit shells and holes with whole-region topology checks. Snap to nonzero pixel centers in a supplied edge crop. |
| [Pose](annotator/include/didpix/apps/annotator/pose.hpp) | Mirror landmark identities with their visibility and report missing required locations. |
| [Brush](annotator/include/didpix/apps/annotator/brush.hpp) | Interpolate disk or sphere stamps. Rasterize polygon windows, isolate connected components and merge selected masks. |
| [Tiles](annotator/include/didpix/apps/annotator/tiles.hpp) | Stream a bounded TIFF viewport, trace an overlay and preview paint or erase across multiple tiles as one gesture. |
| [Track](annotator/include/didpix/apps/annotator/track.hpp) | Pin the frame ordinal, segment, raw PTS and time. Preview supplied candidates on both sides of a keyframe. Split and rejoin tracks with protected anchors. |
| [Spatial](annotator/include/didpix/apps/annotator/spatial.hpp) | Select original point and mesh IDs. Correct a cuboid from a calibrated pixel and inspect its center and corners in linked cameras. Keep authored visibility through missing observations. |
| [Edit](annotator/include/didpix/apps/annotator/edit.hpp) | Bind geometry to its source, including depth and voxel regions. Preview a compound change across samples in one document. Inspect the differences before applying. |
| [Draft](annotator/include/didpix/apps/annotator/draft.hpp) | Bound history, undo or redo whole gestures, issue conditional saves and replay a host journal after reopening. |

The host supplies rendering, shortcuts, accessible controls and durable storage.
Assign a unique writer ID to each session. Persist the original snapshot and
ordered commands needed for recovery, including undo dependencies. When a
save starts, write through the ticket's head only if its expected version is
still current. Pass the host outcome back to `finish`. A conflicting save
retains local work. Resolve it against a fresh snapshot before retrying.

## Review

Link `didpix::apps.review` and include `<didpix/apps/review.hpp>`.
For a selective build set `DIDPIX_COMPONENTS=apps.review`. The example
selects the higher-risk training sample. The test sample stays outside
the queue even when there is room in the budget.

```cpp
#include <didpix/apps/review.hpp>

int main() {
    namespace review = didpix::apps::review;
    using review::Partition;
    review::Sample samples[]{
        {{{1, 10}, 1}, 3, 5, Partition::train, true},
        {{{1, 20}, 1}, 3, 5, Partition::train, true},
        {{{1, 30}, 1}, 3, 5, Partition::test, true}};
    review::Scope scope({1, 7}, samples);
    review::Evidence risk[]{{samples[0].ref, {.1, .2, .4}},
                            {samples[1].ref, {.9, .8, .4}}};
    auto queue = review::choose(scope, {9, 42, {1, 0}, review::Mode::ranked}, risk);
    return queue.items.at(0).sample.ref == samples[1].ref &&
                   queue.excluded.size() == 1
               ? 0
               : 1;
}
```

| API | Use |
| --- | --- |
| [Scope](review/include/didpix/apps/review/scope.hpp) | Pin a snapshot, group linked frames and duplicates, and explain why each excluded sample cannot be reviewed. |
| [Budget](review/include/didpix/apps/review/budget.hpp) | Set a count or estimate it from time and measured durations. Reserve an audit share in basis points. |
| [Rank](review/include/didpix/apps/review/rank.hpp) | Combine uncertainty, disagreement and small-object risk within a class and source. Inspect raw signals, ties and missing values. |
| [Queue](review/include/didpix/apps/review/queue.hpp) | Choose a seeded uniform baseline or ranked work. Inspect picks, repeat groups, soft quota shortfalls and optional shortlist diversity. |
| [Resume](review/include/didpix/apps/review/resume.hpp) | Advance after a saved inspection. Bound contiguous prefetch by count and bytes. |
| [Match](review/include/didpix/apps/review/match.hpp) | Match same-class boxes first, then inspect residual overlaps for geometry and class conflicts. Keep unmatched objects and low-confidence evidence. |
| [Spatial](review/include/didpix/apps/review/spatial.hpp) | Check linked labels, reprojection, depth and time gaps while retaining missing observations and human visibility overrides. |
| [Passes](review/include/didpix/apps/review/passes.hpp) | Compare independent opinions and a separate reference. Keep dissent when an adjudicator selects a pass. |
| [Decision](review/include/didpix/apps/review/decision.hpp) | Record confirmation, rejection, deferral or a human correction with pinned revisions and a reason. |
| [Audit](review/include/didpix/apps/review/audit.hpp) | Export the queue, disposition lists and pending positions. Trace a confusion cell to the original evidence and any correction. |
| [Stats](review/include/didpix/apps/review/stats.hpp) | Compare confirmed issues per hour at equal budgets. Report clean inspection time, class coverage and audit misses separately from unknown flags. |
| [Rules](review/include/didpix/apps/review/rules.hpp) | Suggest recurring class changes with examples from independent groups. Estimate the number of eligible primary-class samples to inspect. |

Uniform selection is the default. By default the first 10% of slots,
rounded down, form a random audit drawn before targeted selection.
Use the same scope and seed for both modes. Keep the queue ID unique
and persist the full queue alongside the cursor. A comparison requires
finished work with the same snapshot, exclusions, budget and audit sample.
Visit durations include clean samples. Corrected findings count once as
confirmed issues. The audit and its linked groups do not train rules.

The host provides access decisions, model evidence, inspection times,
display, serialization and storage. Only a human can authorize a correction
or activate a rule. Neither a model score nor a vote changes a label.

## Evaluator

Link `didpix::apps.evaluator` and include `<didpix/apps/evaluator.hpp>`.
For a selective build set `DIDPIX_COMPONENTS=apps.evaluator`.

In this example an incorrect reference class creates a false positive
and a miss. Correcting the class brings recall from zero to one. The
model predictions remain fixed, including an image with no detections.

```cpp
#include <didpix/apps/evaluator.hpp>

int main() {
    namespace ev = didpix::apps::evaluator;
    using didpix::eval::Split;
    didpix::data::Ref image{{1, 7}, 1}, negative{{1, 8}, 1};
    ev::Roster roster({1, 3}, Split::test, {{image, 2, 4}, {negative, 2, 4}});
    ev::Protocol policy{{9, 1}, {3, 5}};
    ev::Object box{image, 12, 3, didpix::geo::XYXY{0, 0, 20, 10}, 200};
    auto wrong = box;
    wrong.label = 5;
    ev::Predictions saved{{8, 1}, {image, negative}, {{box, .9}}};
    ev::Labels original{{6, 1}, {image, negative}, {{wrong}}};
    ev::Detection before(ev::Evidence(roster, policy, saved, original));
    ev::Labels corrected{{6, 2}, {image, negative}, {{box}}};
    ev::Detection after(before.evidence().relabel(corrected));
    auto change = ev::compare(before, after);
    return change.old_rates.recall.value == 0 &&
                   change.new_rates.recall.value == 1
               ? 0
               : 1;
}
```

| API | Use |
| --- | --- |
| [Roster](evaluator/include/didpix/apps/evaluator/roster.hpp) | Keep dataset and sample revisions distinct. Include empty images and pin the split, source, scene and optional calibration and timestamp. |
| [Protocol](evaluator/include/didpix/apps/evaluator/protocol.hpp) | Declare the class vocabulary, geometry, physical frame, visibility policy, tie rule, detection cap, overlap and AP interpolation. |
| [Evidence](evaluator/include/didpix/apps/evaluator/evidence.hpp) | Own the saved objects and coverage lists. Use `relabel` or `repredict` to replace only one side. |
| [Detect](evaluator/include/didpix/apps/evaluator/detect.hpp) | Score boxes, rotated regions, polygons, sparse masks or cuboids. Inspect misses, extra detections, ignored matches and limits. Volume and bird’s-eye overlap are separate protocols. |
| [Curve](evaluator/include/didpix/apps/evaluator/curve.hpp) | Compute per-class AP and mAP across increasing positive overlap thresholds. A display cutoff does not truncate the ranking. |
| [Confusion](evaluator/include/didpix/apps/evaluator/confusion.hpp) | Trace classification and semantic cells to samples, pixels, points, voxels, faces or vertices. Page past the error preview without rescanning the original data. |
| [Segment](evaluator/include/didpix/apps/evaluator/segment.hpp) | Exclude void cells on both sides. Inspect pooled Dice and IoU alongside mean sample IoU. |
| [Depth](evaluator/include/didpix/apps/evaluator/depth.hpp) | Measure valid-pair coverage, MAE, RMSE, relative error and ratio accuracy. Locate the worst signed pixel residual in meters. |
| [Pose](evaluator/include/didpix/apps/evaluator/pose.hpp) | Score 2D and 3D joints with a visibility policy. Inspect rigid translation and angular residuals. |
| [Track](evaluator/include/didpix/apps/evaluator/track.hpp) | Use persistent IDs and chronological frames to measure identity switches, fragmentation, MOTA and mean similarity across cuts and gaps. |
| [Slice](evaluator/include/didpix/apps/evaluator/slice.hpp) | Filter matched events by class, source, scene or size. Trace misses and false positives to original object IDs. Count confirmed model and label errors separately. |
| [Threshold](evaluator/include/didpix/apps/evaluator/threshold.hpp) | Inspect reliability, calibration error and risk versus coverage. Fit per-class costs on validation and apply frozen cutoffs to disjoint test identities. |
| [Compare](evaluator/include/didpix/apps/evaluator/compare.hpp) | Report before and after rates and changed error evidence with exactly one version axis varied. |

Supply saved, aligned observations and a canonical class map. Include
negative samples in both coverage lists. Mark prefiltered scores with
`complete_scores = false` to prevent AP and threshold analysis on
incomplete evidence. Threshold fitting and calibration require a zero
confidence cutoff. Independent testing also requires the same model
and protocol and a validation decision for every observed test class.

For detection comparisons keep both runs derived from one `Evidence`
instance. A matching version number alone cannot establish that the
underlying predictions or labels stayed fixed. The host owns model
execution, split provenance, label edits, persistence and presentation.
Undefined metrics carry a reason. These protocols make no claim of
external evaluator parity.

## Playground

Link `didpix::apps.playground` and include `<didpix/apps/playground.hpp>`.
For a selective build set `DIDPIX_COMPONENTS=apps.playground`.

Equalizing just the last two pixels of this image maps the value 1 to 0.
Using all four pixels maps it to 128. The example explicitly allows a local
approximation, measures the discrepancy and replays the saved revision at
full resolution. Exact previews are the default.

```cpp
#include <didpix/apps/playground.hpp>
#include <array>

int main() {
    namespace pg = didpix::apps::playground;
    using namespace didpix;
    std::array<std::uint8_t, 4> pixels{0, 0, 1, 2};
    img::View image({std::as_bytes(std::span(pixels)), img::DType::u8,
                     tensor::Layout({1, 4})}, img::Format::gray);
    pg::Original original{{{3, 5}, 1}, image};
    pg::Recipe recipe({7, 1}, {{1, pg::Effect{didpix::pipe::Equalize{}}}});
    pg::Preview preview(recipe, original, {2, 0, 2, 1}, true);
    auto delta = pg::diff(preview, original);
    auto full = pg::output(preview, original);
    return delta.changed == 1 && full.image().row(0)[2] == std::byte{128} ? 0 : 1;
}
```

| Family | Responsibility |
| --- | --- |
| [Recipe](playground/include/didpix/apps/playground/recipe.hpp) | Edit an immutable sequence by stable stage ID, including order and enabled state. |
| [Plan](playground/include/didpix/apps/playground/plan.hpp) | Check enabled operations, dimensions and formats. Size two alternating pixel buffers. |
| [Run](playground/include/didpix/apps/playground/run.hpp) | Inspect a prefix or the complete run, including placements and effective thresholds. |
| [Preview](playground/include/didpix/apps/playground/preview.hpp) | Expand a requested region by the accumulated filter radius. Preserve the sampling grid for warps. |
| [Diff](playground/include/didpix/apps/playground/diff.hpp) | Measure the maximum absolute channel difference per pixel and report the mean, peak and count above tolerance. |
| [Labels](playground/include/didpix/apps/playground/labels.hpp) | Track retained geometry, disconnected paths and losses through each placement. |
| [Spatial](playground/include/didpix/apps/playground/spatial.hpp) | Move points, labels and cameras. Clip display points and trace sampled voxels to their contributors. |
| [Align](playground/include/didpix/apps/playground/align.hpp) | Resolve sensor histories, project points and retain the source pixel for registered depth. |
| [Preset](playground/include/didpix/apps/playground/preset.hpp) | Save and reopen a versioned DPPLAY text sequence with explicit limits. |
| [Export](playground/include/didpix/apps/playground/export.hpp) | Emit a shape-checked Python function for supported NumPy and OpenCV operations. |
| [Batch](playground/include/didpix/apps/playground/batch.hpp) | Process host-supplied originals in order with per-item failure reporting and cancellation. |
| [Output](playground/include/didpix/apps/playground/output.hpp) | Check source identity and layout, reject aliased preview storage and replay from the original. |

The host binds a dataset key and revision to unchanged source pixels, supplies
folder entries, renders views and writes results. Workspace limits cover live
image and tensor buffers. Budget separately for source storage, provider
scratch space and retained results. A callback view expires on return.

Python export expects the declared channel order and a grayscale HW or color
HWC array. Letterboxing, projective warps and conversions involving derived
color spaces require native conventions. An unsupported step returns its ID
and reason and suppresses the entire program. Save the preset to retain the
original sampling, color and normalization parameters.

## Augmentor

Link `didpix::apps.augmentor` and include `<didpix/apps/augmentor.hpp>`.
For a selective build set `DIDPIX_COMPONENTS=apps.augmentor`.

A crop leaves six of ten columns of a box visible. The example fixes the
crop window to make the boundary reproducible. A 70% visibility rule removes
the object. A 40% rule keeps it using the same measurements. Omit the
window to draw a random origin over the current frame.

```cpp
#include <didpix/apps/augmentor.hpp>
#include <array>

int main() {
    namespace aug = didpix::apps::augmentor;
    namespace dp = didpix;
    std::array<std::byte, 12000> pixels{};
    aug::Original input{{{1, 5}, 3},
                        dp::img::View({pixels, dp::img::DType::u8, dp::tensor::Layout({120, 100})},
                                      dp::img::Format::gray)};
    aug::Crop crop{30, 120, dp::pipe::Window{0, 0, 30, 120}};
    aug::Recipe recipe({1, 7}, {{13, {{crop}}}});
    aug::Sample sample(recipe, input.source(), {42});
    aug::Workspace workspace;
    auto image = workspace.render(aug::Replay(sample, input.source()), input);
    dp::ann::Attachment box{9, {9, 1}, 4, {5}, dp::geo::XYXY{24, 80, 34, 90}};
    dp::pipe::Label label{{5, 3}, box, 2};
    auto evidence = aug::labels(image, {&label, 1});
    dp::ann::Schema schema(1, {{2, "car"}});
    dp::ann::Policy strict(7, schema, {{2, dp::ann::Action::drop, .7}});
    dp::ann::Policy relaxed(8, schema, {{2, dp::ann::Action::drop, .4}});
    auto before = aug::assess(evidence, 1, strict);
    auto after = aug::assess(evidence, 1, relaxed);
    return before.rows[0].dropped() && !after.rows[0].dropped() ? 0 : 1;
}
```

| Family | Responsibility |
| --- | --- |
| [Recipe](augmentor/include/didpix/apps/augmentor/recipe.hpp) | Define immutable stage identities, gates, weighted alternatives, uniform crops and effect ranges. |
| [Sample](augmentor/include/didpix/apps/augmentor/sample.hpp) | Draw once per stage and variation. A shared group key synchronizes compatible views. |
| [Replay](augmentor/include/didpix/apps/augmentor/replay.hpp) | Resolve the recorded choices against the pinned source without invoking a sampler. |
| [Image](augmentor/include/didpix/apps/augmentor/image.hpp) | Reuse two pixel buffers and retain the actual geometric placements. |
| [Labels](augmentor/include/didpix/apps/augmentor/labels.hpp) | Measure visibility, size and clipping, preserving source witnesses and disconnected paths. |
| [Policy](augmentor/include/didpix/apps/augmentor/policy.hpp) | Reapply a versioned annotation policy to the same evidence. |
| [Report](augmentor/include/didpix/apps/augmentor/report.hpp) | Explain losses by object, class, original area, grid position, operation and seed. |
| [Batch](augmentor/include/didpix/apps/augmentor/batch.hpp) | Use `batch` for borrowed pixels during a callback. Use `collect` for owned products in source and variation order. Set the combined pixel limit separately from scratch space and per-variation label limits. |
| [Spatial](augmentor/include/didpix/apps/augmentor/spatial.hpp) | Apply a resolved physical pose to points and annotations, and adjust camera poses and intrinsics. |
| [Dropout](augmentor/include/didpix/apps/augmentor/dropout.hpp) | Separate missing observations from removed sensors. Preserve sparse point identities through density changes. |
| [Synthetic](augmentor/include/didpix/apps/augmentor/synthetic.hpp) | Produce calibration markers or deterministic occlusions and reject real holdout destinations. |
| [Export](augmentor/include/didpix/apps/augmentor/export.hpp) | Emit a fixed Albumentations transform for supported pixels and Pascal VOC boxes. |

Keep the original pixels alive while inspecting a variation. A workspace
view expires at the next render. An identity variation borrows the input.
The host persists the recipe, source revision, seed and recording together.
Use a new revision whenever fixed settings or source data change. A restored
record is checked against the declared input, draw types and parameter ranges.

Visibility is measured at each geometric step. Losing all geometry and
failing a policy are reported separately. An object survives if any of its
attachments survives. Review and ignore decisions remain available to the
host. Physical reframing updates camera poses while perturbation keeps the
sensors fixed.

Python export reproduces a resolved variation with Albumentations 2.0.8.
It supports uint8 crops, flips, EXIF orientation, resize, constant padding
and RGB-to-gray conversion. It preserves box identities outside numeric
coordinate arrays. Unsupported stages return reasons and suppress the
program. The native policy, 3D operations and random distributions remain
outside the generated program.

## Pipeline Debugger

Link `didpix::apps.debugger` and include `<didpix/apps/debugger.hpp>`.
Select `DIDPIX_COMPONENTS=apps.debugger` for a standalone build.

Which stage lost a car? In this instrumented run, the count falls from 12 to 8.
The example records the evidence for car 9 in sample 5, revision 6. The incoming
edge and the explicit change record establish its first drop at stage 2.
Counts alone cannot identify the missing objects.

```cpp
#include <didpix/apps/debugger.hpp>

int main() {
    namespace dbg = didpix::apps::debugger;
    namespace p = didpix::pipe;
    dbg::Session session({{1, 7}, {2, 1}, 4}, {{0, {{3, 5}, 6}}});
    dbg::Capture capture(session);
    p::Element car{{5, 6}, 9};
    capture.record({1, {8, 1}, 0, {{{}, 0}}, {}, {{car, p::Change::unchanged}}}, {},
                   {.objects = 12});
    capture.record({2,
                    {9, 1},
                    0,
                    {{1, 0}},
                    {},
                    {{car, p::Change::dropped, .6, 4}},
                    p::crop_map({100, 120}, {30, 120}, 0, 0)},
                   {}, {.objects = 8});

    dbg::Timeline trace(std::move(capture));
    auto history = dbg::history(trace, car, dbg::Port{2}, p::Change::dropped);
    auto cause = dbg::explain(history);
    return cause.established == std::vector<dbg::Port>{{2, 0}} ? 0 : 1;
}
```

| API | Use |
| --- | --- |
| [Session](debugger/include/didpix/apps/debugger/session.hpp) | Pin the recipe, schema, policy, optional model and calibrated source revisions. |
| [Capture](debugger/include/didpix/apps/debugger/capture.hpp) | Record decisions or selected image, tensor and annotation checkpoints. |
| [Timeline](debugger/include/didpix/apps/debugger/timeline.hpp) | Inspect stage inputs, shapes, scalar types, coordinate frames and object counts. |
| [Object](debugger/include/didpix/apps/debugger/object.hpp) | Follow an object to its source and locate its first move, clip or drop on each branch. |
| [Filter](debugger/include/didpix/apps/debugger/filter.hpp) | Check a decision against a policy or reevaluate the same measured geometry under a new rule. |
| [Coords](debugger/include/didpix/apps/debugger/coords.hpp) | Map surviving points through a chosen path and reject full inversion after a crop. |
| [Spatial](debugger/include/didpix/apps/debugger/spatial.hpp) | Trace point, face, box, track and voxel identities across recorded sensor observations. |
| [Diff](debugger/include/didpix/apps/debugger/diff.hpp) | Compare numeric values with tolerances and inspect exact ordered annotation snapshots. |
| [Branch](debugger/include/didpix/apps/debugger/branch.hpp) | Compare runs or selected output paths and find the earliest independent differences. |
| [Replay](debugger/include/didpix/apps/debugger/replay.hpp) | Execute recorded choices with compatible inputs and adapters, optionally varying the policy. |
| [Case](debugger/include/didpix/apps/debugger/case.hpp) | Extract the nodes, feed indices and choices required for one intermediate output. |
| [Report](debugger/include/didpix/apps/debugger/report.hpp) | Check a baseline and emit bounded JSON without pixels, object IDs or free-text reasons. |

Capture defaults to decisions only. To inspect pixels, select checkpoints or
all outputs and set a nonzero `capture_bytes` budget. Older payloads can be
evicted while their decisions remain available. Trace metadata and context
details have separate limits. Views borrow storage from the timeline.

A regression check can pass, fail, remain inconclusive or reject incompatible
versions. A visible difference after a gap can fail the check while its cause
remains uncertain. For a final observation without intermediate evidence,
use `explain(history, true)` to request guidance on probing the output.
The host supplies input revisions, execution adapters, storage and display.
Port identities are omitted from summaries by default.

## PixelProbe

Link `didpix::apps.probe` and include `<didpix/apps/probe.hpp>`. For a selective
build set `DIDPIX_COMPONENTS=apps.probe`. The library runs offline.

Send a known RGB8 target through the preprocessing system and capture its
numeric tensor immediately before inference. This example uses a local
letterbox operation as the system under test. For a real deployment, replace
`render` with the captured input and call `check` on a later run.

```cpp
#include <didpix/apps/probe.hpp>
#include <iostream>

int main() {
    namespace probe = didpix::apps::probe;
    namespace img = didpix::img;

    auto input = probe::target(probe::Pattern::mixed, 47, 29);
    img::View rgb(input.read(), img::Format::rgb);
    auto observed = probe::render(rgb, {23, 21}, probe::Mode::letterbox);
    probe::Capture sample{observed.read(), probe::Site::input};
    auto report = probe::analyze(rgb, sample);
    std::cout << probe::summary(report) << '\n';
    if (!report.estimates.unique()) return 1;

    auto bytes = probe::freeze(input.read(), sample, 7);
    auto profile = probe::restore(bytes);
    auto result = probe::check(profile, 7, input.read(), sample);
    return result.verdict == probe::Verdict::pass ? 0 : 1;
}
```

| API | Use |
| --- | --- |
| [Target](probe/include/didpix/apps/probe/target.hpp) | Create a mixed calibration image or isolate color, intensity and geometry. |
| [Capture](probe/include/didpix/apps/probe/capture.hpp) | Inspect a borrowed numeric tensor, load NPY bytes or decode supplied quantization parameters. |
| [Layout](probe/include/didpix/apps/probe/layout.hpp) | List compatible axes and borrow one HWC image from a strided batch. |
| [Geometry](probe/include/didpix/apps/probe/geometry.hpp) | Resolve integer resize dimensions, signed placement and an edge-coordinate map. |
| [Affine](probe/include/didpix/apps/probe/affine.hpp) | Fit all six RGB permutations, normalization and a constant border in output units. |
| [Infer](probe/include/didpix/apps/probe/infer.hpp) | Rank candidates and request a more discriminating target if needed. |
| [Diff](probe/include/didpix/apps/probe/diff.hpp) | Compare logical values, align known axes and flag a possible extra division by 255. |
| [Spatial](probe/include/didpix/apps/probe/spatial.hpp) | Test depth scaling, projection origin and Y direction, feature correspondence and voxel index order. |
| [Profile](probe/include/didpix/apps/probe/profile.hpp) | Freeze the calibration input, tensor, revision and tolerances into a numeric NPZ archive. |
| [Check](probe/include/didpix/apps/probe/check.hpp) | Reject stale or unrelated inputs and detect shape, type and value regressions. |
| [Export](probe/include/didpix/apps/probe/export.hpp) | Generate fixed-size OpenCV C++ or torchvision code, or return an explicit blocker. |
| [Report](probe/include/didpix/apps/probe/report.hpp) | Return measured properties and hypotheses separately and emit payload-free JSON. |

### Interpreting a result

The host identifies the capture point. Predictions cannot establish the input
transform. Inference compares a three-channel sample against stretch,
letterbox and centered cover crops using linear and exact nearest sampling
by default. The score is the largest normalized RMS residual across channels
and any constant border. `Search::max_error` controls acceptance. All plausible
alternatives remain available. Gray RGB channels cannot distinguish RGB from
BGR. Try a color target. Equal aspect ratios can hide the resize strategy.

A unique fit describes effective behavior within the tested family. To locate
a particular operation, collect stage evidence for Pipeline Debugger.
Quantized values require known scale and zero point for real-unit analysis.
Use a small held-out suite before relying on an export. Both exporters require
a unique float32 output for one RGB8 input and a fit error at most `1e-5`.
OpenCV supports linear and exact nearest sampling. Torchvision supports exact
nearest when the pixel-index conventions agree for both dimensions.

A frozen profile contains the full input and reference arrays. Store it
privately. The host owns file access and revision identity. CI can accept
only `Verdict::pass`. A changed calibration input requires a separate baseline.

## Model Inspector

Link `didpix::apps.inspector` and include `<didpix/apps/inspector.hpp>`.
Select `DIDPIX_COMPONENTS=apps.inspector` for an independent build.
With `DIDPIX_WITH_ORT=OFF`, the offline reader works without ONNX Runtime.
The host supplies the ONNX bytes and any external resources.

This example inspects a local model and lists outputs that need a role.
It never creates a session. Try it with `modules/model/tests/models/affine.onnx`.

```cpp
#include <didpix/apps/inspector.hpp>
#include <iostream>

int main(int argc, char **argv) {
    namespace inspector = didpix::apps::inspector;
    if (argc != 2) return 2;

    didpix::io::File file(argv[1]);
    inspector::Artifact model{didpix::io::Reader(file)};
    auto report = inspector::inspect(model);
    std::cout << inspector::summary(report) << '\n';
    for (const auto &finding : report.mapping.issues) {
        std::cerr << "Provide a role for " << finding.subject << '\n';
    }
}
```

| API | Use |
| --- | --- |
| [Artifact](inspector/include/didpix/apps/inspector/artifact.hpp) | Pin the original ONNX bytes and digest. Read producer metadata, opsets and structural limitations. |
| [Files](inspector/include/didpix/apps/inspector/files.hpp) | Group referenced weight ranges by location and distinguish missing, short, invalid, present and checksum-verified files. |
| [Ports](inspector/include/didpix/apps/inspector/ports.hpp) | Resolve named dimensions under shared constraints and retain unknown ranks and unresolved sizes. |
| [Graph](inspector/include/didpix/apps/inspector/graph.hpp) | Trace an output or intermediate value to main-graph nodes, inputs and initializers. |
| [Quant](inspector/include/didpix/apps/inspector/quant.hpp) | Classify available scales, zero points and axes. Keep missing coefficients explicit. |
| [Memory](inspector/include/didpix/apps/inspector/memory.hpp) | Estimate logical storage for a given worker count and weight-sharing policy. |
| [Adapter](inspector/include/didpix/apps/inspector/adapter.hpp) | Check an explicit role, axes and scalar type for each output. |
| [Spatial](inspector/include/didpix/apps/inspector/spatial.hpp) | Inspect dynamic point counts, ordered fields, units, coordinate frames, camera order and missing calibration. |
| [Compat](inspector/include/didpix/apps/inspector/compat.hpp) | Assess a supplied runtime profile and bind findings to the model, sidecars and output roles. |
| [Trial](inspector/include/didpix/apps/inspector/trial.hpp) | Request one execution on a matching session. Bound logical I/O, output count and retained values. |
| [Parity](inspector/include/didpix/apps/inspector/parity.hpp) | Compare named full input and raw output tensors with separate tolerances. |
| [Report](inspector/include/didpix/apps/inspector/report.hpp) | Combine offline findings and emit bounded aggregate JSON with an optional model digest. |

### Reading the evidence

Read names, types, declared dimensions, node details and metadata from
`model.info()`. Report indices refer to that artifact. For the affine example,
setting `N` to 3 yields 32 input bytes, 48 output bytes and 8 initializer
bytes per worker. Two workers sharing weights account for 168 logical bytes.
The initializer count includes constants. The estimate excludes intermediate
activations, allocator overhead and runtime workspaces. An unresolved
dimension leaves the total unknown.

Output names alone do not establish meaning. Supply one role per output.
Use `raw` explicitly for tensor-only inspection. Check `Assessment::ready()`
before creating a session. Runtime compilation can still reject an unsupported
kernel. Only `trial` invokes the prepared worker. A changed external resource
requires a new assessment. For data-dependent results, supply concrete output
shapes or destination buffers.

Use full captures with matching names to compare two runs. A missing input
leaves parity incomplete even when the observed outputs agree. The host owns
capture, model execution permissions, persistence and presentation. Prediction
decoding and task-specific postprocessing stay outside Inspector.

## Inference Playground

Link `didpix::apps.inference` and include `<didpix/apps/inference.hpp>`.
Select `DIDPIX_COMPONENTS=apps.inference` for a standalone build. The host
opens local files and prepares the session. This example uses the CPU backend
with `DIDPIX_WITH_ORT=ON`. Pass `modules/predict/tests/models/pixels.onnx`
as the first argument. The fixture reshapes one image into one detection
row. The score equals the cutoff, so the example prints `1 detection(s)`.

```cpp
#include <didpix/apps/inference.hpp>
#include <didpix/model/run.hpp>
#include <array>
#include <iostream>

int main(int argc, char **argv) {
    using namespace didpix;
    namespace app = didpix::apps::inference;
    if (argc != 2) return 2;
    auto cpu = model::onnx_cpu();
    if (!cpu) return 3;
    model::Artifact file{io::Reader{io::File{argv[1]}}};
    model::Graph graph(file);
    model::Session session(*cpu, graph, file, {{"boxes", "detections"}});
    ann::Schema schema(4, {{7, "cat"}});
    predict::Recipe recipe{
        graph.digest(), {"pixels", "image", "NHWC"}, {"boxes", "detections", "BNF"},
        img::Format::rgb, {2, 1}, {img::Axes::hwc, {{0}, {1, .5f}, {2}}},
        {"boxes", "detections", {predict::Format::xyxy, true}},
        {{7, .25}}, predict::Activation::probability};
    predict::Worker worker(session, recipe, schema);

    // The fixture reshapes these two pixels to [0, 0, 2, 1, 0.5, 0].
    std::array<uint8_t, 6> rgb{0, 0, 2, 1, 1, 0};
    img::View image({std::as_bytes(std::span(rgb)), img::DType::u8,
                     tensor::Layout({1, 2, 3})}, img::Format::rgb);
    std::array jobs{app::Job{{5, 3, 0}, image}};
    auto delivered = app::run(worker, jobs, [](app::Batch &&batch) {
        const auto &rows = batch.predictions.at(0).regions;
        auto decision = app::tune(*batch.profile, rows, {.confidence = .5});
        std::cout << decision.selection.kept.size() << " detection(s)\n";
    });
    return delivered == jobs.size() ? 0 : 1;
}
```

| Family | What the host can do |
| --- | --- |
| [source](inference/include/didpix/apps/inference/source.hpp) | Walk an authorized image inventory or sequential video. Preserve missing, corrupt and repeated requests. |
| [sample](inference/include/didpix/apps/inference/sample.hpp) | Select source ordinals or irregular timestamps and report missing timing evidence. |
| [stream](inference/include/didpix/apps/inference/stream.hpp) | Bound a live queue by frame count and per-frame bytes. Inspect each retry or dropped key. |
| [timing](inference/include/didpix/apps/inference/timing.hpp) | Retain cold dispatch, preparation, execution and decoding work separately from optional host stages. |
| [run](inference/include/didpix/apps/inference/run.hpp) | Execute aligned jobs in bounded batches or validate retained results without dispatch. |
| [tune](inference/include/didpix/apps/inference/tune.hpp) | Adjust confidence per class and inspect below-threshold, suppressed and capped rows separately. |
| [tiles](inference/include/didpix/apps/inference/tiles.hpp) | Anchor overlapping windows to frame edges and apply source-space NMS across the full grid. |
| [compare](inference/include/didpix/apps/inference/compare.hpp) | Run two workers on the same batch and identify the first observed difference across four stages. |
| [overlay](inference/include/didpix/apps/inference/overlay.hpp) | Build pixel-edge contours, including holes, with class scores and source row references. |
| [spatial](inference/include/didpix/apps/inference/spatial.hpp) | Synchronize sensor windows, distinguish gaps and map supplied cuboid rows through calibration history. |
| [evidence](inference/include/didpix/apps/inference/evidence.hpp) | Freeze the roster, model, class map, geometry, settings and stage measurements for storage. |
| [handoff](inference/include/didpix/apps/inference/handoff.hpp) | Bind proposal IDs to retained rows and suppress exact rejections in the same context. |

### Execution boundaries

- `predict::Worker` accepts one NHWC or NCHW image input and one BNF or BFN
  detection output with resolvable extents. Pin the graph digest, external
  files, packing order, activation, quantization and class channels explicitly.
  Empty class mappings denote background. Top-k ranks channels independently.
  Tune only within the recorded channel floors and ranking policy.
- Keep image owners alive through synchronous delivery. Use `media::Overflow::wait`
  upstream for cameras and RTSP so the app can identify every local drop.
  Persist each returned drop key. A device or transport counter cannot
  reconstruct frames lost before delivery. A cancelled batch does not emit
  partial detections. Earlier completed batches stay with the receiver.
- Set `predict::Budget::capture` for input and raw-output parity on a bounded
  pair. Missing captures remain unknown. Decoded and selected rows compare
  in order using the supplied tolerance. Tiled runs retain crop windows and
  timings without raw captures. Touching edges alone never merge neighbors.
- A host binds each frame to an annotation context and checks the current
  revision on delivery. The host owns rendering, device and network access,
  persistent payloads and human approval. The app supplies C++ values for
  those operations and never calls a sibling workflow.

### Checking live inference

With tests and ONNX Runtime enabled, the `apps.inference.Workflow` cases run a
small ONNX convolution with known red-channel means. A CUDA build also compares
the same input on CPU and CUDA. The live check is opt-in. Routine discovery
and tests never open a camera or RTSP feed.

```sh
cmake --build build/debug --target didpix_inference_live_check --parallel 1
build/debug/tests/inference/didpix_inference_live_check --camera /dev/video0
build/debug/tests/inference/didpix_inference_live_check --rtsp-red rtsp://127.0.0.1:8554/red
```

Use an authorized camera or a running solid-red RTSP test stream. The check
accepts five frames, verifies three evictions and compares predictions on the
two retained frames. It writes no frames to disk. A CPU-only build compares
two CPU sessions.

## AutoLabel

Link `didpix::apps.autolabel` and include `<didpix/apps/autolabel.hpp>`.
For review without a model runtime, configure `DIDPIX_COMPONENTS=apps.autolabel`
and `DIDPIX_AUTOLABEL_LOCAL=OFF`, then include `<didpix/apps/autolabel/saved.hpp>`.
This build also supports a host-provided service callback.

### Review a saved suggestion

A ticket pins the dataset, sample, resource, object revision, interpretation
and prompt generation. Register it before dispatch. Resolve the current pin
from the project each time the library calls `live`. Returning the original
ticket from that callback would defeat the stale-result check.

```cpp
#include <didpix/apps/autolabel/saved.hpp>

namespace al = didpix::apps::autolabel;

al::Preview review(const al::Inbox& inbox, al::Document document,
                   al::Id id, const al::Live& live,
                   std::uint64_t reviewer, std::int64_t time) {
    al::Choice choice{id, {didpix::ann::Disposition::accepted,
                           reviewer, time, "verified by reviewer"}};
    return al::preview(inbox, document, document.records.head(), {choice}, live);
}
```

1. Call `Inbox::open` with a fresh attempt. Use `restore` for a typed
   detection handoff or `propose` for a list of typed observations.
   Supply the original class scores, shape support and IDs. An opaque
   proposal is inspectable but cannot supply an accepted shape.
2. Pass the delivery to `Inbox::receive` with the rejection index for
   this dataset, document and source. Page by cursor. A complete empty
   delivery leaves coverage unchanged. A full inbox refuses the whole
   delivery. Release entries only after the host has retained the evidence.
3. Preview the exact IDs the reviewer chose. Inspect `conflicts()` before
   calling `apply(document, live)` on an explicit approval. The group is
   atomic within that document. Resolve a conflict by preparing a new preview.
   For a panoptic change, supply the existing, unaffected layer.
4. Save the returned edit for `ann::Document::publish` with the current
   head and direction `undo` or `redo`. A prompt undo changes only that
   target's prompt history. Neither undo operation runs a model.

### Generate and refine

Prepare the runtime and model once per exclusive worker slot in the host.
A detector borrows a `predict::Worker`. Use the session device in
`Spec::runtime` and the real model digest, external file identities, axes,
schema and channel order. The typed `Local` adapter borrows a
`predict::Local` for classification, vocabulary scoring, sparse masks, point
and mesh labels, voxels, joints or cuboids. A compatible vocabulary model
requires host-supplied term vectors in the declared order. The library
does not tokenize text or download weights.

- Use `plan` for a pinned, ranked selection. It materializes one descriptor
  per subject. Use bounded pages for very large inventories. `generate`
  streams lightweight descriptors, keeps one batch and one lookahead,
  and returns a cursor. Changing the ordered selection or interpretation
  requires a new plan version. Resolve an uncertain receipt before retrying.
- Retain prefilter rows to adjust thresholds with `select`. Honor a
  `decode` or `rerun` response. A selected result cannot reconstruct
  discarded rows. Use `tiled` for one decoded image, or feed restored
  windows to `Tiles` for larger sources. Final suppression requires all
  windows. An unresolved seam is a request for review.
- Keep one `Prompts` history per target. Include the crop, calibration,
  preprocessing and encoder-dependent conditioning in the feature key.
  The decoder can reuse the same feature lease after a click. A new
  generation invalidates replies from an earlier edit.
- Supply scoped, expiring authorization for `hosted`. The host checks consent
  at transmission, enforces transport size and timeout limits and matches the
  service output to the original tickets. A local failure never triggers
  an upload. A synchronous callback must implement its own interruption.

See the [session examples](../tests/autolabel/run.cpp) and
[measurement protocol](../docs/benchmarks/apps/autolabel.md).

## Benchmark

Link `didpix::apps.benchmark` to compare prepared model sessions, workflows
and saved runs. Keep input order and processing contracts fixed. Declare the
axes that may vary and provide independent evidence for accuracy. A host
can render [an offline report](benchmark/README.md) without a model runtime.
The [paired reference client](benchmark/val/README.md) checks model outputs
against direct ONNX Runtime calls.

## Tool catalog

| Tool | Question it helps answer |
| --- | --- |
| [Explorer](explorer) | Which samples match this selection and what do they look like? |
| [Doctor](doctor) | Which labels, files or split assignments need investigation? |
| [Converter](converter) | What will be lost when moving between formats? |
| [Splitter](splitter) | Can related records stay together while classes remain balanced? |
| [Cleaner](cleaner) | Which duplicates or poor-quality samples should be quarantined? |
| [Annotator](annotator) | How can I edit, undo and resume work on a label? |
| [AutoLabel](autolabel) | Which model suggestions are still valid for this revision? |
| [Review](review) | Which disagreements need a second opinion? |
| [Playground](playground) | How does a sequence of operations affect this sample? |
| [Augmentor](augmentor) | Which objects survive a randomized transformation, and why? |
| [PixelProbe](probe) | Which preprocessing steps could explain this tensor? |
| [Model Inspector](inspector) | What inputs, outputs and runtime constraints does the model declare? |
| [Inference Playground](inference) | How do predictions change with the source or threshold? |
| [Benchmark](benchmark) | Where does a model workload spend time and memory? |
| [Evaluator](evaluator) | Which samples account for a change in a metric? |
| [Pipeline Debugger](debugger) | At which recorded stage did two runs first diverge? |

An app can use its declared [modules](../modules). Modules remain independent
of apps. When two tools need the same operation, they use its owning module
directly. The [architecture tests](../tests/architecture) check dependency
boundaries, including calls between apps.

[Back to DidPix](../README.md)

# From label rows to a versioned decision

[Tutorial](README.md) · [Next · Pipelines](pipelines.md)

## Read normalized YOLO detections

Link `didpix::fmt.yolo_txt`. The row contains a zero-based class followed by
center X, center Y, width and height, normalized independently on the two
image axes. Keep the text alive until the reader finishes.

```cpp
#include <didpix/fmt/yolo_txt.hpp>
#include <iostream>
#include <string_view>

int main() {
    namespace y = didpix::fmt::yolo_txt;
    const std::string_view text = "0 0.5 0.5 0.2 0.5\n";
    didpix::io::Reader reader(std::as_bytes(std::span{text}));
    const auto rows = y::read(reader);
    const auto boxes = y::pixels(rows, {100, 80});
    if (boxes.size() != 1 || y::inspect(rows).invalid) return 1;
    const auto b = boxes.front();
    std::cout << b.x1 << ' ' << b.y1 << ' ' << b.x2 << ' ' << b.y2 << '\n';
}
```

Expect `40 20 60 60`. The center is (50, 40) and the size is 20 × 40 pixels.
An out-of-bounds box can be decoded without becoming valid for export.
Inspect it before deciding whether to clip or reject it. For COCO, retain
the original category IDs while building an explicit dense YOLO class map.
The [converter walkthrough](../../apps/README.md#converter) covers staging,
readback and loss approval.

## Preview a label rule without editing the dataset

Link `didpix::ann.policy`. This example uses internal class ID 2. Establish
a mapping before comparing internal IDs with a file's class numbers.

```cpp
#include <didpix/ann/policy.hpp>

int main() {
    using namespace didpix::ann;
    const Schema schema(1, {{2, "car"}});
    const Policy policy(7, schema, {{2, Action::drop, .5}});
    const Measurement rows[]{{100, 2, .25}, {101, 2, .5}, {102, 2}};
    auto result = policy.evaluate(1, rows, 3);
    return result[0].action == Action::drop && result[1].action == Action::keep &&
           result[2].action == Action::review ? 0 : 1;
}
```

A measured 25% visibility fails. Exactly 50% passes. Missing visibility
requires review. The schema revision passed to `evaluate` is 1. The policy
has its own revision, 7. Keep both when recording a decision.

## Separate a rename from changed content

Link `didpix::data.diff`. A stable sample key permits comparison even if
the file location changes. Keep the slot storage alive while using samples.

```cpp
#include <didpix/data/diff.hpp>

int main() {
    using namespace didpix::data;
    Slot before{.role = 1, .asset = Version{1, 1},
                .encoded = Fingerprint{1, 0, 3}, .pixels = Fingerprint{2, 0, 4}};
    Slot after = before;
    ++after.encoded->value;
    Sample x{.ref = {{1, 7}, 1}, .locator = "before.png", .slots = {&before, 1}};
    Sample y = x;
    y.locator = "after.png";
    y.slots = {&after, 1};
    auto delta = compare(&x, &y);
    return delta.differs(Aspect::locator) && delta.differs(Aspect::encoded) &&
           !delta.differs(Aspect::pixels) && !delta.uncertain(Aspect::pixels) ? 0 : 1;
}
```

The example supplies fingerprints as evidence. In production record the
actual algorithm and profile used for each fingerprint. Changing the
pixel profile makes equality uncertain. A partial snapshot can also leave
absence unresolved. See [diff tests](../../modules/data/tests/diff.cpp)
and [lineage examples](../../modules/data/tests/lineage.cpp).

## Preserve row identities

Use [fmt.sidecar](../../modules/fmt/include/didpix/fmt/sidecar.hpp) to write
versioned evidence alongside labels. A view borrows the export key, names,
attribute text and rows until the call returns. Keep these values immutable.

Version 1 uses compact UTF-8 JSON. Each row stores the object ID and revision,
source category, target category and wire index in that order. A missing
mapping is JSON null. Attribute pairs preserve the original JSON value as
text. The sample tuple records dataset, sample ID and revision.

Use `sidecar::matches` with a freshly opened reader and the original view.
It compares the entire canonical representation. Reformatting, reordering
rows or changing revisions fails the check. See the [wire example](../../modules/fmt/tests/sidecar.cpp).

#pragma once

/// @file
/// Axis-aligned boxes in continuous coordinates. All operands of an operation
/// share a coordinate frame. A valid box has finite fields and positive extents.
/// Coordinates may lie outside an image.
///
/// The caller owns all buffers. Output must be disjoint from every input.
/// Row-wise operations require equal lengths and preserve order. Empty batches
/// are allowed. No operation retains a buffer or allocates per row.
///
/// Invalid arguments throw `std::invalid_argument` unless documented otherwise.
/// A result outside the representable range throws `std::range_error`.
/// A row can fail after earlier writes. Discard the output on failure.

#include <cstdint>
#include <cstddef>
#include <concepts>
#include <optional>
#include <span>

namespace didpix::geo {

/// Opposite corners with half-open intervals `[x1, x2)` and `[y1, y2)`.
struct XYXY {
    double x1, y1, x2, y2;
    bool operator==(const XYXY &) const = default;
};

/// Minimum corner (x, y) and full width and height.
struct XYWH {
    double x, y, w, h;
    bool operator==(const XYWH &) const = default;
};

/// Center (cx, cy) and full width and height.
struct CXCYWH {
    double cx, cy, w, h;
    bool operator==(const CXCYWH &) const = default;
};

/// Convert corners to origin and extents in the same units, without clipping.
void convert(std::span<const XYXY> input, std::span<XYWH> output);

/// Convert corners to midpoint and full extents in the same units.
void convert(std::span<const XYXY> input, std::span<CXCYWH> output);

/// Compute the far corner by adding the extents to the origin.
/// @throws std::range_error if rounding collapses an axis.
void convert(std::span<const XYWH> input, std::span<XYXY> output);

/// Shift the origin to the center while preserving both extents.
void convert(std::span<const XYWH> input, std::span<CXCYWH> output);

/// Compute opposite corners from the center and half extents.
/// @throws std::range_error if rounding collapses an axis.
void convert(std::span<const CXCYWH> input, std::span<XYXY> output);

/// Shift the center to the minimum corner while preserving both extents.
void convert(std::span<const CXCYWH> input, std::span<XYWH> output);

/// Finite, strictly positive dimensions in horizontal, vertical order.
struct Size2 {
    double width, height;
};

/// Divide each corner by the corresponding dimension without clamping to [0, 1].
void normalize(std::span<const XYXY> input, Size2 size, std::span<XYXY> output);

/// Divide the origin and extents by the corresponding dimensions without clipping.
void normalize(std::span<const XYWH> input, Size2 size, std::span<XYWH> output);

/// Divide the center and extents by the corresponding dimensions without clipping.
void normalize(std::span<const CXCYWH> input, Size2 size, std::span<CXCYWH> output);

/// Scale both corners by the frame dimensions, preserving fractional coordinates.
void denormalize(std::span<const XYXY> input, Size2 size, std::span<XYXY> output);

/// Scale the origin and extents by the frame dimensions without rounding to pixels.
void denormalize(std::span<const XYWH> input, Size2 size, std::span<XYWH> output);

/// Scale the center and extents by the frame dimensions without rounding to pixels.
void denormalize(std::span<const CXCYWH> input, Size2 size, std::span<CXCYWH> output);

/// Shape validity independent of bounds. Nonfinite fields take precedence.
enum class BoxIssue : std::uint8_t { none, nonfinite, invalid_extent };

/// Inspection result for one input row, including malformed rows.
struct BoxCheck {
    BoxIssue issue;

    /// True for full containment. Unset for invalid rows or absent bounds.
    std::optional<bool> in_bounds;
};

/// Report malformed corners per row and optionally test containment in valid bounds.
void validate(std::span<const XYXY> input, std::span<BoxCheck> output,
              std::optional<XYXY> bounds = {});

/// Inspect each origin and extent independently of whether it fits the window.
void validate(std::span<const XYWH> input, std::span<BoxCheck> output,
              std::optional<XYXY> bounds = {});

/// Inspect each center and extent and optionally test the whole box against bounds.
void validate(std::span<const CXCYWH> input, std::span<BoxCheck> output,
              std::optional<XYXY> bounds = {});

/// Center and dimensions in input units, area in squared units, and width / height.
struct BoxMetrics {
    double width, height, cx, cy, area, aspect_ratio;
};

/// Measure continuous edge differences without an inclusive-pixel adjustment.
void measure(std::span<const XYXY> input, std::span<BoxMetrics> output);

/// Measure the supplied extents directly, even if the far corner would lose precision.
void measure(std::span<const XYWH> input, std::span<BoxMetrics> output);

/// Measure the supplied extents and preserve the original center.
void measure(std::span<const CXCYWH> input, std::span<BoxMetrics> output);

/// The visible part of one input box in its original coordinate frame.
struct ClippedBox {
    /// Empty when the window and box have no positive-area intersection.
    std::optional<XYXY> box;

    /// Intersection area divided by original area, or zero for an empty result.
    double visibility;
};

/// Clip to a valid window, retaining one result per row even for boundary contact.
void clip(std::span<const XYXY> input, XYXY window, std::span<ClippedBox> output);

/// Test a finite point. The left and top edges belong to the box, right and bottom do not.
[[nodiscard]] bool contains(XYXY box, double x, double y);

/// Return true when the entire inner box fits, allowing coincident edges.
[[nodiscard]] bool contains(XYXY outer, XYXY inner);

/// Return true for edge or corner contact with zero shared area.
[[nodiscard]] bool touches(XYXY a, XYXY b);

/// Return the common rectangle, or `std::nullopt` for contact or separation.
[[nodiscard]] std::optional<XYXY> intersection(XYXY a, XYXY b);

/// Return the smallest axis-aligned rectangle covering both boxes, including any gap.
[[nodiscard]] XYXY enclosing(XYXY a, XYXY b);

/// Areas in squared input units and their dimensionless intersection-over-union ratio.
struct BoxOverlap {
    double intersection_area, union_area, iou;
};

/// Score a single pair. Contact and separation both yield zero IoU.
[[nodiscard]] BoxOverlap overlap(XYXY a, XYXY b);

/// Compare aligned rows `a[i]` and `b[i]` in equally sized batches.
void overlap(std::span<const XYXY> a, std::span<const XYXY> b, std::span<BoxOverlap> output);

/// Compare one reference with every box, preserving the order of `boxes`.
void overlap(XYXY reference, std::span<const XYXY> boxes, std::span<BoxOverlap> output);

/// Zero-based indices into the first and second box collections, respectively.
struct BoxPair {
    std::size_t first, second;
};

/// Write one score per selected pair, preserving order and duplicates.
/// Only referenced rows are inspected. Work is linear in the number of pairs.
/// @throws std::out_of_range if either index falls outside its collection.
void overlap_pairs(std::span<const XYXY> a, std::span<const XYXY> b, std::span<const BoxPair> pairs,
                   std::span<BoxOverlap> output);

/// Score the Cartesian product of the supplied slices using constant auxiliary space.
/// Provide exactly `a.size() * b.size()` outputs in row-major order. The score for
/// `a[i]` and `b[j]` goes to `output[i * b.size() + j]`.
void overlap_block(std::span<const XYXY> a, std::span<const XYXY> b, std::span<BoxOverlap> output);

/// Topological membership keeps all four boundary edges separate from the strict interior.
/// contains(box,x,y) retains the half-open pixel convention.
enum class BoxLocation : std::uint8_t { outside, boundary, inside };

/// Classify contact with an edge separately from strict interior membership.
[[nodiscard]] BoxLocation locate(XYXY box, double x, double y);

/// Restrict scalar overloads to box formats, leaving other geometric types independent.
template <class T>
concept BoxFormat = std::same_as<T, XYXY> || std::same_as<T, XYWH> || std::same_as<T, CXCYWH>;

/// Scalar counterparts use the same validation, arithmetic and range errors as a batch.
template <BoxFormat To, BoxFormat From>
    requires(!std::same_as<To, From>)
[[nodiscard]] To convert(From input) {
    To out;
    convert(std::span<const From>{&input, 1}, std::span<To>{&out, 1});
    return out;
}

/// Return dimensions, center, area and width-to-height ratio for one continuous box.
template <BoxFormat Box>
[[nodiscard]] BoxMetrics measure(Box input) {
    BoxMetrics out;
    measure(std::span<const Box>{&input, 1}, std::span<BoxMetrics>{&out, 1});
    return out;
}

/// Clip one box with the same visibility and degeneracy rules as the batch overload.
[[nodiscard]] inline ClippedBox clip(XYXY input, XYXY window) {
    ClippedBox out;
    clip({&input, 1}, window, {&out, 1});
    return out;
}

/// Divide by the frame dimensions without clipping or changing the box format.
template <BoxFormat Box>
[[nodiscard]] Box normalize(Box input, Size2 size) {
    Box out;
    normalize(std::span<const Box>{&input, 1}, size, std::span<Box>{&out, 1});
    return out;
}

/// Scale a relative box into frame units without rounding its coordinates.
template <BoxFormat Box>
[[nodiscard]] Box denormalize(Box input, Size2 size) {
    Box out;
    denormalize(std::span<const Box>{&input, 1}, size, std::span<Box>{&out, 1});
    return out;
}

/// Report malformed geometry and, for a valid box, optional containment in bounds.
template <BoxFormat Box>
[[nodiscard]] BoxCheck validate(Box input, std::optional<XYXY> bounds = {}) {
    BoxCheck out;
    validate(std::span<const Box>{&input, 1}, std::span<BoxCheck>{&out, 1}, bounds);
    return out;
}

} // namespace didpix::geo

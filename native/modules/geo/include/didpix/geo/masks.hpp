#pragma once

/// @file
/// Binary masks in row-major order, with x increasing first. One mask describes
/// one region. Independent instances may overlap. File-specific encodings,
/// class IDs and ignore policies belong to callers.
///
/// Views borrow their buffers for the call. Outputs must be disjoint from all
/// inputs. Invalid arguments throw std::invalid_argument except during inspection.
/// Discard batch output on failure. No operation changes the source.

#include <didpix/geo/boxes.hpp>

#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <variant>
#include <vector>

namespace didpix::geo {

/// Width and height in pixels. Either dimension may be zero.
struct MaskSize {
    std::uint32_t width, height;
    bool operator==(const MaskSize &) const = default;
};

/// One byte per pixel, either 0 (background) or 1 (foreground), without padding.
struct Mask {
    MaskSize size;
    std::span<const std::uint8_t> pixels;
};

/// Alternating background and foreground lengths across row boundaries.
/// Only the initial background count may be zero. A zero-pixel grid has no runs.
struct RLE {
    MaskSize size;
    std::span<const std::uint64_t> counts;
};

/// Either storage form is accepted without converting the input.
using MaskView = std::variant<Mask, RLE>;
/// Owned lengths for use with an RLE view of the same dimensions.
using Counts = std::vector<std::uint64_t>;

/// The first structural or value error. Size mismatch includes short and long streams.
enum class MaskIssue { none, size_mismatch, nonbinary, zero_run };
/// Inspect a view, checking the complete stream without expanding it.
[[nodiscard]] MaskIssue validate(MaskView mask);

/// Return canonical run lengths, optionally limiting output to max_counts entries.
/// Exceeding the limit throws std::length_error.
[[nodiscard]] Counts encode(Mask mask, std::size_t max_counts = std::dynamic_extent);

/// Pixel window with a top-left origin and nonnegative dimensions.
struct MaskWindow {
    std::uint32_t x, y, width, height;
};

/// Decode into exactly width * height caller-owned bytes. Validate before writing.
void decode(RLE mask, std::span<std::uint8_t> output);
/// Decode just the requested window into packed rows. It must fit the input grid.
/// Work is bounded by the count stream and window size, even for long skipped runs.
void decode(RLE mask, MaskWindow window, std::span<std::uint8_t> output);

/// Number of foreground pixels and their tight half-open bounding box.
/// No foreground means no bounds, even for a nonempty grid.
struct MaskMetrics {
    std::uint64_t area;
    std::optional<XYXY> bounds;
    bool operator==(const MaskMetrics &) const = default;
};
/// Count foreground pixels without decoding compressed input.
[[nodiscard]] std::uint64_t area(MaskView mask);
/// Compute area and bounds together. A pixel at (x,y) ends at (x+1,y+1).
[[nodiscard]] MaskMetrics measure(MaskView mask);
/// Return just the tight bounds.
[[nodiscard]] std::optional<XYXY> bounds(MaskView mask);

/// Neighborhood by shared edges or by shared edges and corners.
enum class Connectivity { four, eight };
/// Area and half-open bounds of one nonempty component.
struct MaskComponent {
    std::uint64_t area;
    XYXY bounds;
    bool operator==(const MaskComponent &) const = default;
};
/// Return components in first-foreground-pixel order. If supplied, labels has
/// exactly one slot per pixel, with zero for background and i+1 for result i.
/// Omit labels to keep compressed inputs sparse. Label overflow throws std::length_error.
[[nodiscard]] std::vector<MaskComponent> components(MaskView mask, Connectivity connectivity,
                                                    std::span<std::uint32_t> labels = {});

/// Set difference keeps pixels in the first operand only.
enum class MaskOp { intersection, unite, difference, symmetric_difference };
/// Apply a set operation on equal grids, writing exactly one byte per pixel.
void combine(MaskView a, MaskView b, MaskOp op, std::span<std::uint8_t> output);
/// Produce canonical counts directly. Exceeding max_counts throws std::length_error.
[[nodiscard]] Counts combine_runs(MaskView a, MaskView b, MaskOp op,
                                  std::size_t max_counts = std::dynamic_extent);
/// Invert foreground and background on the same grid.
void complement(MaskView mask, std::span<std::uint8_t> output);
/// Invert into canonical counts, respecting the same output limit as encode.
[[nodiscard]] Counts complement_runs(MaskView mask, std::size_t max_counts = std::dynamic_extent);

/// Exact pixel counts. Both ratios are undefined when the union is empty.
struct MaskOverlap {
    std::uint64_t intersection_area, union_area;
    std::optional<double> iou, dice;
    bool operator==(const MaskOverlap &) const = default;
};

/// Compare equal grids. Two RLE inputs require only a traversal of their counts.
[[nodiscard]] MaskOverlap overlap(MaskView a, MaskView b);
/// Compare corresponding pairs, allowing distinct grid sizes across pairs.
void overlap(std::span<const MaskView> a, std::span<const MaskView> b,
             std::span<MaskOverlap> output);
/// Compare one reference with every candidate in order.
void overlap(MaskView reference, std::span<const MaskView> candidates,
             std::span<MaskOverlap> output);
/// Score selected pairs only, preserving duplicates. Invalid indices throw std::out_of_range.
void overlap_pairs(std::span<const MaskView> a, std::span<const MaskView> b,
                   std::span<const BoxPair> pairs, std::span<MaskOverlap> output);
/// Write the requested Cartesian block in row-major order without a second score matrix.
void overlap_block(std::span<const MaskView> a, std::span<const MaskView> b,
                   std::span<MaskOverlap> output);

} // namespace didpix::geo

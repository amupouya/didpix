#pragma once

/// @file
/// Ordered points in a common coordinate frame and unit system.
/// An absent point keeps its index. Its initialized coordinates may be
/// nonfinite and are excluded from geometric calculations.
///
/// Spans are borrowed only for the call. Row-wise outputs must match the input
/// length and be disjoint from all inputs and each other. Invalid contracts
/// and nonfinite present points throw `std::invalid_argument` unless noted.
/// A requested distance outside the finite double range throws `std::range_error`.
/// Discard output on failure because earlier rows may already be written.

#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>

namespace didpix::geo {

/// A position in the plane. The origin is a valid position.
struct Point2 {
    double x, y;
    bool operator==(const Point2 &) const = default;
};

/// A spatial position with an explicit third coordinate.
struct Point3 {
    double x, y, z;
    bool operator==(const Point3 &) const = default;
};

/// Empty means all rows are present. Otherwise supply one byte per row
/// (0 for missing, 1 for present), independent of visibility or confidence.
using Presence = std::span<const std::uint8_t>;

/// Missing takes precedence over the stored coordinates.
enum class PointStatus : std::uint8_t { valid, missing, nonfinite };

/// Classify every row, reporting nonfinite coordinates without throwing.
void validate(std::span<const Point2> input, std::span<PointStatus> output, Presence mask = {});
/// Inspect all three coordinates of each present row without removing any row.
void validate(std::span<const Point3> input, std::span<PointStatus> output, Presence mask = {});

/// Euclidean distance in the input units.
[[nodiscard]] double distance(Point2 a, Point2 b);
/// Euclidean distance including the z component.
[[nodiscard]] double distance(Point3 a, Point3 b);

/// Measure aligned pairs. Either missing operand produces an empty result at that index.
void distance(std::span<const Point2> a, std::span<const Point2> b,
              std::span<std::optional<double>> output, Presence mask_a = {}, Presence mask_b = {});
/// Measure aligned spatial pairs with independent presence masks.
void distance(std::span<const Point3> a, std::span<const Point3> b,
              std::span<std::optional<double>> output, Presence mask_a = {}, Presence mask_b = {});

/// Measure from a finite reference to each point, leaving missing results empty.
void distance(Point2 reference, std::span<const Point2> input,
              std::span<std::optional<double>> output, Presence mask = {});
/// Measure spatial distances from a finite reference in input order.
void distance(Point3 reference, std::span<const Point3> input,
              std::span<std::optional<double>> output, Presence mask = {});

/// Extreme values on one axis and the first input index attaining each.
struct AxisExtrema {
    double min, max;
    std::size_t min_index, max_index;
    bool operator==(const AxisExtrema &) const = default;
};

/// Independent ranges on the two planar axes. Zero spans are valid.
struct Extrema2 {
    AxisExtrema x, y;
};

/// Independent ranges on the three spatial axes.
struct Extrema3 {
    AxisExtrema x, y, z;
};

/// Reduce present rows in one pass. Return an empty result if none are present.
[[nodiscard]] std::optional<Extrema2> extrema(std::span<const Point2> input, Presence mask = {});
/// Keep original row indices, including gaps. Equal values retain the first index.
[[nodiscard]] std::optional<Extrema3> extrema(std::span<const Point3> input, Presence mask = {});

/// Index in the original candidate span and Euclidean distance to the query.
struct Nearest {
    std::size_t index;
    double distance;
};

/// Find the first closest present point in one scan, or return an empty result.
/// @throws std::range_error if every present candidate's distance overflows.
[[nodiscard]] std::optional<Nearest> nearest(Point2 query, std::span<const Point2> candidates,
                                             Presence mask = {});
/// Search in all three dimensions. Equal distances favor the smallest input index.
/// The query must be finite even when the candidate span is empty.
[[nodiscard]] std::optional<Nearest> nearest(Point3 query, std::span<const Point3> candidates,
                                             Presence mask = {});

/// Reorder points and presence together with `output[i] = input[order[i]]`.
/// Each source index must occur exactly once. Missing rows keep their stored values.
/// Supply one output mask byte per point even when the input mask is empty.
/// @throws std::out_of_range for an index outside the input.
/// @throws std::invalid_argument for a repeated index.
void permute(std::span<const Point2> input, std::span<const std::size_t> order,
             std::span<Point2> output, std::span<std::uint8_t> output_mask, Presence mask = {});
/// Apply a bijection to spatial points and their presence without changing coordinates.
/// The output mask is required and doubles as workspace during validation.
void permute(std::span<const Point3> input, std::span<const std::size_t> order,
             std::span<Point3> output, std::span<std::uint8_t> output_mask, Presence mask = {});

} // namespace didpix::geo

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

#include <cmath>
#include <stdexcept>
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

/// Non-throwing classification for coordinate consumers.
inline bool finite(Point2 p) noexcept {
    return std::isfinite(p.x) && std::isfinite(p.y);
}

inline bool finite(Point3 p) noexcept {
    return std::isfinite(p.x) && std::isfinite(p.y) && std::isfinite(p.z);
}

template <class Point>
inline void require_finite(Point p) {
    if (!finite(p)) {
        throw std::invalid_argument("Nonfinite point");
    }
}

/// Validate optional row count once. Inspect individual flags during the data pass.
inline void check_presence(Presence mask, std::size_t count) {
    if (!mask.empty() && mask.size() != count) {
        throw std::invalid_argument("Presence length mismatch");
    }
}

inline bool present(Presence mask, std::size_t i) {
    if (mask.empty()) {
        return true;
    }
    if (i >= mask.size()) {
        throw std::out_of_range("Presence index");
    }
    if (mask[i] > 1) {
        throw std::invalid_argument("Presence must be binary");
    }
    return mask[i] != 0;
}

/// Free vectors have direction and magnitude but no origin. Elementary component
/// arithmetic follows floating-point rules. Distances and unit vectors are checked.
struct Vec2 {
    double x, y;
    bool operator==(const Vec2 &) const = default;
};

struct Vec3 {
    double x, y, z;
    bool operator==(const Vec3 &) const = default;
};

constexpr Vec2 operator-(Point2 a, Point2 b) {
    return {a.x - b.x, a.y - b.y};
}

constexpr Vec3 operator-(Point3 a, Point3 b) {
    return {a.x - b.x, a.y - b.y, a.z - b.z};
}

constexpr Point2 operator+(Point2 p, Vec2 v) {
    return {p.x + v.x, p.y + v.y};
}

constexpr Point3 operator+(Point3 p, Vec3 v) {
    return {p.x + v.x, p.y + v.y, p.z + v.z};
}

constexpr Vec2 operator+(Vec2 a, Vec2 b) {
    return {a.x + b.x, a.y + b.y};
}

constexpr Vec3 operator+(Vec3 a, Vec3 b) {
    return {a.x + b.x, a.y + b.y, a.z + b.z};
}

constexpr Vec2 operator-(Vec2 a, Vec2 b) {
    return {a.x - b.x, a.y - b.y};
}

constexpr Vec3 operator-(Vec3 a, Vec3 b) {
    return {a.x - b.x, a.y - b.y, a.z - b.z};
}

constexpr Vec2 operator*(Vec2 a, double s) {
    return {a.x * s, a.y * s};
}

constexpr Vec3 operator*(Vec3 a, double s) {
    return {a.x * s, a.y * s, a.z * s};
}

constexpr double dot(Vec2 a, Vec2 b) {
    return a.x * b.x + a.y * b.y;
}

constexpr double dot(Vec3 a, Vec3 b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

/// Signed planar area and right-handed spatial cross product. Use robust predicates for topology.
constexpr double cross(Vec2 a, Vec2 b) {
    return a.x * b.y - a.y * b.x;
}

constexpr Vec3 cross(Vec3 a, Vec3 b) {
    return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
}

/// Return the Euclidean length in the vector's own units.
[[nodiscard]] double norm(Vec2 v);

/// Return the Euclidean length including the third axis.
[[nodiscard]] double norm(Vec3 v);

/// A zero vector has no direction. Nonfinite components throw std::invalid_argument.
[[nodiscard]] Vec2 unit(Vec2 v);

/// Normalize a spatial direction. A zero vector has no direction.
[[nodiscard]] Vec3 unit(Vec3 v);

} // namespace didpix::geo

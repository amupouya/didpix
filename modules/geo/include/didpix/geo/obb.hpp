#pragma once

/// @file
/// Oriented rectangles in continuous planar coordinates. Angles are in radians
/// from +x towards +y, visually clockwise in images with y increasing downwards.
/// All fields must be finite and both full extents must be positive.
///
/// Batch outputs are caller-owned, disjoint from inputs and aligned by index.
/// Discard output on failure. Invalid inputs throw std::invalid_argument and
/// unrepresentable results throw std::range_error unless documented otherwise.

#include <didpix/geo/boxes.hpp>
#include <didpix/geo/coords.hpp>
#include <didpix/geo/polys.hpp>

#include <array>
#include <optional>
#include <span>

namespace didpix::geo {

/// Center, full extents along the local axes and direction of the width axis.
struct OBB {
    double cx, cy, w, h, angle;

    /// Require an explicit angle to distinguish an OBB from four box coordinates.
    constexpr OBB(double cx, double cy, double w, double h, double angle)
        : cx(cx), cy(cy), w(w), h(h), angle(angle) {}

    constexpr OBB() = default;
    bool operator==(const OBB &) const = default;
};

/// Inspect one rectangle without changing dimensions or reducing the angle.
[[nodiscard]] BoxIssue validate(OBB box);

/// Inspect each row independently. Nonfinite fields take precedence.
void validate(std::span<const OBB> boxes, std::span<BoxIssue> output);

/// Return the equivalent rectangle with w >= h and angle in [-pi/2, pi/2).
/// Squares have period pi/2 and use [-pi/4, pi/4). Never snap near-squares.
[[nodiscard]] OBB canonical(OBB box);

/// Canonicalize an aligned batch without changing its source.
void canonical(std::span<const OBB> boxes, std::span<OBB> output);

/// Four vertices in cyclic boundary order, without a repeated closing vertex.
using Quad = std::array<Point2, 4>;

/// Start at local (-w/2,-h/2), follow the width axis, then the height axis.
/// The order is counterclockwise in numerical coordinates. Preserve the input axes.
[[nodiscard]] Quad corners(OBB box);

/// Write one ordered quadrilateral per rectangle.
void corners(std::span<const OBB> boxes, std::span<Quad> output);

/// Recover a canonical box only if the supplied coordinates form an exact
/// rectangle in either cyclic direction. Return no value for a non-rectangle.
/// Rounded vertices may lose exact right angles. Use fit_obb for approximation.
[[nodiscard]] std::optional<OBB> from_corners(const Quad &quad);

/// Minimum-area enclosing rectangle of unordered points. Interior points and
/// repeats are allowed. Empty, point and collinear sets have no positive-area fit.
/// Fitting is an explicit approximation. Equal-area minima need not be unique.
[[nodiscard]] std::optional<OBB> fit_obb(std::span<const Point2> points);

/// Fit all components of a validated region together. Holes, gaps and concavities
/// can be filled by the enclosing rectangle. The empty region has no fit.
[[nodiscard]] std::optional<OBB> fit_obb(PolyView region);

/// Area in squared coordinate units, independent of angle and center.
[[nodiscard]] double area(OBB box);

/// Axis-aligned extent of the four represented corners.
[[nodiscard]] XYXY bounds(OBB box);

/// Write one axis-aligned envelope per oriented rectangle.
void bounds(std::span<const OBB> boxes, std::span<XYXY> output);

/// Classify a point against the four closed edges of the rectangle.
[[nodiscard]] Location locate(OBB box, Point2 point);

/// Classify a batch using a single set of corners.
void locate(OBB box, std::span<const Point2> points, std::span<Location> output);

/// Strict interior membership.
[[nodiscard]] bool contains(OBB box, Point2 point);

/// Interior or boundary membership.
[[nodiscard]] bool covers(OBB box, Point2 point);

/// Full rectangle coverage, allowing coincident edges.
[[nodiscard]] bool covers(OBB outer, OBB inner);

/// Return the actual shared area as a polygon, empty for point or edge contact.
[[nodiscard]] Polys intersection(OBB a, OBB b);

/// Crop to an axis-aligned window without refitting the remaining vertices.
[[nodiscard]] Polys clip(OBB box, XYXY window);

/// Intersection area, union area and IoU of two positive-area rectangles.
/// Edge and corner contacts have zero IoU.
[[nodiscard]] BoxOverlap overlap(OBB a, OBB b);

/// Compare corresponding boxes. All three spans must have the same size.
void overlap(std::span<const OBB> a, std::span<const OBB> b, std::span<BoxOverlap> output);

/// Compare a single reference against a batch in source order.
void overlap(OBB reference, std::span<const OBB> boxes, std::span<BoxOverlap> output);

/// Score only the selected pairs, preserving duplicates and input order.
/// Out-of-range indices throw std::out_of_range.
void overlap_pairs(std::span<const OBB> a, std::span<const OBB> b, std::span<const BoxPair> pairs,
                   std::span<BoxOverlap> output);

/// Fill a caller-sized Cartesian block in row-major order with no hidden score matrix.
void overlap_block(std::span<const OBB> a, std::span<const OBB> b, std::span<BoxOverlap> output);

} // namespace didpix::geo

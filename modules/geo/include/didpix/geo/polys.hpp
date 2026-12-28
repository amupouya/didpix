#pragma once

/// @file
/// Planar polygons in a common coordinate frame. Outer rings and holes have
/// explicit roles independent of winding. Rings close implicitly. Input may
/// repeat the first vertex once at the end. No operation repairs topology.
///
/// A collection with no components represents the empty region. All operations
/// except validation reject malformed geometry with std::invalid_argument.
/// Results outside the representable range throw std::range_error.
/// Batch outputs must be disjoint from inputs. Discard output after a failure
/// because preceding rows may have been written. Backend failures throw std::runtime_error.

#include <didpix/geo/boxes.hpp>
#include <didpix/geo/coords.hpp>

#include <array>
#include <cstdint>
#include <optional>
#include <span>
#include <string>
#include <vector>

namespace didpix::geo {

/// Ordered boundary vertices. A valid ring has at least three distinct corners.
using Ring = std::vector<Point2>;

/// A single shell and its excluded interiors.
struct Polygon {
    Ring shell;
    std::vector<Ring> holes;
    bool operator==(const Polygon &) const = default;
};

/// Owned, potentially disconnected area. Separate components may meet at points.
using Polys = std::vector<Polygon>;

/// A borrowed collection used for the duration of a call.
using PolyView = std::span<const Polygon>;

/// Structural issues are distinguished from invalid spatial relationships.
enum class PolyIssue : std::uint8_t {
    none,
    too_short,
    nonfinite,
    duplicate_vertex,
    invalid_topology
};

/// First failure, including a diagnostic location when available.
struct PolyCheck {
    PolyIssue issue = PolyIssue::none;
    std::optional<Point2> location;
    std::string reason;
};

/// Inspect all components together, including intersections between rings.
[[nodiscard]] PolyCheck validate(PolyView input);

/// Direction in numeric Cartesian axes. Increasing image y reverses the visual sense.
enum class Winding : std::uint8_t { clockwise, counterclockwise };

/// Inspect the direction of a simple ring without changing the order of its vertices.
[[nodiscard]] Winding winding(std::span<const Point2> ring);

/// Signed area in squared input units. Counterclockwise rings have positive area.
[[nodiscard]] double signed_area(std::span<const Point2> ring);

/// Region measurements. The perimeter includes hole boundaries. An empty
/// region has zero area and perimeter with no centroid or bounding box.
struct PolyMetrics {
    double area, perimeter;
    std::optional<Point2> centroid;
    std::optional<XYXY> bounds;
};

/// Measure the whole region, subtracting holes regardless of their winding.
[[nodiscard]] PolyMetrics measure(PolyView input);

/// Return the filled area in squared coordinates.
[[nodiscard]] double area(PolyView input);

/// A hole interior is outside the region. All ring edges are boundaries.
enum class Location : std::uint8_t { outside, boundary, inside };

/// Classify a point relative to the filled region.
[[nodiscard]] Location locate(PolyView region, Point2 point);

/// Prepare the region once for all queries. Keep query order and length.
void locate(PolyView region, std::span<const Point2> points, std::span<Location> output);

/// True only for interior points.
[[nodiscard]] bool contains(PolyView region, Point2 point);

/// True for interior and boundary points, including hole edges.
[[nodiscard]] bool covers(PolyView region, Point2 point);

/// Test whether every point of a nonempty candidate belongs to the closed region.
[[nodiscard]] bool covers(PolyView region, PolyView candidate);

/// Boolean results keep only two-dimensional pieces. Returned rings are open,
/// ordered from their smallest (x,y) vertex, with counterclockwise shells and
/// clockwise holes. Isolated point and edge contacts contribute no area.
[[nodiscard]] Polys intersection(PolyView a, PolyView b);

/// Combine the filled interiors of both regions.
[[nodiscard]] Polys unite(PolyView a, PolyView b);

/// Keep the portion of a outside b.
[[nodiscard]] Polys difference(PolyView a, PolyView b);

/// Keep areas covered by exactly one of the inputs.
[[nodiscard]] Polys symmetric_difference(PolyView a, PolyView b);

/// Intersect with a finite, positive-area rectangle in the original coordinates.
[[nodiscard]] Polys clip(PolyView input, XYXY window);

/// Filled intersection and union areas. Only two empty regions have undefined IoU.
struct PolyOverlap {
    double intersection_area, union_area;
    std::optional<double> iou;
};

/// Compute area overlap without exporting the intersection vertices.
[[nodiscard]] PolyOverlap overlap(PolyView a, PolyView b);

/// Score corresponding pairs. The three spans must have the same length.
void overlap(std::span<const Polys> a, std::span<const Polys> b, std::span<PolyOverlap> output);

/// Validate and measure the reference once. Write one score per candidate.
void overlap(PolyView reference, std::span<const Polys> candidates, std::span<PolyOverlap> output);

/// Minimum-area enclosing rectangle in boundary order. Empty or collinear inputs have no rectangle.
[[nodiscard]] std::optional<std::array<Point2, 4>>
minimum_rectangle(std::span<const Point2> points);

/// Enclose the union of all components after validating topology.
[[nodiscard]] std::optional<std::array<Point2, 4>> minimum_rectangle(PolyView region);

} // namespace didpix::geo

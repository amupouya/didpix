#pragma once

/// @file
/// Directed segments and open paths in one coordinate frame. Endpoints are
/// included. A repeated pair represents a point at parameter zero. Missing
/// vertices separate runs and keep their original indices.
///
/// Spans are borrowed for one call. Aligned batches have equal lengths.
/// Outputs must be disjoint from all inputs and each other. Invalid contracts
/// and nonfinite present coordinates throw `std::invalid_argument`. Unrepresentable
/// results throw `std::range_error`. Discard output following a row error.

#include <didpix/geo/points.hpp>

namespace didpix::geo {

/// Directed planar segment from a to b.
struct Segment2 {
    Point2 a, b;
};
/// Directed spatial segment from a to b.
struct Segment3 {
    Point3 a, b;
};

/// Sign of the determinant of b-a and c-a, in numeric axis order.
[[nodiscard]] int orientation(Point2 a, Point2 b, Point2 c);
/// Test whether four spatial points lie in a common plane.
[[nodiscard]] bool coplanar(Point3 a, Point3 b, Point3 c, Point3 d);
/// Test collinearity on the full supporting line, including repeated points.
[[nodiscard]] bool collinear(Point2 a, Point2 b, Point2 c);
/// Test collinearity in all three coordinate planes.
[[nodiscard]] bool collinear(Point3 a, Point3 b, Point3 c);
/// Test closed segment membership, including a zero-length segment.
[[nodiscard]] bool on_segment(Segment2 segment, Point2 point);
/// Test spatial segment membership without projecting away any axis.
[[nodiscard]] bool on_segment(Segment3 segment, Point3 point);

/// One signed turn per aligned triple.
void orientation(std::span<const Point2> a, std::span<const Point2> b, std::span<const Point2> c,
                 std::span<int> output);
/// One byte per quadruple, 1 for coplanar and 0 otherwise.
void coplanar(std::span<const Point3> a, std::span<const Point3> b, std::span<const Point3> c,
              std::span<const Point3> d, std::span<std::uint8_t> output);
/// One byte per planar triple, 1 for collinear and 0 otherwise.
void collinear(std::span<const Point2> a, std::span<const Point2> b, std::span<const Point2> c,
               std::span<std::uint8_t> output);
/// One byte per spatial triple, 1 for collinear and 0 otherwise.
void collinear(std::span<const Point3> a, std::span<const Point3> b, std::span<const Point3> c,
               std::span<std::uint8_t> output);
/// Test aligned planar segment and point pairs.
void on_segment(std::span<const Segment2> segments, std::span<const Point2> points,
                std::span<std::uint8_t> output);
/// Test aligned spatial segment and point pairs.
void on_segment(std::span<const Segment3> segments, std::span<const Point3> points,
                std::span<std::uint8_t> output);

/// Orthogonal foot, directed parameter and distance from the query.
template <class Point> struct Projection {
    Point point;
    double t, distance;
};
/// Nearest point on the closed segment. A repeated pair has t = 0.
[[nodiscard]] Projection<Point2> project(Segment2 segment, Point2 query);
/// Project on the infinite line through distinct endpoints, allowing t outside [0,1].
[[nodiscard]] Projection<Point2> project_line(Segment2 line, Point2 query);
/// Project aligned queries onto closed segments.
void project(std::span<const Segment2> segments, std::span<const Point2> queries,
             std::span<Projection<Point2>> output);
/// Project aligned queries onto supporting lines.
void project_line(std::span<const Segment2> lines, std::span<const Point2> queries,
                  std::span<Projection<Point2>> output);
/// Nearest point on the closed segment. A repeated pair has t = 0.
[[nodiscard]] Projection<Point3> project(Segment3 segment, Point3 query);
/// Project on the infinite line through distinct endpoints, allowing t outside [0,1].
[[nodiscard]] Projection<Point3> project_line(Segment3 line, Point3 query);
/// Project aligned queries onto closed segments.
void project(std::span<const Segment3> segments, std::span<const Point3> queries,
             std::span<Projection<Point3>> output);
/// Project aligned queries onto supporting lines.
void project_line(std::span<const Segment3> lines, std::span<const Point3> queries,
                  std::span<Projection<Point3>> output);

/// Geometric dimension of a retained portion of a segment.
enum class HitKind { empty, point, interval };

/// A common position with parameters on the first and second segments.
template <class Point> struct Crossing {
    Point point;
    double t, u;
};
/// The two ends coincide for point contact. Ignore both for empty results.
template <class Point> struct Intersection {
    HitKind kind = HitKind::empty;
    Crossing<Point> first{}, last{};
};
/// Intersect closed segments, ordering any overlap along the first segment.
[[nodiscard]] Intersection<Point2> intersect(Segment2 a, Segment2 b);
/// Intersect corresponding pairs without constructing an all-pairs table.
void intersect(std::span<const Segment2> a, std::span<const Segment2> b,
               std::span<Intersection<Point2>> output);
/// Intersect closed segments, ordering any overlap along the first segment.
[[nodiscard]] Intersection<Point3> intersect(Segment3 a, Segment3 b);
/// Intersect corresponding pairs without constructing an all-pairs table.
void intersect(std::span<const Segment3> a, std::span<const Segment3> b,
               std::span<Intersection<Point3>> output);

/// Closest positions with their respective parameters and Euclidean separation.
template <class Point> struct SegmentDistance {
    Point first, second;
    double t, u, distance;
};
/// Minimize over both closed segments. Ties use the smallest (t,u) in that order.
[[nodiscard]] SegmentDistance<Point2> distance(Segment2 a, Segment2 b);
/// Compute one closest pair per aligned row.
void distance(std::span<const Segment2> a, std::span<const Segment2> b,
              std::span<SegmentDistance<Point2>> output);
/// Minimize over both closed segments. Ties use the smallest (t,u) in that order.
[[nodiscard]] SegmentDistance<Point3> distance(Segment3 a, Segment3 b);
/// Compute one closest pair per aligned row.
void distance(std::span<const Segment3> a, std::span<const Segment3> b,
              std::span<SegmentDistance<Point3>> output);

/// Sum the lengths of open runs. Optional per-vertex prefixes restart at
/// zero in each run and are empty for missing vertices.
[[nodiscard]] double length(std::span<const Point2> path, Presence mask = {},
                            std::span<std::optional<double>> prefix = {});
/// Sum the lengths of open runs. Optional per-vertex prefixes restart at
/// zero in each run and are empty for missing vertices.
[[nodiscard]] double length(std::span<const Point3> path, Presence mask = {},
                            std::span<std::optional<double>> prefix = {});

/// Index of the source edge start, or the vertex itself for an isolated point.
struct PathLocation {
    std::size_t index;
    double t;
    bool isolated;
};
/// Closest position on an open path, in the original coordinate frame.
template <class Point> struct PathHit {
    Point point;
    PathLocation source;
    double distance;
};
/// Search edges and isolated vertices. Ties favor the earliest source index.
/// Return an empty result if no vertex is present.
[[nodiscard]] std::optional<PathHit<Point2>>
nearest_on_path(Point2 query, std::span<const Point2> path, Presence mask = {});
/// Search edges and isolated vertices. Ties favor the earliest source index.
/// Return an empty result if no vertex is present.
[[nodiscard]] std::optional<PathHit<Point3>>
nearest_on_path(Point3 query, std::span<const Point3> path, Presence mask = {});

/// One slot per source vertex. A nonempty edge slot retains [t0,t1] in input
/// direction. Singleton vertices use t0 = t1 = 0 and set isolated.
template <class Point> struct PathClip {
    HitKind kind = HitKind::empty;
    Point first{}, last{};
    double t0 = 0, t1 = 0;
    bool starts_piece = false, isolated = false;
};
/// Clip to the closed window from lower to upper. Keep tangent contacts,
/// mark each new fragment and leave gaps and unused terminal slots empty.
void clip(std::span<const Point2> path, Point2 lower, Point2 upper,
          std::span<PathClip<Point2>> output, Presence mask = {});
/// Clip to the closed window from lower to upper. Keep tangent contacts,
/// mark each new fragment and leave gaps and unused terminal slots empty.
void clip(std::span<const Point3> path, Point3 lower, Point3 upper,
          std::span<PathClip<Point3>> output, Presence mask = {});

/// Inclusive source indices for one pending simplification interval.
struct PathRange {
    std::size_t first, last;
};
/// Caller-owned scratch. Supply one flag and one range per input vertex.
struct SimplifyScratch {
    std::span<std::uint8_t> keep;
    std::span<PathRange> pending;
};
/// Apply Douglas–Peucker separately to each run. Provide N index slots.
/// Return the number of retained indices in ascending source order. Keep
/// the original mask to separate runs. Worst-case work is quadratic.
[[nodiscard]] std::size_t simplify(std::span<const Point2> path, double tolerance,
                                   std::span<std::size_t> indices, SimplifyScratch scratch,
                                   Presence mask = {});
/// Apply Douglas–Peucker separately to each run. Provide N index slots.
/// Return the number of retained indices in ascending source order. Keep
/// the original mask to separate runs. Worst-case work is quadratic.
[[nodiscard]] std::size_t simplify(std::span<const Point3> path, double tolerance,
                                   std::span<std::size_t> indices, SimplifyScratch scratch,
                                   Presence mask = {});

} // namespace didpix::geo

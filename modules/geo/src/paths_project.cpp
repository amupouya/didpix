#include "paths_ops.hpp"
#include "paths_metric.hpp"

namespace didpix::geo {

namespace {

template <class Segment, class Point>
Projection<Point> project_checked(Segment s, Point p, bool line) {
    path_detail::check_segment(s);
    require_finite(p);

    // Keep the projection in the working precision through the distance calculation. Narrow
    // only the completed result.
    const auto foot = path_detail::project_to(s, p, line);
    return {path_detail::point<Point>(foot.point), path_detail::narrow(foot.t),
            path_detail::narrow(foot.distance)};
}

} // namespace

Projection<Point2> project(Segment2 s, Point2 p) {
    return project_checked(s, p, false);
}

Projection<Point2> project_line(Segment2 s, Point2 p) {
    return project_checked(s, p, true);
}

void project(std::span<const Segment2> a, std::span<const Point2> b,
             std::span<Projection<Point2>> output) {
    path_detail::aligned(output, [](Segment2 p, Point2 q) { return project(p, q); }, a, b);
}

void project_line(std::span<const Segment2> a, std::span<const Point2> b,
                  std::span<Projection<Point2>> output) {
    path_detail::aligned(output, [](Segment2 p, Point2 q) { return project_line(p, q); }, a, b);
}

Projection<Point3> project(Segment3 s, Point3 p) {
    return project_checked(s, p, false);
}

Projection<Point3> project_line(Segment3 s, Point3 p) {
    return project_checked(s, p, true);
}

void project(std::span<const Segment3> a, std::span<const Point3> b,
             std::span<Projection<Point3>> output) {
    path_detail::aligned(output, [](Segment3 p, Point3 q) { return project(p, q); }, a, b);
}

void project_line(std::span<const Segment3> a, std::span<const Point3> b,
                  std::span<Projection<Point3>> output) {
    path_detail::aligned(output, [](Segment3 p, Point3 q) { return project_line(p, q); }, a, b);
}

} // namespace didpix::geo

#include "paths_ops.hpp"
#include "paths_metric.hpp"
#include <tuple>

namespace didpix::geo {

namespace {

using namespace path_detail;

Vec cross(Vec a, Vec b) {
    return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
}

template <class Point, class Segment>
SegmentDistance<Point> closest(Segment a, Segment b) {
    const auto hit = intersect(a, b);
    if (hit.kind != HitKind::empty) {
        const auto &[p, t, u] = hit.first;
        return {p, p, t, u, 0};
    }
    const auto p = vec(a.a), q = vec(a.b), r = vec(b.a), s = vec(b.b);
    long double best = std::numeric_limits<long double>::infinity(), t = 0, u = 0;
    const auto consider = [&](long double x, long double y, long double d) {
        if (std::tie(d, x, y) < std::tie(best, t, u)) {
            best = d;
            t = x;
            u = y;
        }
    };
    // These are the four boundary minima of the parameter square.
    const auto a0 = project_to(b, a.a), a1 = project_to(b, a.b);
    const auto b0 = project_to(a, b.a), b1 = project_to(a, b.b);
    consider(0, a0.t, a0.distance);
    consider(1, a1.t, a1.distance);
    consider(b0.t, 0, b0.distance);
    consider(b1.t, 1, b1.distance);

    if constexpr (std::is_same_v<Point, Point3>) {
        // Skew lines can have a strictly interior minimum. Normalize the
        // direction vectors before solving for their common perpendicular.
        const auto m = scale(q - p), n = scale(s - r);
        if (m > 0 && n > 0) {
            const auto v = (q - p) / m, w = (s - r) / n, normal = cross(v, w);
            const auto denom = dot(normal, normal);
            if (denom > 0) {
                const auto x = dot(cross(r - p, w), normal) / denom / m;
                const auto y = dot(cross(r - p, v), normal) / denom / n;
                if (x > 0 && x < 1 && y > 0 && y < 1) {
                    consider(x, y, magnitude(at(p, q, x) - at(r, s, y)));
                }
            }
        }
    }
    return {point<Point>(at(p, q, t)), point<Point>(at(r, s, u)), narrow(t), narrow(u),
            narrow(best)};
}

} // namespace

SegmentDistance<Point2> distance(Segment2 a, Segment2 b) {
    return closest<Point2>(a, b);
}

void distance(std::span<const Segment2> a, std::span<const Segment2> b,
              std::span<SegmentDistance<Point2>> output) {
    path_detail::aligned(output, [](Segment2 p, Segment2 q) { return distance(p, q); }, a, b);
}

SegmentDistance<Point3> distance(Segment3 a, Segment3 b) {
    return closest<Point3>(a, b);
}

void distance(std::span<const Segment3> a, std::span<const Segment3> b,
              std::span<SegmentDistance<Point3>> output) {
    path_detail::aligned(output, [](Segment3 p, Segment3 q) { return distance(p, q); }, a, b);
}

} // namespace didpix::geo

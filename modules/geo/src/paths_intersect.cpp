#include <didpix/geo/pred.hpp>
#include "paths_ops.hpp"
#include "paths_metric.hpp"
#include <array>

namespace didpix::geo {

namespace {

using namespace path_detail;

template <class Segment, class Point>
double parameter(Segment s, Point p) {
    if (p == s.a) {
        return 0;
    }
    if (p == s.b) {
        return 1;
    }
    const auto v = vec(s.b) - vec(s.a), w = vec(p) - vec(s.a);
    const auto m = scale(v);
    if (std::abs(v.x) == m) {
        return narrow(w.x / v.x);
    }
    if (std::abs(v.y) == m) {
        return narrow(w.y / v.y);
    }
    return narrow(w.z / v.z);
}

struct Sides {
    long double a, b, c, d;

    long double span() const {
        return std::max({std::abs(a), std::abs(b), std::abs(c), std::abs(d)});
    }
};

Sides sides(Point2 a, Point2 b, Point2 c, Point2 d) {
    return {turn(c, d, a), turn(c, d, b), turn(a, b, c), turn(a, b, d)};
}

Sides sides(Point3 a, Point3 b, Point3 c, Point3 d) {
    // A coplanar crossing is preserved in any nonsingular coordinate plane.
    const std::array planes{sides(Point2{a.x, a.y}, {b.x, b.y}, {c.x, c.y}, {d.x, d.y}),
                            sides(Point2{a.y, a.z}, {b.y, b.z}, {c.y, c.z}, {d.y, d.z}),
                            sides(Point2{a.z, a.x}, {b.z, b.x}, {c.z, c.x}, {d.z, d.x})};
    return *std::max_element(planes.begin(), planes.end(),
                             [](auto p, auto q) { return p.span() < q.span(); });
}

bool same_side(long double x, long double y) {
    return (x < 0 && y < 0) || (x > 0 && y > 0);
}

template <class Point, class Segment>
Intersection<Point> meet(Segment a, Segment b) {
    check_segment(a);
    check_segment(b);
    if constexpr (std::is_same_v<Point, Point3>) {
        if (!coplanar(a.a, a.b, b.a, b.b)) {
            return {};
        }
    }
    const auto [p, q, r, s] = sides(a.a, a.b, b.a, b.b);
    if (same_side(p, q) || same_side(r, s)) {
        return {};
    }
    if (p && q && r && s) {
        const auto t = p / (p - q), u = r / (r - s);
        Crossing<Point> hit{point<Point>(at(vec(a.a), vec(a.b), t)), narrow(t), narrow(u)};
        return {HitKind::point, hit, hit};
    }
    // Contacts and collinear overlaps always use original endpoints.
    Intersection<Point> result{};
    for (const auto candidate : {a.a, a.b, b.a, b.b}) {
        if (!on_segment(a, candidate) || !on_segment(b, candidate)) {
            continue;
        }
        const Crossing<Point> hit{candidate, parameter(a, candidate), parameter(b, candidate)};
        if (result.kind == HitKind::empty) {
            result = {HitKind::point, hit, hit};
        } else if (hit.point != result.first.point) {
            if (hit.t == result.first.t) {
                throw std::range_error("Overlap parameters collapse");
            }
            result.kind = HitKind::interval;
            if (hit.t < result.first.t) {
                result.first = hit;
            }
            if (hit.t > result.last.t) {
                result.last = hit;
            }
        }
    }
    return result;
}

} // namespace

Intersection<Point2> intersect(Segment2 a, Segment2 b) {
    return meet<Point2>(a, b);
}

void intersect(std::span<const Segment2> a, std::span<const Segment2> b,
               std::span<Intersection<Point2>> output) {
    path_detail::aligned(output, [](Segment2 p, Segment2 q) { return intersect(p, q); }, a, b);
}

Intersection<Point3> intersect(Segment3 a, Segment3 b) {
    return meet<Point3>(a, b);
}

void intersect(std::span<const Segment3> a, std::span<const Segment3> b,
               std::span<Intersection<Point3>> output) {
    path_detail::aligned(output, [](Segment3 p, Segment3 q) { return intersect(p, q); }, a, b);
}

} // namespace didpix::geo

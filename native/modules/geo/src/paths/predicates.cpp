#include "detail.hpp"
#include "common/determinant.hpp"

#include <array>

namespace didpix::geo {
namespace {
bool within(double a, double b, double v) { return std::min(a, b) <= v && v <= std::max(a, b); }
} // namespace

long double path_detail::turn(Point2 a, Point2 b, Point2 c) {
    return detail::determinant<2>(std::array{a.x, a.y, b.x, b.y, c.x, c.y}, [](const auto &v) {
        return (v[2] - v[0]) * (v[5] - v[1]) - (v[3] - v[1]) * (v[4] - v[0]);
    });
}

int orientation(Point2 a, Point2 b, Point2 c) {
    path_detail::require_finite(a);
    path_detail::require_finite(b);
    path_detail::require_finite(c);
    const auto det = path_detail::turn(a, b, c);
    return (det > 0) - (det < 0);
}

bool coplanar(Point3 a, Point3 b, Point3 c, Point3 d) {
    path_detail::require_finite(a);
    path_detail::require_finite(b);
    path_detail::require_finite(c);
    path_detail::require_finite(d);
    return detail::determinant<3>(
               std::array{a.x, a.y, a.z, b.x, b.y, b.z, c.x, c.y, c.z, d.x, d.y, d.z},
               [](const auto &v) {
                   const auto x = v[3] - v[0], y = v[4] - v[1], z = v[5] - v[2];
                   const auto u = v[6] - v[0], w = v[7] - v[1], k = v[8] - v[2];
                   const auto p = v[9] - v[0], q = v[10] - v[1], r = v[11] - v[2];
                   return x * (w * r - k * q) - y * (u * r - k * p) + z * (u * q - w * p);
               }) == 0;
}
bool collinear(Point2 a, Point2 b, Point2 c) { return orientation(a, b, c) == 0; }
bool collinear(Point3 a, Point3 b, Point3 c) {
    path_detail::require_finite(a);
    path_detail::require_finite(b);
    path_detail::require_finite(c);
    return orientation({a.x, a.y}, {b.x, b.y}, {c.x, c.y}) == 0 &&
           orientation({a.x, a.z}, {b.x, b.z}, {c.x, c.z}) == 0 &&
           orientation({a.y, a.z}, {b.y, b.z}, {c.y, c.z}) == 0;
}
bool on_segment(Segment2 s, Point2 p) {
    return collinear(s.a, s.b, p) && within(s.a.x, s.b.x, p.x) && within(s.a.y, s.b.y, p.y);
}
bool on_segment(Segment3 s, Point3 p) {
    return collinear(s.a, s.b, p) && within(s.a.x, s.b.x, p.x) && within(s.a.y, s.b.y, p.y) &&
           within(s.a.z, s.b.z, p.z);
}
void orientation(std::span<const Point2> a, std::span<const Point2> b, std::span<const Point2> c,
                 std::span<int> output) {
    path_detail::aligned(
        output, [](Point2 p, Point2 q, Point2 r) { return orientation(p, q, r); }, a, b, c);
}
void coplanar(std::span<const Point3> a, std::span<const Point3> b, std::span<const Point3> c,
              std::span<const Point3> d, std::span<std::uint8_t> output) {
    path_detail::aligned(
        output, [](Point3 p, Point3 q, Point3 r, Point3 s) { return coplanar(p, q, r, s); }, a, b,
        c, d);
}
void collinear(std::span<const Point2> a, std::span<const Point2> b, std::span<const Point2> c,
               std::span<std::uint8_t> output) {
    path_detail::aligned(
        output, [](Point2 p, Point2 q, Point2 r) { return collinear(p, q, r); }, a, b, c);
}
void on_segment(std::span<const Segment2> a, std::span<const Point2> b,
                std::span<std::uint8_t> output) {
    path_detail::aligned(output, [](Segment2 p, Point2 q) { return on_segment(p, q); }, a, b);
}
void collinear(std::span<const Point3> a, std::span<const Point3> b, std::span<const Point3> c,
               std::span<std::uint8_t> output) {
    path_detail::aligned(
        output, [](Point3 p, Point3 q, Point3 r) { return collinear(p, q, r); }, a, b, c);
}
void on_segment(std::span<const Segment3> a, std::span<const Point3> b,
                std::span<std::uint8_t> output) {
    path_detail::aligned(output, [](Segment3 p, Point3 q) { return on_segment(p, q); }, a, b);
}

} // namespace didpix::geo

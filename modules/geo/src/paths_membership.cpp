#include <didpix/geo/pred.hpp>
#include "paths_ops.hpp"

namespace didpix::geo {

namespace {

// Collinearity tests the entire line. Inclusive bounds on each axis restrict it to the closed
// segment, even when its endpoints coincide.
bool within(double a, double b, double v) {
    return std::min(a, b) <= v && v <= std::max(a, b);
}

} // namespace

bool on_segment(Segment2 s, Point2 p) {
    return collinear(s.a, s.b, p) && within(s.a.x, s.b.x, p.x) && within(s.a.y, s.b.y, p.y);
}

bool on_segment(Segment3 s, Point3 p) {
    return collinear(s.a, s.b, p) && within(s.a.x, s.b.x, p.x) && within(s.a.y, s.b.y, p.y) &&
           within(s.a.z, s.b.z, p.z);
}

void on_segment(std::span<const Segment2> a, std::span<const Point2> b,
                std::span<std::uint8_t> output) {
    path_detail::aligned(output, [](Segment2 p, Point2 q) { return on_segment(p, q); }, a, b);
}

void on_segment(std::span<const Segment3> a, std::span<const Point3> b,
                std::span<std::uint8_t> output) {
    path_detail::aligned(output, [](Segment3 p, Point3 q) { return on_segment(p, q); }, a, b);
}

} // namespace didpix::geo

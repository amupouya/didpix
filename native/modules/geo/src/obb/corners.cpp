#include "detail.hpp"

#include "common/determinant.hpp"
#include <didpix/geo/paths.hpp>

#include <limits>
#include <numeric>

namespace didpix::geo {
namespace {
// Reduce by quarter turns so axis-aligned edges stay axis-aligned exactly.
Point2 axis(double angle) {
    int quadrant = 0;
    const auto r = std::remquo(obb_detail::principal(angle), std::numbers::pi / 2, &quadrant);
    const double c = std::cos(r), s = std::sin(r);
    switch ((quadrant % 4 + 4) % 4) {
    case 0:
        return {c, s};
    case 1:
        return {-s, c};
    case 2:
        return {-c, -s};
    default:
        return {s, -c};
    }
}

// The dot product is the determinant against a quarter-turned vector.
// Use the same exact fallback as path orientation for cancellation and extreme scales.
bool right_angle(Point2 a, Point2 vertex, Point2 b) {
    if (a == vertex || b == vertex)
        return false;
    return detail::determinant<2>(
               std::array{vertex.x, vertex.y, a.x, a.y, b.x, b.y}, [](const auto &v) {
                   return (v[2] - v[0]) * (v[4] - v[0]) + (v[3] - v[1]) * (v[5] - v[1]);
               }) == 0;
}
} // namespace

Quad corners(OBB b) {
    obb_detail::require_valid(b);
    const auto u = axis(b.angle);
    const long double w = b.w / 2.L, h = b.h / 2.L;
    auto vertex = [&](long double x, long double y) {
        const auto px = b.cx + (x * u.x - y * u.y), py = b.cy + (x * u.y + y * u.x);
        constexpr auto max = std::numeric_limits<double>::max();
        if (!(std::abs(px) <= max && std::abs(py) <= max))
            throw std::range_error("Oriented box corner is out of range");
        return Point2{static_cast<double>(px), static_cast<double>(py)};
    };
    const Quad q{vertex(-w, -h), vertex(w, -h), vertex(w, h), vertex(-w, h)};
    // A large translation can collapse a narrow side after conversion to double.
    for (std::size_t i = 0; i < 4; ++i)
        if (orientation(q[i], q[(i + 1) % 4], q[(i + 2) % 4]) <= 0)
            throw std::range_error("Oriented box corners lost precision");
    return q;
}

void corners(std::span<const OBB> boxes, std::span<Quad> output) {
    detail::check_batch(boxes, output);
    for (std::size_t i = 0; i < boxes.size(); ++i)
        output[i] = corners(boxes[i]);
}

OBB obb_detail::rectangle(const Quad &q) {
    const double dx = q[1].x - q[0].x, dy = q[1].y - q[0].y;
    const auto w = std::hypot(dx, dy), h = std::hypot(q[2].x - q[1].x, q[2].y - q[1].y);
    const OBB box{std::midpoint(q[0].x, q[2].x), std::midpoint(q[0].y, q[2].y), w, h,
                  std::atan2(dy, dx)};
    if (validate(box) != BoxIssue::none)
        throw std::range_error("Rectangle parameters are out of range");
    return canonical(box);
}

std::optional<OBB> from_corners(const Quad &q) {
    for (auto p : q)
        detail::require_finite(p);
    // Three non-degenerate right angles force the fourth.
    for (std::size_t i = 0; i < 3; ++i)
        if (!right_angle(q[i], q[i + 1], q[(i + 2) % 4]))
            return std::nullopt;
    return obb_detail::rectangle(q);
}
} // namespace didpix::geo

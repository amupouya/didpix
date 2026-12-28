#include "polys_ops.hpp"
#include <didpix/geo/pred.hpp>

#include <algorithm>
#include <tuple>

namespace didpix::geo {

namespace poly_detail {
Winding direction(std::span<const Point2> v) {
    // At a lexicographic minimum of a simple ring the local turn gives
    // its orientation. Reuse the robust orientation predicate, independent of area.
    const auto it = std::min_element(v.begin(), v.end(), [](Point2 a, Point2 b) {
        return std::tie(a.x, a.y) < std::tie(b.x, b.y);
    });
    const auto prev = it == v.begin() ? v.back() : it[-1];
    const auto next = it + 1 == v.end() ? v.front() : it[1];
    const int sign = orientation(prev, *it, next);
    if (!sign) {
        throw std::invalid_argument("Ring has no winding");
    }
    return sign > 0 ? Winding::counterclockwise : Winding::clockwise;
}

} // namespace poly_detail

Winding winding(std::span<const Point2> ring) {
    poly_detail::check_ring(ring);
    return poly_detail::direction(poly_detail::vertices(ring));
}

} // namespace didpix::geo

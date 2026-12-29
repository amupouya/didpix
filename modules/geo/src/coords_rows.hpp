#pragma once

#include <didpix/geo/coords.hpp>
#include <didpix/buf/access.hpp>

namespace didpix::geo::point_detail {

template <class Point, class Out>
void check_rows(std::span<const Point> input, std::span<Out> out, Presence mask) {
    buf::check_batch(input, out);
    check_presence(mask, input.size());
    buf::disjoint(mask, out);
}

template <class Point>
bool checked_present(std::span<const Point> input, Presence mask, std::size_t i) {
    if (!present(mask, i)) {
        return false;
    }
    require_finite(input[i]);
    return true;
}

// hypot scales components to avoid overflow or underflow during squaring.
inline double norm(Point2 a, Point2 b) {
    return std::hypot(a.x - b.x, a.y - b.y);
}

inline double norm(Point3 a, Point3 b) {
    return std::hypot(a.x - b.x, a.y - b.y, a.z - b.z);
}

} // namespace didpix::geo::point_detail

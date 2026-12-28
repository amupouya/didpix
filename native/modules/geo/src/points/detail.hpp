#pragma once

#include <didpix/geo/points.hpp>
#include "common/point_checks.hpp"

#include <cmath>

namespace didpix::geo::point_detail {

using detail::check_mask;
using detail::check_rows;
using detail::finite;
using detail::present;
using detail::require_finite;

template <class Point>
bool checked_present(std::span<const Point> input, Presence mask, std::size_t i) {
    if (!present(mask, i))
        return false;
    require_finite(input[i]);
    return true;
}

// hypot scales components to avoid overflow or underflow during squaring.
inline double norm(Point2 a, Point2 b) { return std::hypot(a.x - b.x, a.y - b.y); }
inline double norm(Point3 a, Point3 b) { return std::hypot(a.x - b.x, a.y - b.y, a.z - b.z); }

} // namespace didpix::geo::point_detail

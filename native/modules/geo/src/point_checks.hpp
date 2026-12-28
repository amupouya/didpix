#pragma once

#include <didpix/geo/points.hpp>
#include "batch.hpp"
#include <cmath>

namespace didpix::geo::detail {
inline bool finite(Point2 p) { return std::isfinite(p.x) && std::isfinite(p.y); }
inline bool finite(Point3 p) {
    return std::isfinite(p.x) && std::isfinite(p.y) && std::isfinite(p.z);
}

inline void check_mask(Presence mask, std::size_t count) {
    if (!mask.empty() && mask.size() != count)
        throw std::invalid_argument("Presence mask length must match the point count");
}

inline bool present(Presence mask, std::size_t i) {
    if (mask.empty())
        return true;
    if (mask[i] > 1)
        throw std::invalid_argument("Presence must be 0 or 1");
    return mask[i] != 0;
}

template <class Point, class Out>
void check_rows(std::span<const Point> input, std::span<Out> output, Presence mask) {
    check_batch(input, output);
    check_mask(mask, input.size());
    disjoint(mask, output);
}

template <class Point> void require_finite(Point p) {
    if (!finite(p))
        throw std::invalid_argument("Present points must have finite coordinates");
}

} // namespace didpix::geo::detail

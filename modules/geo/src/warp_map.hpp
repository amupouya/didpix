#pragma once

#include <didpix/geo/warp.hpp>

namespace didpix::geo::warp_detail {

inline void check(XYXY box) {
    if (validate(box).issue != BoxIssue::none) {
        throw std::invalid_argument("Invalid warp rectangle");
    }
}

// The homogeneous denominator is linear on an edge. Matching, nonzero
// endpoint signs therefore certify that the entire edge is finite.
inline Point2 vertex(const Map2 &map, Point2 p, int &side) {
    const auto mapped = map_point(map, p);
    if (!mapped.side || (side && mapped.side != side)) {
        throw std::domain_error("Shape crosses the projective horizon");
    }
    side = mapped.side;
    return mapped.point;
}

} // namespace didpix::geo::warp_detail

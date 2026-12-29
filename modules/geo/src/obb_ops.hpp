#pragma once

#include <didpix/geo/obb.hpp>
#include <didpix/buf/access.hpp>

#include <cmath>
#include <numbers>
#include <stdexcept>

namespace didpix::geo::obb_detail {

inline void require_valid(OBB box) {
    if (validate(box) != BoxIssue::none) {
        throw std::invalid_argument("Oriented boxes need finite fields and positive extents");
    }
}

// Beyond a full turn, let libm reduce the argument with its high-precision
// constants. Dividing a large angle by a rounded double pi loses the phase.
inline double principal(double angle) {
    return std::abs(angle) <= 2 * std::numbers::pi ? angle
                                                   : std::atan2(std::sin(angle), std::cos(angle));
}

// Decode an already verified rectangle, including rounded backend output.
OBB rectangle(const Quad &q);
XYXY extent(const Quad &q);

} // namespace didpix::geo::obb_detail

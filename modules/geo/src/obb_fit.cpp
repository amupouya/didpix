#include "obb_ops.hpp"

namespace didpix::geo {

std::optional<OBB> fit_obb(std::span<const Point2> points) {
    if (const auto quad = minimum_rectangle(points)) {
        return obb_detail::rectangle(*quad);
    }
    return std::nullopt;
}

std::optional<OBB> fit_obb(PolyView region) {
    if (const auto quad = minimum_rectangle(region)) {
        return obb_detail::rectangle(*quad);
    }
    return std::nullopt;
}

} // namespace didpix::geo

#include "boxes_ops.hpp"

namespace didpix::geo {

bool contains(XYXY box, double x, double y) {
    box_detail::require_valid(box);
    if (!std::isfinite(x) || !std::isfinite(y)) {
        throw std::invalid_argument("Point must be finite");
    }
    return box.x1 <= x && x < box.x2 && box.y1 <= y && y < box.y2;
}

bool contains(XYXY outer, XYXY inner) {
    box_detail::require_valid(outer);
    box_detail::require_valid(inner);
    return box_detail::encloses(outer, inner);
}

bool touches(XYXY a, XYXY b) {
    box_detail::require_valid(a);
    box_detail::require_valid(b);
    const auto c = box_detail::common_bounds(a, b);
    // A zero span on one axis counts only if there is no gap on the other.
    return c.x1 <= c.x2 && c.y1 <= c.y2 && (c.x1 == c.x2 || c.y1 == c.y2);
}

std::optional<XYXY> intersection(XYXY a, XYXY b) {
    box_detail::require_valid(a);
    box_detail::require_valid(b);
    const auto c = box_detail::common_bounds(a, b);
    if (!box_detail::has_area(c)) {
        return std::nullopt;
    }
    return c;
}

XYXY enclosing(XYXY a, XYXY b) {
    box_detail::require_valid(a);
    box_detail::require_valid(b);
    return {std::min(a.x1, b.x1), std::min(a.y1, b.y1), std::max(a.x2, b.x2), std::max(a.y2, b.y2)};
}

BoxLocation locate(XYXY box, double x, double y) {
    box_detail::require_valid(box);
    if (!std::isfinite(x) || !std::isfinite(y)) {
        throw std::invalid_argument("Point must be finite");
    }
    if (x < box.x1 || x > box.x2 || y < box.y1 || y > box.y2) {
        return BoxLocation::outside;
    }
    if (x == box.x1 || x == box.x2 || y == box.y1 || y == box.y2) {
        return BoxLocation::boundary;
    }
    return BoxLocation::inside;
}

} // namespace didpix::geo

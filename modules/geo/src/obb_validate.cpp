#include "obb_ops.hpp"

#include <utility>

namespace didpix::geo {

BoxIssue validate(OBB b) {
    if (!std::isfinite(b.cx) || !std::isfinite(b.cy) || !std::isfinite(b.w) ||
        !std::isfinite(b.h) || !std::isfinite(b.angle)) {
        return BoxIssue::nonfinite;
    }
    return b.w > 0 && b.h > 0 ? BoxIssue::none : BoxIssue::invalid_extent;
}

void validate(std::span<const OBB> boxes, std::span<BoxIssue> output) {
    buf::check_batch(boxes, output);
    for (std::size_t i = 0; i < boxes.size(); ++i) {
        output[i] = validate(boxes[i]);
    }
}

OBB canonical(OBB b) {
    using std::numbers::pi;
    obb_detail::require_valid(b);

    // A square is unchanged by a quarter turn. Other rectangles repeat after a half turn.
    const double period = b.w == b.h ? pi / 2 : pi;
    b.angle = std::remainder(obb_detail::principal(b.angle), period);
    if (b.w < b.h) {
        std::swap(b.w, b.h);
        b.angle += b.angle < 0 ? pi / 2 : -pi / 2;
    }
    if (b.angle == period / 2) {
        b.angle = -period / 2;
    }
    if (b.angle == 0) {
        b.angle = 0; // Drop the negative zero from negative whole turns.
    }
    return b;
}

void canonical(std::span<const OBB> boxes, std::span<OBB> output) {
    buf::check_batch(boxes, output);
    for (std::size_t i = 0; i < boxes.size(); ++i) {
        output[i] = canonical(boxes[i]);
    }
}

} // namespace didpix::geo

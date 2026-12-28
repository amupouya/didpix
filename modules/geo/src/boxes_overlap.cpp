#include "boxes_ops.hpp"

namespace didpix::geo {

namespace {

double area(XYXY box) {
    const double w = box.x2 - box.x1, h = box.y2 - box.y1;
    // Opposite extremes can overflow one span even for a finite area.
    // Halve that axis before subtraction and compensate on the other axis.
    if (!std::isfinite(w)) {
        return box_detail::area(box.x2 / 2 - box.x1 / 2, 2 * h);
    }
    if (!std::isfinite(h)) {
        return box_detail::area(2 * w, box.y2 / 2 - box.y1 / 2);
    }
    return box_detail::area(w, h);
}

double checked_area(XYXY box) {
    box_detail::require_valid(box);
    return area(box);
}

BoxOverlap score(XYXY a, XYXY b, double area_a, double area_b) {
    const auto c = box_detail::common_bounds(a, b);
    const double shared = box_detail::has_area(c) ? area(c) : 0;
    // Subtract the shared part before adding to avoid intermediate overflow.
    const double total = std::max(area_a, area_b) + (std::min(area_a, area_b) - shared);
    if (!std::isfinite(total)) {
        throw std::range_error("Union area is not representable");
    }
    const double iou = shared / total;
    if (shared > 0 && iou == 0) {
        throw std::range_error("Positive IoU is not representable");
    }
    return {shared, total, iou};
}

} // namespace

BoxOverlap overlap(XYXY a, XYXY b) {
    return score(a, b, checked_area(a), checked_area(b));
}

void overlap(std::span<const XYXY> a, std::span<const XYXY> b, std::span<BoxOverlap> output) {
    box_detail::check_batch(a, output);
    box_detail::check_batch(b, output);
    for (std::size_t i = 0; i < a.size(); ++i) {
        output[i] = overlap(a[i], b[i]);
    }
}

void overlap(XYXY reference, std::span<const XYXY> boxes, std::span<BoxOverlap> output) {
    box_detail::check_batch(boxes, output);
    const double ref_area = checked_area(reference);
    for (std::size_t i = 0; i < boxes.size(); ++i) {
        output[i] = score(reference, boxes[i], ref_area, checked_area(boxes[i]));
    }
}

} // namespace didpix::geo

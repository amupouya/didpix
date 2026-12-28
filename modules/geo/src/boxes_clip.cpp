#include "boxes_ops.hpp"

namespace didpix::geo {

namespace {

// Ratios of lengths avoid forming two potentially overflowing areas.
double fraction(double lo, double hi, double start, double end) {
    const double extent = hi - lo;
    if (std::isfinite(extent)) {
        return (end - start) / extent;
    }
    // Halve endpoints before subtracting when the full span exceeds double.
    return (end / 2 - start / 2) / (hi / 2 - lo / 2);
}

} // namespace

void clip(std::span<const XYXY> input, XYXY window, std::span<ClippedBox> output) {
    box_detail::require_valid(window);
    box_detail::check_batch(input, output);
    for (std::size_t i = 0; i < input.size(); ++i) {
        const auto b = input[i];
        box_detail::require_valid(b);
        const auto c = box_detail::common_bounds(b, window);
        if (!box_detail::has_area(c)) {
            output[i] = {std::nullopt, 0};
            continue;
        }
        const double visible = fraction(b.x1, b.x2, c.x1, c.x2) * fraction(b.y1, b.y2, c.y1, c.y2);
        if (visible == 0) {
            throw std::range_error("Positive visibility is not representable");
        }
        output[i] = {c, visible};
    }
}

} // namespace didpix::geo

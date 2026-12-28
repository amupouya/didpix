#include "boxes_ops.hpp"

namespace didpix::geo {

namespace {

template <class Box> void measure_batch(std::span<const Box> input, std::span<BoxMetrics> output) {
    box_detail::check_batch(input, output);
    for (std::size_t i = 0; i < input.size(); ++i) {
        box_detail::require_valid(input[i]);
        // Center form retains explicit extents without reconstructing the edges.
        const auto [cx, cy, w, h] = box_detail::centered(input[i]);
        const double area = box_detail::area(w, h);
        const double ratio = w / h;
        if (!std::isfinite(cx) || !std::isfinite(cy) || !std::isfinite(ratio) || ratio == 0) {
            throw std::range_error("Box measurement is not representable");
        }
        output[i] = {w, h, cx, cy, area, ratio};
    }
}

} // namespace

void measure(std::span<const XYXY> input, std::span<BoxMetrics> output) {
    measure_batch(input, output);
}

void measure(std::span<const XYWH> input, std::span<BoxMetrics> output) {
    measure_batch(input, output);
}

void measure(std::span<const CXCYWH> input, std::span<BoxMetrics> output) {
    measure_batch(input, output);
}

} // namespace didpix::geo

#include "detail/ops.hpp"

namespace didpix::geo {
using box_detail::transform;

void convert(std::span<const XYXY> input, std::span<XYWH> output) {
    transform(input, output, [](XYXY b) { return XYWH{b.x1, b.y1, b.x2 - b.x1, b.y2 - b.y1}; });
}

void convert(std::span<const XYXY> input, std::span<CXCYWH> output) {
    transform(input, output, [](XYXY b) { return box_detail::centered(b); });
}

void convert(std::span<const XYWH> input, std::span<XYXY> output) {
    transform(input, output, [](XYWH b) { return box_detail::edges(b); });
}

void convert(std::span<const XYWH> input, std::span<CXCYWH> output) {
    // Going through corners could lose a small width at a large origin.
    transform(input, output, [](XYWH b) { return box_detail::centered(b); });
}

void convert(std::span<const CXCYWH> input, std::span<XYXY> output) {
    transform(input, output, [](CXCYWH b) { return box_detail::edges(b); });
}

void convert(std::span<const CXCYWH> input, std::span<XYWH> output) {
    transform(input, output,
              [](CXCYWH b) { return XYWH{b.cx - b.w / 2, b.cy - b.h / 2, b.w, b.h}; });
}

} // namespace didpix::geo

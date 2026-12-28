#include "boxes_ops.hpp"

namespace didpix::geo {

namespace {

template <class Box, class Op>
void scale(std::span<const Box> input, Size2 size, std::span<Box> output, Op op) {
    if (!std::isfinite(size.width) || !std::isfinite(size.height) || size.width <= 0 ||
        size.height <= 0) {
        throw std::invalid_argument("Scale requires finite positive dimensions");
    }
    box_detail::transform(input, output, [=](Box box) {
        // All three layouts alternate horizontal and vertical quantities.
        const auto [x, y, a, b] = box;
        return Box{op(x, size.width), op(y, size.height), op(a, size.width), op(b, size.height)};
    });
}

} // namespace

void normalize(std::span<const XYXY> input, Size2 size, std::span<XYXY> output) {
    scale(input, size, output, std::divides<double>{});
}

void normalize(std::span<const XYWH> input, Size2 size, std::span<XYWH> output) {
    scale(input, size, output, std::divides<double>{});
}

void normalize(std::span<const CXCYWH> input, Size2 size, std::span<CXCYWH> output) {
    scale(input, size, output, std::divides<double>{});
}

void denormalize(std::span<const XYXY> input, Size2 size, std::span<XYXY> output) {
    scale(input, size, output, std::multiplies<double>{});
}

void denormalize(std::span<const XYWH> input, Size2 size, std::span<XYWH> output) {
    scale(input, size, output, std::multiplies<double>{});
}

void denormalize(std::span<const CXCYWH> input, Size2 size, std::span<CXCYWH> output) {
    scale(input, size, output, std::multiplies<double>{});
}

} // namespace didpix::geo

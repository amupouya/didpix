#include "detail.hpp"

#include "runs.hpp"

#include <algorithm>
#include <functional>

namespace didpix::geo {
namespace {
using namespace mask_detail;

// Select the operation once per mask, outside the pixel or run traversal.
template <class Apply> void dispatch(MaskView a, MaskView b, MaskOp op, Apply apply) {
    same_grid(a, b);
    require_valid(a);
    require_valid(b);
    switch (op) {
    case MaskOp::intersection:
        return apply(std::bit_and<>{});
    case MaskOp::unite:
        return apply(std::bit_or<>{});
    case MaskOp::difference:
        return apply([](bool x, bool y) { return x && !y; });
    case MaskOp::symmetric_difference:
        return apply(std::bit_xor<>{});
    }
    throw std::invalid_argument("Unknown mask set operation");
}
} // namespace

void combine(MaskView a, MaskView b, MaskOp op, std::span<std::uint8_t> output) {
    const auto n = pixels(size_of(a));
    check_output(a, output, n);
    check_output(b, output, n);
    dispatch(a, b, op, [&](auto binary) {
        const auto *left = std::get_if<Mask>(&a);
        const auto *right = std::get_if<Mask>(&b);
        if (left && right) {
            std::transform(left->pixels.begin(), left->pixels.end(), right->pixels.begin(),
                           output.begin(), binary);
            return;
        }
        auto *dst = output.data();
        merge(a, b, [&](bool x, bool y, std::uint64_t length) {
            dst = std::fill_n(dst, static_cast<std::size_t>(length), binary(x, y));
        });
    });
}

Counts combine_runs(MaskView a, MaskView b, MaskOp op, std::size_t max_counts) {
    Writer writer(max_counts);
    dispatch(a, b, op, [&](auto binary) {
        merge(a, b, [&](bool x, bool y, std::uint64_t n) { writer.append(binary(x, y), n); });
    });
    return writer.finish();
}

void complement(MaskView mask, std::span<std::uint8_t> output) {
    check_output(mask, output, pixels(size_of(mask)));
    require_valid(mask);
    if (const auto *dense = std::get_if<Mask>(&mask)) {
        std::transform(dense->pixels.begin(), dense->pixels.end(), output.begin(),
                       std::logical_not<>{});
        return;
    }
    scan(mask, [&](std::uint64_t start, std::uint64_t n, bool value) {
        std::fill_n(output.data() + start, static_cast<std::size_t>(n), !value);
    });
}

Counts complement_runs(MaskView mask, std::size_t max_counts) {
    require_valid(mask);
    Writer writer(max_counts);
    scan(mask, [&](std::uint64_t, std::uint64_t n, bool value) { writer.append(!value, n); });
    return writer.finish();
}
} // namespace didpix::geo

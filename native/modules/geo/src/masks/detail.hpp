#pragma once

#include <didpix/geo/masks.hpp>
#include "common/batch.hpp"

namespace didpix::geo::mask_detail {
// Widen before multiplication. Two uint32_t dimensions always fit in uint64_t.
inline std::uint64_t pixels(MaskSize size) { return std::uint64_t{size.width} * size.height; }
inline MaskSize size_of(MaskView view) {
    return std::visit([](auto mask) { return mask.size; }, view);
}

inline void require_valid(MaskView mask) {
    if (validate(mask) != MaskIssue::none)
        throw std::invalid_argument("Invalid binary mask or run counts");
}

template <class T> void check_storage(MaskView input, std::span<T> output) {
    if (const auto *dense = std::get_if<Mask>(&input))
        detail::disjoint(dense->pixels, output);
    else
        detail::disjoint(std::get<RLE>(input).counts, output);
}
template <class T> void check_output(MaskView input, std::span<T> output, std::uint64_t expected) {
    if (output.size() != expected)
        throw std::invalid_argument("Mask output has the wrong length");
    check_storage(input, output);
}
} // namespace didpix::geo::mask_detail

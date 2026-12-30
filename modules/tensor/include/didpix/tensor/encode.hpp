#pragma once

/// @file
/// @brief Affine encoding for producers that generate real values one at a time.

#include <didpix/tensor/quant.hpp>
#include <cmath>
#include <limits>
#include <stdexcept>

namespace didpix::tensor {
namespace detail {
template <class Q>
Q encode(double value, std::int64_t zero) {
    using Limits = std::numeric_limits<Q>;
    if (std::isnan(value)) {
        throw std::range_error("Cannot quantize NaN");
    }
    if (value <= Limits::lowest() - zero) {
        return Limits::lowest();
    }
    if (value >= Limits::max() - zero) {
        return Limits::max();
    }
    auto whole = static_cast<std::int64_t>(value);
    const auto fraction = std::abs(value - whole);
    if (fraction > .5 || (fraction == .5 && whole % 2 != 0)) {
        whole += value < 0 ? -1 : 1;
    }
    return static_cast<Q>(whole + zero);
}

} // namespace detail

/// Validate the destination and coefficient spans once per operation.
/// Keep both coefficient spans alive and immutable throughout the binding.
/// Pass a coordinate on the quantized axis, or zero for a shared scale.
template <class Q>
class Quantizer {
    static_assert(std::is_same_v<Q, std::uint8_t> || std::is_same_v<Q, std::int8_t> ||
                  std::is_same_v<Q, std::uint16_t> || std::is_same_v<Q, std::int16_t> ||
                  std::is_same_v<Q, std::uint32_t> || std::is_same_v<Q, std::int32_t>);

public:
    Quantizer(const Writable &dest, Quant params);

    [[nodiscard]] Q operator()(double value, std::size_t coordinate = 0) const {
        if (coordinate >= params_.scales.size()) {
            throw std::out_of_range("Unknown quantization coordinate");
        }
        const auto zero = params_.zeros.empty() ? 0 : params_.zeros[coordinate];
        return detail::encode<Q>(value / params_.scales[coordinate], zero);
    }

private:
    Quant params_;
};
} // namespace didpix::tensor

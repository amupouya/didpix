#pragma once

/// @file
/// @brief Affine quantization and reconstruction with shared or per-axis parameters.

#include <didpix/tensor/view.hpp>
#include <optional>

namespace didpix::tensor {

/// Borrow positive finite scales and representable integer zero points.
/// No axis means one pair per tensor. Otherwise use one pair per logical
/// coordinate of that axis. Empty zeros mean symmetric quantization.
struct Quant {
    std::span<const double> scales;
    std::span<const std::int64_t> zeros = {};
    std::optional<std::ptrdiff_t> axis = {};
};

/// Real types to signed or unsigned 8, 16 or 32 bit integers. Divide in
/// binary64 and round to nearest even before adding zero and saturating.
/// NaN is an error. Infinities saturate. Discard output after a data
/// error or cancellation. Parameters may not overlap the destination.
void quantize(const View &source, const Writable &dest, Quant params,
              const std::stop_token &stop = {});

/// Compute (code - zero) * scale in binary64, then convert to the real dtype.
void dequantize(const View &source, const Writable &dest, Quant params,
                const std::stop_token &stop = {});

} // namespace didpix::tensor

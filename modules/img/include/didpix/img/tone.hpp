#pragma once

/// @file
/// @brief Lookup curves for deterministic tone and saturation adjustments.

#include <didpix/img/view.hpp>
#include <array>

namespace didpix::img {

/// Map each possible input byte directly to an output sample.
using Curve = std::array<std::uint8_t, 256>;

/// Build a deterministic exposure/contrast curve. For x in [0,1] the
/// result is round(255 * clamp(gain*x+bias,0,1)^gamma).
[[nodiscard]] Curve curve(double gain = 1, double bias = 0, double gamma = 1);

/// Apply one shared or one per-color curve to u8 gray or RGB/BGR samples.
/// Alpha is always preserved. No random choices are made here.
void tone(View source, Writable dest, std::span<const Curve> curves);

/// Interpolate toward BT.601 luma (0 = gray, 1 = unchanged). RGB/BGR u8.
void saturation(View source, Writable dest, double factor);

} // namespace didpix::img

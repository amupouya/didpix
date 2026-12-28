#pragma once

/// @file
/// @brief Spatial smoothing, sharpening and custom correlation kernels.

#include <didpix/img/view.hpp>

namespace didpix::img {

/// Odd kernel sides in [1,255]. Box and Gaussian reflect without
/// duplicating edge samples. Gaussian sigma 0 derives it from size.
void box(View source, Writable dest, int size);

/// Use a positive odd kernel size up to 255. Zero sigma derives it from size.
void gaussian(View source, Writable dest, int size, double sigma = 0);

/// Replicated edges. u16/f32 support sizes up to 5.
void median(View source, Writable dest, int size);

/// Unsharp mask: source + amount * (source - gaussian(source)).
void sharpen(View source, Writable dest, int size, double amount = 1, double sigma = 0);

/// Centered correlation, with reflected edges. Finite, odd square kernel.
void filter(View source, Writable dest, int size, std::span<const float> weights, double bias = 0);

} // namespace didpix::img

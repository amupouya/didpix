#pragma once

/// @file
/// @brief Image derivatives and edge detection.

#include <didpix/img/view.hpp>

namespace didpix::img {

/// Choose the derivative kernel used to estimate local intensity change.
enum class Derivative : std::uint8_t { sobel_x, sobel_y, scharr_x, scharr_y, laplacian };

/// Signed response on a gray plane, f32 output in original sample units.
/// Sobel and Scharr use 3x3 kernels. Laplacian uses four neighbors.
void derivative(View source, Writable dest, Derivative op);

/// Gray u8 input and binary 0/255 output. Thresholds use gradient units.
void canny(View source, Writable dest, double low, double high, int aperture = 3, bool l2 = true);

} // namespace didpix::img

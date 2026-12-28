#pragma once

/// @file
/// @brief Exposure, sharpness and reconstruction quality measurements.

#include <didpix/img/view.hpp>

namespace didpix::img {

/// Mean and standard deviation in sample units, plus dark and bright pixel fractions.
struct Exposure {
    double mean, stddev;
    double dark, bright;
};

/// Gray u8 mean and population deviation in sample units. Fractions use
/// inclusive dark and bright cutoffs. The caller decides which flags to set.
[[nodiscard]] Exposure exposure(View gray, int dark = 5, int bright = 250);

/// Population variance of the four-neighbor Laplacian, gray u8. Uses
/// 512x256 tiles with one pixel of context and reflected image boundaries.
[[nodiscard]] double sharpness(View gray, const std::stop_token &stop = {});

/// Matching u8/u16 images. Includes every channel. Identical images
/// yield positive infinity. Peak is the integer type's maximum.
[[nodiscard]] double psnr(View a, View b);

} // namespace didpix::img

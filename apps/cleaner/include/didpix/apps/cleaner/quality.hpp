#pragma once

/// @file
/// @brief Review gray image quality against explicit thresholds.

#include <didpix/img/quality.hpp>

namespace didpix::apps::cleaner {

/// Cutoffs include the boundary pixel. Flag only strict violations of the limits.
struct Thresholds {
    int dark = 5, bright = 250;
    double max_dark = .5, max_bright = .5, min_sharpness = 10;
};

struct Quality {
    img::Exposure exposure;
    double sharpness;
    bool underexposed, overexposed, blurry;
};

/// Measure a gray u8 plane. Thresholds should be calibrated for the source domain.
[[nodiscard]] Quality quality(img::View gray, Thresholds thresholds = {},
                              std::stop_token stop = {});

} // namespace didpix::apps::cleaner

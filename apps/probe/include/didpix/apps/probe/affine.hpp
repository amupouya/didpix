#pragma once

/// @file
/// @brief Fit channel permutations and normalization from paired RGB samples.

#include <didpix/img/view.hpp>
#include <array>
#include <optional>

namespace didpix::apps::probe {

using Triple = std::array<double, 3>;

struct Region {
    size_t left, top, width, height;
};

struct Fit {
    /// Output channel i takes RGB index order[i], then applies scale and offset.
    std::array<int, 3> order;
    Triple scale, offset;
    std::optional<Triple> padding;
    /// Worst per-channel RMS error relative to signal standard deviation.
    double error;
};

/// Fit each permutation in one traversal. Padding is measured in output units.
/// A constant channel or nonfinite observation cannot identify the transform.
[[nodiscard]] std::vector<Fit> fit(img::View rgb, tensor::View hwc, Region content,
                                   std::stop_token stop = {});

} // namespace didpix::apps::probe

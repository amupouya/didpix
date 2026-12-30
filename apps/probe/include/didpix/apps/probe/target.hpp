#pragma once

/// @file
/// @brief Generate known RGB inputs for spatial, color and intensity experiments.

#include <didpix/img/prep.hpp>

namespace didpix::apps::probe {

enum class Pattern { mixed, color, intensity, geometry };

/// Return an HWC RGB8 target. Neutral intensity samples deliberately carry no channel evidence.
[[nodiscard]] tensor::Tensor target(Pattern pattern = Pattern::mixed, size_t width = 160,
                                    size_t height = 96, size_t max_bytes = 64u << 20,
                                    std::stop_token stop = {});

} // namespace didpix::apps::probe

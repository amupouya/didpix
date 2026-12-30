#pragma once

/// @file
/// @brief Compare a preview with a fresh original-source replay in output coordinates.

#include <didpix/apps/playground/preview.hpp>

namespace didpix::apps::playground {

struct Difference {
    pipe::Rect region;
    size_t changed = 0;
    double peak = 0, mean = 0;
    /// Row-major maximum absolute channel difference for each requested pixel.
    std::vector<double> pixels;
};

/// The tolerance affects the changed count only. Nonfinite values are errors.
/// Recompute the full sequence from the supplied original, never from a tile.
[[nodiscard]] Difference diff(const Preview &preview, Original original, double tolerance = 0,
                              size_t workspace = 1u << 30, data::Limits limits = {});

} // namespace didpix::apps::playground

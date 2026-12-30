#pragma once

/// @file
/// @brief Cover one frame with overlapping crops and suppress only supported duplicates.

#include <didpix/apps/inference/tune.hpp>

namespace didpix::apps::inference {

struct Grid {
    int width, height, overlap_x = 0, overlap_y = 0;
    size_t limit = 4096;
};

/// Anchor the last crop at the far edge. Every returned job borrows the same image.
[[nodiscard]] std::vector<Job> tiles(Key key, img::View image, Grid grid);

struct Mosaic {
    Key key;
    std::shared_ptr<const predict::Profile> profile;
    std::vector<predict::Window> windows;
    std::vector<Timing> batches;
    std::vector<predict::Region> regions;
    Decision decision;
};

/// Decode in bounded batches. Apply one global source-space NMS. Touching
/// edges alone do not justify joining two objects. Cancellation discards the mosaic.
[[nodiscard]] Mosaic tiled(const predict::Worker &worker, Key key, img::View image, Grid grid,
                           Policy policy = {}, predict::Budget budget = {},
                           std::stop_token stop = {});

} // namespace didpix::apps::inference

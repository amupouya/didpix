#pragma once

/// @file
/// @brief Select offline ordinals or irregular presentation times with explicit gaps.

#include <didpix/media/time.hpp>

namespace didpix::apps::inference {

struct Sampling {
    size_t first = 0, stride = 1;
    std::optional<std::pair<scene::Time, scene::Time>> window = {};
    uint64_t spacing_ns = 0;
};

struct Sampled {
    std::vector<size_t> order, untimed;
    size_t excluded = 0;
};

/// Apply stride in source order. A time filter uses [begin,end) and spacing
/// relative to the last selected frame. Untimed frames remain eligible by default.
[[nodiscard]] Sampled sample(const media::Timeline &timeline, Sampling policy = {},
                             size_t limit = 1u << 20, std::stop_token stop = {});

} // namespace didpix::apps::inference

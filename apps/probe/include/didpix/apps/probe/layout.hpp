#pragma once

/// @file
/// @brief Enumerate compatible image axes and borrow one logical HWC sample.

#include <didpix/apps/probe/capture.hpp>
#include <didpix/tensor/slice.hpp>

namespace didpix::apps::probe {

enum class Axes { hw, hwc, chw, nhwc, nchw };

struct Layout {
    Axes axes;
    size_t width, height, channels, batch;
    bool operator==(const Layout &) const = default;
};

/// Return all channel-first and channel-last interpretations with 1, 3 or 4 channels.
[[nodiscard]] std::vector<Layout> layouts(Capture input);
/// Select one item without copying or assuming contiguity.
[[nodiscard]] tensor::View image(Capture input, Axes axes, size_t item = 0);

} // namespace didpix::apps::probe

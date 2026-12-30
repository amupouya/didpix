#pragma once

/// @file
/// @brief Compare corresponding model inputs and test for an additional division by 255.

#include <didpix/apps/probe/layout.hpp>

namespace didpix::apps::probe {

struct Delta {
    bool shape, dtype;
    std::optional<tensor::Difference> values;
    /// Observed relationship only. This cannot identify the responsible stage.
    bool extra_divide_255 = false;
};

/// Compare logical values when shapes match. The scaling diagnostic requires
/// varying finite reference values and uses a separate relative bound.
[[nodiscard]] Delta diff(Capture actual, Capture reference, tensor::Tolerance tolerance = {},
                         std::stop_token stop = {});
/// Compare one pair of samples after explicit zero-copy layout alignment.
[[nodiscard]] Delta aligned(Capture actual, Axes actual_axes, size_t actual_item, Capture reference,
                            Axes reference_axes, size_t reference_item,
                            tensor::Tolerance tolerance = {}, std::stop_token stop = {});

} // namespace didpix::apps::probe

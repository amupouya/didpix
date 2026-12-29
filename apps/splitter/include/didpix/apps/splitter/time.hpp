#pragma once

/// @file
/// @brief Find indivisible chronological blocks across linked samples and sensor sweeps.

#include <didpix/apps/splitter/locks.hpp>

namespace didpix::apps::splitter {

/// One component's full time envelope, addressed by SplitReport::units index.
/// All entries sharing a block must have the same partition order.
struct Moment {
    size_t unit, block;
    data::Window span;
};

struct Timeline {
    std::vector<Moment> moments;
    std::optional<data::Ref> unknown;
};

/// Half-open intervals allow touching at gap zero. A missing interval or a
/// different clock returns the first unresolved member and no partial order.
[[nodiscard]] Timeline timeline(const Initial &initial, data::Id gap = 0, data::Limits limits = {});
} // namespace didpix::apps::splitter

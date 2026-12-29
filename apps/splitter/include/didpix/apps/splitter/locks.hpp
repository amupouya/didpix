#pragma once

/// @file
/// @brief Prepare stable incremental assignments and immutable holdout constraints.

#include <didpix/data/split.hpp>

namespace didpix::apps::splitter {

/// Rows are ordered by stable reference. The initial check describes the
/// previous split, including conflicts introduced by new links or samples.
struct Initial {
    std::vector<data::Assignment> rows;
    data::Split check;
};

/// Start from previous membership. The assigned column is output-only.
/// Preserve prior destinations by default. Explicit locks and closed partitions
/// remain in force when rebalancing. An exclusion requests removal.
[[nodiscard]] Initial locks(std::span<const data::Assignment> members,
                            std::span<const data::Membership> facts, const data::Lineage *lineage,
                            data::Rules rules, bool preserve = true, data::Limits limits = {});
} // namespace didpix::apps::splitter

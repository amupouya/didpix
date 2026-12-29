#pragma once

/// @file
/// @brief Select confirmed grouping evidence and inspect similarity candidates.

#include <didpix/data/group.hpp>

namespace didpix::apps::splitter {

/// Keep all facts for auditing. Below-threshold duplicate memberships become
/// advisory. An unscored confirmed link represents an exact duplicate.
struct Groups {
    std::vector<data::Membership> facts;
    std::vector<data::Relation> hard;
    size_t below = 0;
};

/// Supplying a similarity threshold also selects duplicate grouping. It never
/// promotes an unconfirmed match. Ancestry comes exclusively from data::Lineage.
[[nodiscard]] Groups groups(std::span<const data::Membership> facts,
                            std::span<const data::Relation> hard,
                            std::optional<double> similarity = {}, data::Limits limits = {});
} // namespace didpix::apps::splitter

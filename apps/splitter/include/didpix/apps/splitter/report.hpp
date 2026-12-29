#pragma once

/// @file
/// @brief Explain achieved sample shares, class balance, group overlaps and blocked units.

#include <didpix/apps/splitter/allocate.hpp>

namespace didpix::apps::splitter {

struct Share {
    Target target;
    size_t assigned;
    /// Fraction of eligible samples, including those still unassigned.
    double actual;
};

struct ClassShare {
    data::Id partition, label, count, total;
    /// Fraction of this label's assigned support in the partition.
    double actual;
};

/// One cross-partition witness per group. Candidate links require review.
/// A confirmed overlap violates the policy only for a selected hard relation.
struct Overlap {
    data::Group group;
    data::Ref first, second;
    data::Id first_partition, second_partition;
    data::Id first_evidence, second_evidence;
    bool confirmed, hard;
};

struct Report {
    Status status;
    /// Exclusions count only actual removals. A denied removal stays assigned.
    size_t eligible = 0, unassigned = 0, excluded = 0, changed = 0;
    size_t indivisible = 0, forced = 0, blocked = 0;
    size_t overlaps = 0, confirmed = 0, hard = 0;
    std::vector<Share> partitions;
    /// Sparse by (label,partition). Unlisted cells have zero assigned support.
    std::vector<ClassShare> classes;
    std::vector<Overlap> examples;
};

/// Preserve exact counts when overlap examples are capped. Inspect
/// allocation.check.report() for hard violations and components().path()
/// for the full chain of witnesses, including indirect ancestry.
[[nodiscard]] Report report(const Allocation &allocation, size_t examples = 32,
                            data::Limits limits = {});
} // namespace didpix::apps::splitter

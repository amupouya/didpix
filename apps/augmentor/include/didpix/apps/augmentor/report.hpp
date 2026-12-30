#pragma once

/// @file
/// @brief Count object survival by class, source size, location, operation and random seed.

#include <didpix/apps/augmentor/policy.hpp>
#include <map>

namespace didpix::apps::augmentor {

struct Counts {
    size_t entered = 0, dropped = 0;
    [[nodiscard]] std::optional<double> survival() const noexcept;
};

struct Loss {
    data::Ref source;
    Seed seed;
    Outcome cause;
};

struct Bins {
    double small = 32 * 32, large = 96 * 96;
    unsigned columns = 3, rows = 3;
};
enum class Scale { unknown, small, medium, large };

struct Report {
    Counts total;
    std::map<ann::ClassId, Counts> classes;
    std::map<Scale, Counts> scales;
    /// Row-major cell. An absent value denotes a missing or off-frame center.
    std::map<std::optional<size_t>, Counts> locations;
    std::map<data::Id, Counts> operations, seeds;
    std::map<std::pair<ann::ClassId, data::Id>, Counts> class_operations;
    std::vector<Loss> losses;
};

/// One object per class and variation. For multiple attachments the largest
/// original area defines the bin and the last surviving attachment defines loss.
/// Operations count only objects that reached them. Ignore and review are
/// nonterminal, so survival is distinct from approval for training.
[[nodiscard]] Report report(std::span<const Assessment> runs, Bins bins = {},
                            data::Limits limits = {});

} // namespace didpix::apps::augmentor

#pragma once

/// @file
/// @brief Preserve reviewed object versions when ranking duplicate samples.

#include <didpix/apps/cleaner/duplicates.hpp>

namespace didpix::apps::cleaner {

/// Supply every reviewed object, including objects without class assignments.
/// Document and object IDs must share one namespace within the cohort.
struct Copy {
    data::Ref ref;
    double sharpness;
    std::span<const data::Focus> reviewed;
    bool complete = false;
};

struct Transfer {
    data::Ref source;
    data::Focus object;
};

struct Choice {
    data::Ref sharpest;
    /// Set only for a complete group with exact pixel matches to a representative
    /// that already carries every reviewed object.
    std::optional<data::Ref> representative;
    /// Objects the sharpest image lacks. Transfers need independent review.
    std::vector<Transfer> missing;
};

/// Rank a connected inspection group. Near matches never authorize removal.
[[nodiscard]] Choice keep(std::span<const Copy> copies, std::span<const Comparison> evidence,
                          data::Limits limits = {});

} // namespace didpix::apps::cleaner

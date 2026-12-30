#pragma once

/// @file
/// @brief Suggest reviewable class changes from independent human corrections.

#include <didpix/apps/review/audit.hpp>

namespace didpix::apps::review {

/// One example per independent group. Resolve entries against the original audit.
/// Eligible counts primary-class samples potentially worth inspecting, including
/// the examples. It is not a forecast of the number of incorrect labels.
struct Rule {
    ann::ClassId from, to;
    std::size_t corrections, eligible;
    std::vector<Entry> examples;
};

/// Return competing suggestions separately. Exclude the random audit and its
/// correlated groups from discovery and impact. Activation belongs to the host.
[[nodiscard]] std::vector<Rule> suggest(const Scope &scope, const Audit &report,
                                        std::size_t minimum_groups = 2, data::Limits limits = {});

} // namespace didpix::apps::review

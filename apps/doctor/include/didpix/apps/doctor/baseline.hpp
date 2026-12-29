#pragma once

/// @file
/// @brief Compare reports from the same dataset, cohort, checks and policy.

#include <didpix/apps/doctor/report.hpp>

namespace didpix::apps::doctor {

enum class Change { known, added, resolved, unknown };

/// Indices identify the original findings, including their full revision evidence.
struct Delta {
    Change state;
    std::optional<std::size_t> before, after;
};

struct Comparison {
    std::vector<Delta> rows;
    std::size_t regressions = 0;
    bool complete = false;

    [[nodiscard]] bool passed() const noexcept { return complete && regressions == 0; }
};

/// Match repeated findings one-to-one by stable location. Ignore revision counters
/// for identity. Never report a resolution solely because evidence was truncated.
[[nodiscard]] Comparison compare(const Report &before, const Report &after,
                                 data::Limits limits = {});

} // namespace didpix::apps::doctor

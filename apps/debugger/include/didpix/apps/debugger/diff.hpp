#pragma once

/// @file
/// @brief Compare numeric checkpoints, shape semantics, placement and exact annotation evidence.

#include <didpix/apps/debugger/timeline.hpp>
#include <didpix/tensor/compare.hpp>

namespace didpix::apps::debugger {

enum class Match { equal, different, unknown };

struct Difference {
    Match result = Match::unknown;
    bool layout = false, coordinates = false, decisions = false, labels = false, counts = false;
    std::optional<tensor::Difference> values = {};
    bool incomplete = false;
};

/// Compare actual against reference in logical order. Tolerances apply only
/// to tensor values. Snapshot comparisons preserve attachment and vertex order.
/// Absent pixels are not equal pixels, even if stage summaries match.
[[nodiscard]] Difference diff(const Timeline &actual, Port a, const Timeline &reference, Port b,
                              tensor::Tolerance tolerance = {}, std::stop_token stop = {});

} // namespace didpix::apps::debugger

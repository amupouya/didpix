#pragma once

/// @file
/// @brief Identify independent first differences and preserve uncertainty across branch merges.

#include <didpix/apps/debugger/diff.hpp>

namespace didpix::apps::debugger {

struct Pair {
    Port actual, reference;
};

struct Divergence {
    Pair ports;
    Difference difference;
    bool operation = false, wiring = false;
    bool uncertain = false;
};

struct Comparison {
    std::vector<Divergence> first;
    std::vector<Pair> gaps;
    bool truncated = false;
    bool pins_changed = false;

    [[nodiscard]] bool incomplete() const noexcept { return truncated || !gaps.empty(); }
};

/// Match equal port IDs unless an explicit one-to-one pairing overrides them.
/// Missing predecessors propagate uncertainty only to their descendants.
/// Comparing two subgraphs of one run uses the same API with paired roots.
[[nodiscard]] Comparison compare(const Timeline &actual, const Timeline &reference,
                                 std::span<const Pair> aliases = {},
                                 tensor::Tolerance tolerance = {}, data::Limits limits = {},
                                 std::optional<Pair> roots = {});

} // namespace didpix::apps::debugger

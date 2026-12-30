#pragma once

/// @file
/// @brief Extract the minimal upstream subgraph and original choices for a failing output port.

#include <didpix/apps/debugger/replay.hpp>

namespace didpix::apps::debugger {

struct Case {
    pipe::Plan plan;
    Record record;
    /// Positions in the original run's feed list, in reduced source order.
    std::vector<size_t> inputs;
};

/// Retain complete nodes and all required source data, without executing
/// unrelated branches. Reduced output 0 is the requested intermediate port.
/// Host adapters must use the recorded operation and settings revisions.
[[nodiscard]] Case isolate(const pipe::Plan &plan, const Record &record, Port target,
                           pipe::PlanLimits limits = {}, std::stop_token stop = {});

} // namespace didpix::apps::debugger

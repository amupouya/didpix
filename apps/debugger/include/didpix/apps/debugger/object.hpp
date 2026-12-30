#pragma once

/// @file
/// @brief Find the first recorded object change on every relevant dependency branch.

#include <didpix/apps/debugger/timeline.hpp>

namespace didpix::apps::debugger {

struct Observation {
    Port port;
    pipe::ChangeRecord record;
    /// A preceding gap makes this a first observation, not a proven first cause.
    bool first;
    bool uncertain;
};

struct History {
    data::Ref source;
    pipe::Element object;
    std::vector<Observation> observations;
    bool incomplete = false;
};

/// Restrict the search to one output when supplied. A requested change kind
/// finds the first matching event even after earlier moves or clipping.
[[nodiscard]] History history(const Timeline &timeline, pipe::Element object,
                              std::optional<Port> output = {},
                              std::optional<pipe::Change> kind = {}, data::Limits limits = {});

} // namespace didpix::apps::debugger

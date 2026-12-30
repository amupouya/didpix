#pragma once

/// @file
/// @brief Follow a selected coordinate route and separate point lookup from reversible
/// transformation.

#include <didpix/apps/debugger/timeline.hpp>

namespace didpix::apps::debugger {

/// A port without a placement requires an explicit declaration that it
/// preserves coordinates. A missing stage never implies identity.
struct Hop {
    Port output;
    bool preserves = false;
};

/// Follow one explicit path from a bound external input through recorded
/// stages. Unknown links or gaps return no path. Reject disconnected wires.
[[nodiscard]] std::optional<pipe::Path> coordinates(const Timeline &timeline, Id input,
                                                    geo::Extent2 frame, std::span<const Hop> path,
                                                    std::stop_token stop = {});
/// Invert a lossless coordinate map. A crop can still be queried with
/// Path::backward for surviving pixels but discarded coverage is irrecoverable.
[[nodiscard]] geo::Map2 inverse(const pipe::Path &path);

} // namespace didpix::apps::debugger

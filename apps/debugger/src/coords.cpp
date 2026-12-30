#include <didpix/apps/debugger/coords.hpp>

#include <algorithm>

namespace didpix::apps::debugger {

std::optional<pipe::Path> coordinates(const Timeline &t, Id input, geo::Extent2 frame,
                                      std::span<const Hop> path, std::stop_token stop) {
    auto ref = t.session().input(input).source;
    pipe::Wire previous{{}, input};
    std::vector<pipe::MapStep> steps;
    steps.reserve(path.size());
    for (auto hop : path) {
        if (stop.stop_requested()) {
            throw data::Cancelled();
        }
        auto index = t.find(hop.output);
        if (!index) {
            return {};
        }
        auto &event = t.entry(*index).event;
        if (event.gap) {
            return {};
        }
        if (std::ranges::find(event.inputs, previous) == event.inputs.end()) {
            throw std::invalid_argument("Disconnected coordinate path");
        }
        if (event.placement) {
            if (hop.preserves) {
                throw std::invalid_argument("Placement conflicts with identity declaration");
            }
            steps.push_back({event.stage, *event.placement});
        } else if (!hop.preserves) {
            return {};
        }
        previous = {event.stage, event.port};
    }
    return pipe::Path({ref.key.id, ref.revision}, frame, std::move(steps), stop);
}

geo::Map2 inverse(const pipe::Path &path) {
    if (!path.lossless()) {
        throw std::invalid_argument("Cannot invert discarded coverage or sampling loss");
    }
    return geo::inverse(path.combined());
}

} // namespace didpix::apps::debugger

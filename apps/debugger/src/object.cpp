#include <didpix/apps/debugger/object.hpp>

#include <algorithm>
#include <numeric>

namespace didpix::apps::debugger {

namespace {
struct State {
    bool relevant = false, unknown = false, changed = false;
};
} // namespace

History history(const Timeline &t, pipe::Element object, std::optional<Port> output,
                std::optional<pipe::Change> kind, data::Limits limits) {
    if (kind && (*kind <= pipe::Change::unchanged || *kind >= pipe::Change::unknown)) {
        throw std::invalid_argument("Expected a concrete change");
    }
    limits.check(t.size());
    History result{t.session().source(object.origin), object, {}};
    Route route;
    if (output) {
        route = t.route(*output, limits.stop);
    } else {
        route.rows.resize(t.size());
        std::iota(route.rows.begin(), route.rows.end(), 0);
        route.incomplete = t.truncated();
    }
    result.incomplete = route.incomplete;
    std::vector<State> states(t.size());
    size_t bytes = 0;
    for (auto i : route.rows) {
        limits.check();
        auto &e = t.entry(i).event;
        auto &state = states[i];
        state.unknown = e.gap || (e.inputs.empty() && e.sources.empty());
        state.relevant = std::ranges::find(e.sources, object.origin) != e.sources.end();
        for (auto wire : e.inputs) {
            if (!wire.node) {
                state.relevant |= t.session().input(wire.port).source == result.source;
                continue;
            }
            auto parent = t.find({*wire.node, wire.port});
            if (!parent || *parent >= i) {
                continue;
            }
            auto prior = states[*parent];
            if (prior.relevant) {
                state.relevant = true;
                state.changed |= prior.changed;
                state.unknown |= prior.unknown;
            }
        }
        bool observed = false;
        for (auto &r : e.changes) {
            if (r.object != object) {
                continue;
            }
            // A globally valid source can still belong to an unrelated input branch.
            state.unknown |= !state.relevant || r.change == pipe::Change::unknown;
            observed = state.relevant = true;
            bool matches =
                kind ? r.change == *kind
                     : r.change != pipe::Change::unknown && r.change != pipe::Change::unchanged;
            limits.emit(result.observations.size() + 1);
            limits.charge(bytes, 1, sizeof(Observation));
            limits.charge(bytes, r.reason.size(), 1);
            result.observations.push_back(
                {{e.stage, e.port}, r, matches && !state.changed, state.unknown});
            state.changed |= matches;
        }
        // No record for a relevant object is not proof that the object survived.
        if (state.relevant && !observed) {
            state.unknown = true;
        }
        result.incomplete |= state.relevant && state.unknown;
    }
    result.incomplete |= result.observations.empty();
    return result;
}

} // namespace didpix::apps::debugger

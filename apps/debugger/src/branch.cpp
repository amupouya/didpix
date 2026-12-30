#include <didpix/apps/debugger/branch.hpp>
#include "rows.hpp"

#include <set>

namespace didpix::apps::debugger {

namespace {
struct State {
    bool changed = false, unknown = false;
};

Port mapped(Port port, const std::map<Port, Port> &aliases) {
    auto it = aliases.find(port);
    return it == aliases.end() ? port : it->second;
}
} // namespace

Comparison compare(const Timeline &a, const Timeline &b, std::span<const Pair> aliases,
                   tensor::Tolerance tolerance, data::Limits limits, std::optional<Pair> roots) {
    if (!a.session().same_inputs(b.session())) {
        throw std::invalid_argument("Branch inputs differ");
    }
    limits.check(a.size());
    limits.check(b.size());
    limits.check(aliases.size());
    Comparison out;
    out.pins_changed = a.session().pins() != b.session().pins();
    out.truncated = a.truncated() || b.truncated();
    std::map<Port, Port> names;
    std::set<Port> targets;
    for (auto pair : aliases) {
        if (!names.emplace(pair.actual, pair.reference).second ||
            !targets.insert(pair.reference).second || !a.find(pair.actual) ||
            !b.find(pair.reference)) {
            throw std::invalid_argument("Unknown or ambiguous port alias");
        }
    }
    std::vector<bool> left, right;
    if (roots) {
        auto x = a.route(roots->actual, limits.stop);
        auto y = b.route(roots->reference, limits.stop);
        if (x.rows.empty() || y.rows.empty()) {
            limits.emit(1);
            out.gaps.push_back(*roots);
            return out;
        }
        // Unrelated branches can have holes or be truncated after both roots.
        out.truncated = false;
        left.resize(a.size());
        right.resize(b.size());
        for (auto i : x.rows) {
            left[i] = true;
        }
        for (auto i : y.rows) {
            right[i] = true;
        }
        auto [it, inserted] = names.emplace(roots->actual, roots->reference);
        if (!inserted && it->second != roots->reference) {
            throw std::invalid_argument("Conflicting root alias");
        }
    }
    std::vector<State> states(a.size());
    std::vector<bool> used(b.size());
    size_t bytes = 0;
    auto gap = [&](Pair ports) {
        limits.emit(out.gaps.size() + out.first.size() + 1);
        limits.charge(bytes, 1, sizeof(Pair));
        out.gaps.push_back(ports);
    };
    for (size_t i = 0; i < a.size(); ++i) {
        limits.check();
        if (roots && !left[i]) {
            continue;
        }
        auto &x = a.entry(i).event;
        Port p{x.stage, x.port};
        Port q = mapped(p, names);
        auto &state = states[i];
        auto j = b.find(q);
        if (!j || (roots && !right[*j])) {
            gap({p, q});
            state.unknown = true;
            continue;
        }
        if (used[*j]) {
            throw std::invalid_argument("Two actual ports map to one reference");
        }
        used[*j] = true;
        auto &y = b.entry(*j).event;
        bool wiring = x.inputs.size() != y.inputs.size() || x.sources != y.sources;
        for (size_t k = 0; k < x.inputs.size(); ++k) {
            auto wire = x.inputs[k];
            if (wire.node) {
                Port parent{*wire.node, wire.port};
                auto index = a.find(parent);
                if (!index || *index >= i) {
                    state.unknown = true;
                } else {
                    state.changed |= states[*index].changed;
                    state.unknown |= states[*index].unknown;
                }
                auto other = mapped(parent, names);
                wire = {other.stage, other.port};
            }
            if (k >= y.inputs.size() || wire != y.inputs[k]) {
                wiring = true;
            }
        }
        auto delta = diff_rows(a, i, b, *j, tolerance, limits.stop);
        bool operation = x.operation != y.operation;
        if (delta.incomplete) {
            gap({p, q});
            state.unknown = true;
        }
        if (!state.changed && (operation || wiring || delta.result == Match::different)) {
            limits.emit(out.gaps.size() + out.first.size() + 1);
            limits.charge(bytes, 1, sizeof(Divergence));
            out.first.push_back({{p, q}, delta, operation, wiring, state.unknown});
            state.changed = true;
        }
    }
    for (size_t j = 0; j < b.size(); ++j) {
        limits.check();
        if ((roots && !right[j]) || used[j]) {
            continue;
        }
        auto &event = b.entry(j).event;
        Port port{event.stage, event.port};
        gap({port, port});
    }
    return out;
}

} // namespace didpix::apps::debugger

#include <didpix/apps/debugger/case.hpp>

#include <algorithm>

namespace didpix::apps::debugger {

namespace {
pipe::Wire wire(const pipe::Recipe &recipe, pipe::Slot slot) {
    if (!slot.node) {
        return {{}, recipe.sources.at(slot.port).id};
    }
    auto &parent = recipe.nodes.at(*slot.node);
    return {parent.id, parent.outputs.at(slot.port).id};
}
} // namespace

Case isolate(const pipe::Plan &plan, const Record &record, Port target, pipe::PlanLimits limits,
             std::stop_token stop) {
    auto &graph = plan.graph();
    auto &recipe = graph.recipe();
    auto &selected = plan.selection();
    auto &saved = record.choices().key();
    pipe::validate(graph, selected, saved);
    auto steps = plan.steps();
    auto target_step =
        std::ranges::find(steps, target.stage, [](auto &s) { return s.descriptor.node; });
    if (target_step == steps.end() ||
        std::ranges::find(recipe.nodes[target_step->node].outputs, target.port, &pipe::Port::id) ==
            recipe.nodes[target_step->node].outputs.end()) {
        throw std::invalid_argument("Output was not part of this run");
    }
    std::vector<bool> nodes(recipe.nodes.size()), sources(recipe.sources.size());
    nodes[target_step->node] = true;
    // The original plan is topological and its links already resolve bypasses.
    for (size_t i = steps.size(); i-- > 0;) {
        if (stop.stop_requested()) {
            throw data::Cancelled();
        }
        if (!nodes[steps[i].node]) {
            continue;
        }
        for (auto link : graph.inputs(steps[i].node)) {
            if (link.from.node) {
                nodes[*link.from.node] = true;
            } else {
                sources[link.from.port] = true;
            }
        }
    }
    pipe::Recipe reduced{
        recipe.revision, {}, {}, {}, {{0, "failure", {target.stage, target.port}}}};
    pipe::RunKey key{saved.recipe, saved.seed,   saved.subject, saved.variation,
                     saved.group,  saved.policy, saved.backend, saved.tolerance,
                     {},           {},           saved.sampler};
    std::vector<Binding> bindings;
    std::vector<pipe::Layout> layouts;
    std::vector<size_t> indices;
    for (size_t i = 0; i < selected.sources.size(); ++i) {
        auto index = selected.sources[i];
        if (!sources[index]) {
            continue;
        }
        indices.push_back(i);
        auto &source = recipe.sources[index];
        bindings.push_back(record.session().input(source.id));
        layouts.push_back(plan.sources()[index]);
        reduced.sources.push_back(source);
        key.inputs.push_back(saved.inputs[i]);
    }
    std::vector<pipe::Descriptor> descriptors;
    std::map<Id, size_t> original;
    for (size_t i = 0; i < steps.size(); ++i) {
        if (stop.stop_requested()) {
            throw data::Cancelled();
        }
        auto index = steps[i].node;
        if (!nodes[index]) {
            continue;
        }
        auto &node = recipe.nodes[index];
        original.emplace(node.id, i);
        reduced.nodes.push_back(node);
        descriptors.push_back(steps[i].descriptor);
        for (auto link : graph.inputs(index)) {
            reduced.edges.push_back({wire(recipe, link.from), node.id, node.inputs[link.input].id});
        }
    }
    pipe::Plan small(pipe::Graph(std::move(reduced), {}, stop), std::move(layouts),
                     std::move(descriptors), std::array<Id, 1>{0}, limits, stop);
    // A reduced graph may choose a new valid order for independent ancestors.
    std::vector<pipe::Resolved> choices;
    for (auto &step : small.steps()) {
        auto i = original.at(step.descriptor.node);
        key.stages.push_back(saved.stages[i]);
        choices.push_back(record.choices().choices()[i]);
    }
    Session session(record.session().pins(), std::move(bindings));
    Record subset(std::move(session),
                  pipe::Recording(std::move(key), std::move(choices), {.stop = stop}));
    return {std::move(small), std::move(subset), std::move(indices)};
}

} // namespace didpix::apps::debugger

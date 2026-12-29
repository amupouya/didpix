#include <didpix/pipe/graph.hpp>
#include <algorithm>
#include <ranges>
#include <system_error>
#include <unordered_map>
#include <unordered_set>

namespace didpix::pipe {

GraphError::GraphError(GraphFault problem, const char *reason, std::optional<Id> owner,
                       std::optional<Id> field, std::optional<size_t> position)
    : std::invalid_argument(reason), fault(problem), node(owner), port(field), edge(position) {}

namespace {

using Index = std::unordered_map<Id, size_t>;
using Links = std::vector<std::vector<Link>>;

void poll(std::stop_token stop) {
    if (stop.stop_requested()) {
        throw std::system_error(std::make_error_code(std::errc::operation_canceled));
    }
}

void charge(size_t &remaining, size_t count) {
    if (count > remaining) {
        throw std::length_error("Pipeline graph budget exceeded");
    }
    remaining -= count;
}

void measure(const Type &type, size_t &bytes) {
    charge(bytes, type.axes.size());
    charge(bytes, type.scalar.size());
    charge(bytes, type.unit.size());
}

// Check all aggregate counts before constructing any lookup or adjacency tables.
void preflight(const Recipe &recipe, GraphLimits budget, std::stop_token stop) {
    poll(stop);
    charge(budget.nodes, recipe.nodes.size());
    charge(budget.edges, recipe.edges.size());
    charge(budget.bindings, recipe.sources.size());
    charge(budget.bindings, recipe.outputs.size());
    if (recipe.outputs.empty()) {
        throw GraphError(GraphFault::missing, "No pipeline outputs");
    }
    for (const auto &source : recipe.sources) {
        poll(stop);
        charge(budget.text_bytes, source.name.size());
        measure(source.type, budget.text_bytes);
    }
    for (const auto &output : recipe.outputs) {
        poll(stop);
        charge(budget.text_bytes, output.name.size());
    }
    for (const auto &node : recipe.nodes) {
        poll(stop);
        charge(budget.ports, node.inputs.size());
        charge(budget.ports, node.outputs.size());
        if (node.outputs.empty() || node.bypass.size() > node.outputs.size()) {
            throw GraphError(GraphFault::invalid, "Invalid output count", node.id);
        }
        for (const auto *ports : {&node.inputs, &node.outputs}) {
            for (const auto &port : *ports) {
                poll(stop);
                measure(port.type, budget.text_bytes);
            }
        }
    }
}

bool compatible(const Type &given, const Type &wanted) {
    return given.kind == wanted.kind && (wanted.axes.empty() || given.axes == wanted.axes) &&
           (wanted.scalar.empty() || given.scalar == wanted.scalar) &&
           (wanted.unit.empty() || given.unit == wanted.unit) &&
           (!wanted.frame || given.frame == wanted.frame);
}

Index bindings(const auto &items, std::stop_token stop) {
    Index ids;
    std::unordered_set<std::string_view> names;
    for (size_t i = 0; i < items.size(); ++i) {
        poll(stop);
        const auto &item = items[i];
        if (item.name.empty()) {
            throw GraphError(GraphFault::invalid, "Empty binding name", {}, item.id);
        }
        if (!ids.emplace(item.id, i).second || !names.insert(item.name).second) {
            throw GraphError(GraphFault::duplicate, "Duplicate binding", {}, item.id);
        }
    }
    return ids;
}

Index ports(const Node &node, bool output, std::stop_token stop) {
    const auto &list = output ? node.outputs : node.inputs;
    Index index;
    for (size_t i = 0; i < list.size(); ++i) {
        poll(stop);
        const auto &port = list[i];
        if (port.type.kind > Kind::scalar || (output && (port.many || !port.required))) {
            throw GraphError(GraphFault::invalid, "Invalid port declaration", node.id, port.id);
        }
        if (!index.emplace(port.id, i).second) {
            throw GraphError(GraphFault::duplicate, "Duplicate port", node.id, port.id);
        }
    }
    return index;
}

struct Ports {
    Index inputs, outputs;
    std::vector<std::optional<size_t>> first;
    std::vector<std::optional<size_t>> bypass;
};

struct Wiring {
    const Recipe &recipe;
    Index sources, nodes;
    std::vector<Ports> tables;
    std::stop_token stop;

    Wiring(const Recipe &recipe, std::stop_token stop)
        : recipe(recipe), sources(bindings(recipe.sources, stop)), stop(stop) {
        for (const auto &source : recipe.sources) {
            if (source.type.kind > Kind::scalar) {
                throw GraphError(GraphFault::invalid, "Invalid source type", {}, source.id);
            }
        }
        tables.reserve(recipe.nodes.size());
        for (const auto &node : recipe.nodes) {
            poll(stop);
            if (!nodes.emplace(node.id, tables.size()).second) {
                throw GraphError(GraphFault::duplicate, "Duplicate node", node.id);
            }
            auto &table = tables.emplace_back();
            table.inputs = ports(node, false, stop);
            table.outputs = ports(node, true, stop);
            table.first.resize(node.inputs.size());
            table.bypass.resize(node.outputs.size());
        }
    }

    Slot producer(Wire wire, std::optional<size_t> edge = {}) const {
        if (!wire.node) {
            if (auto source = sources.find(wire.port); source != sources.end()) {
                return {{}, source->second};
            }
        } else if (auto node = nodes.find(*wire.node); node != nodes.end()) {
            const auto &outputs = tables[node->second].outputs;
            if (auto port = outputs.find(wire.port); port != outputs.end()) {
                return {node->second, port->second};
            }
        }
        throw GraphError(GraphFault::missing, "Unknown producer", wire.node, wire.port, edge);
    }

    const Type &type(Slot slot) const {
        return slot.node ? recipe.nodes[*slot.node].outputs[slot.port].type
                         : recipe.sources[slot.port].type;
    }

    void connect(Links &links, size_t index) {
        const auto &edge = recipe.edges[index];
        auto node = nodes.find(edge.node);
        if (node == nodes.end() || !tables[node->second].inputs.contains(edge.input)) {
            throw GraphError(GraphFault::missing, "Unknown consumer", edge.node, edge.input, index);
        }
        const auto target = node->second;
        auto &table = tables[target];
        const auto input = table.inputs.at(edge.input);
        const auto &port = recipe.nodes[target].inputs[input];
        if (table.first[input] && !port.many) {
            throw GraphError(GraphFault::duplicate, "Multiple producers", edge.node, edge.input,
                             index);
        }
        const auto source = producer(edge.from, index);
        if (!compatible(type(source), port.type)) {
            throw GraphError(GraphFault::incompatible, "Port mismatch", edge.node, edge.input,
                             index);
        }
        if (!table.first[input]) {
            table.first[input] = links[target].size();
        }
        links[target].push_back({source, input});
    }

    void check_inputs(size_t index) {
        const auto &node = recipe.nodes[index];
        auto &table = tables[index];
        for (size_t i = 0; i < node.inputs.size(); ++i) {
            poll(stop);
            if (node.inputs[i].required && !table.first[i]) {
                throw GraphError(GraphFault::missing, "Unbound input", node.id, node.inputs[i].id);
            }
        }
        for (auto route : node.bypass) {
            poll(stop);
            const auto input = table.inputs.find(route.input);
            const auto output = table.outputs.find(route.output);
            if (input == table.inputs.end() || output == table.outputs.end() ||
                table.bypass[output->second] || !table.first[input->second] ||
                node.inputs[input->second].many ||
                !compatible(node.inputs[input->second].type, node.outputs[output->second].type)) {
                throw GraphError(GraphFault::bypass, "Invalid bypass", node.id, route.output);
            }
            table.bypass[output->second] = table.first[input->second];
        }
    }

    // Once predecessors have been processed, their inbound links are already
    // resolved. Even a long chain of disabled stages takes one lookup per edge.
    Slot resolve(Slot slot, const Links &links) const {
        if (!slot.node || recipe.nodes[*slot.node].enabled) {
            return slot;
        }
        const auto node = *slot.node;
        const auto route = tables[node].bypass[slot.port];
        if (!route) {
            const auto &stage = recipe.nodes[node];
            throw GraphError(GraphFault::bypass, "Missing bypass", stage.id,
                             stage.outputs[slot.port].id);
        }
        return links[node][*route].from;
    }
};

// Every residual node has a residual predecessor. Walking back to the first
// repeated node discards any tail blocked by the cycle.
[[noreturn]] void cycle(const Recipe &recipe, const Links &links,
                        const std::vector<size_t> &pending, std::stop_token stop) {
    std::vector<size_t> seen(pending.size(), pending.size());
    std::vector<Id> path;
    size_t node = std::ranges::find_if(pending, [](size_t n) { return n != 0; }) - pending.begin();
    while (seen[node] == pending.size()) {
        poll(stop);
        seen[node] = path.size();
        path.push_back(recipe.nodes[node].id);
        for (const auto &link : links[node]) {
            if (link.from.node && pending[*link.from.node]) {
                node = *link.from.node;
                break;
            }
        }
    }
    GraphError error(GraphFault::cycle, "Pipeline cycle", recipe.nodes[node].id);
    error.cycle.assign(path.begin() + seen[node], path.end());
    error.cycle.push_back(recipe.nodes[node].id);
    std::ranges::reverse(error.cycle);
    throw error;
}

std::vector<size_t> order(const Wiring &wiring, const Links &links) {
    const auto &recipe = wiring.recipe;
    std::vector<size_t> pending(links.size()), ready;
    std::vector<std::vector<size_t>> consumers(links.size());
    for (const auto &edge : recipe.edges) {
        poll(wiring.stop);
        if (edge.from.node) {
            const auto target = wiring.nodes.at(edge.node);
            consumers[wiring.nodes.at(*edge.from.node)].push_back(target);
            ++pending[target];
        }
    }
    // A FIFO preserves declaration order for roots and edge order for ties.
    ready.reserve(links.size());
    for (size_t i = 0; i < pending.size(); ++i) {
        if (!pending[i]) {
            ready.push_back(i);
        }
    }
    for (size_t i = 0; i < ready.size(); ++i) {
        poll(wiring.stop);
        for (auto next : consumers[ready[i]]) {
            if (--pending[next] == 0) {
                ready.push_back(next);
            }
        }
    }
    if (ready.size() != links.size()) {
        cycle(recipe, links, pending, wiring.stop);
    }
    return ready;
}

} // namespace

Graph::Graph(Recipe recipe, GraphLimits limits, std::stop_token stop) : recipe_(std::move(recipe)) {
    preflight(recipe_, limits, stop);
    output_ids_ = bindings(recipe_.outputs, stop);
    Wiring wiring(recipe_, stop);
    links_.resize(recipe_.nodes.size());
    for (size_t i = 0; i < recipe_.edges.size(); ++i) {
        poll(stop);
        wiring.connect(links_, i);
    }
    for (size_t i = 0; i < links_.size(); ++i) {
        wiring.check_inputs(i);
    }
    order_ = order(wiring, links_);
    for (auto node : order_) {
        poll(stop);
        for (auto &link : links_[node]) {
            link.from = wiring.resolve(link.from, links_);
        }
    }
    for (const auto &output : recipe_.outputs) {
        poll(stop);
        outputs_.push_back(wiring.resolve(wiring.producer(output.from), links_));
    }
}

Selection Graph::select(std::span<const Id> outputs, std::stop_token stop) const {
    poll(stop);
    if (outputs.empty() || outputs.size() > outputs_.size()) {
        throw GraphError(GraphFault::request, "Invalid output count");
    }
    std::vector<bool> requested(outputs_.size());
    Selection result;
    std::vector<bool> nodes(links_.size()), sources(recipe_.sources.size());
    auto mark = [&](Slot slot) {
        if (slot.node) {
            nodes[*slot.node] = true;
        } else {
            sources[slot.port] = true;
        }
    };
    for (auto id : outputs) {
        poll(stop);
        const auto entry = output_ids_.find(id);
        if (entry == output_ids_.end() || requested[entry->second]) {
            throw GraphError(GraphFault::request, "Missing or repeated output", {}, id);
        }
        result.outputs.push_back(entry->second);
        mark(outputs_[entry->second]);
        requested[entry->second] = true;
    }
    for (auto node : std::views::reverse(order_)) {
        poll(stop);
        if (nodes[node]) {
            result.nodes.push_back(node);
            for (auto link : links_[node]) {
                mark(link.from);
            }
        }
    }
    std::ranges::reverse(result.nodes);
    for (size_t i = 0; i < sources.size(); ++i) {
        if (sources[i]) {
            result.sources.push_back(i);
        }
    }
    return result;
}

} // namespace didpix::pipe

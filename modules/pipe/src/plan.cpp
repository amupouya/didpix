#include <didpix/pipe/plan.hpp>
#include <algorithm>
#include <cmath>
#include <limits>
#include <map>
#include <system_error>

namespace didpix::pipe {

namespace {

void poll(std::stop_token stop) {
    if (stop.stop_requested()) {
        throw std::system_error(std::make_error_code(std::errc::operation_canceled));
    }
}

void charge(size_t &used, size_t bytes, size_t limit) {
    if (bytes > limit - used) {
        throw std::length_error("Pipeline memory budget exceeded");
    }
    used += bytes;
}

void validate(const Type &type, const Layout &layout) {
    (void)layout.bytes();
    if (!type.axes.empty() && type.axes.size() != layout.shape.size()) {
        throw std::invalid_argument("Axis count does not match layout");
    }
}

void check_inputs(const Graph &graph, const Step &step, auto layout) {
    const auto &descriptor = step.descriptor;
    const auto &node = graph.recipe().nodes[step.node];
    if (!descriptor.inputs.empty() && descriptor.inputs.size() != node.inputs.size()) {
        throw std::invalid_argument("Stage input count mismatch");
    }
    const Layout *first = nullptr;
    for (auto link : graph.inputs(step.node)) {
        const auto &input = layout(link.from);
        if (!descriptor.inputs.empty()) {
            auto concrete = input;
            concrete.dynamic = false;
            descriptor.inputs[link.input].check(concrete);
        }
        if (descriptor.equal_inputs && first && first->shape != input.shape) {
            throw std::invalid_argument("Incompatible stage input dimensions");
        }
        first = &input;
    }
}

} // namespace

size_t Layout::bytes() const {
    if (!item || shape.size() > 64) {
        throw std::invalid_argument("Invalid element width or rank");
    }
    size_t count = item;
    for (auto dimension : shape) {
        if (!dimension) {
            throw std::invalid_argument("Empty pipeline dimension");
        }
        if (dimension > std::numeric_limits<size_t>::max() / count) {
            throw std::length_error("Pipeline shape overflow");
        }
        count *= dimension;
    }
    return count;
}

void Layout::check(const Layout &actual) const {
    (void)actual.bytes();
    if (actual.dynamic || item != actual.item || shape.size() != actual.shape.size()) {
        throw std::invalid_argument("Runtime storage mismatch");
    }
    for (size_t i = 0; i < shape.size(); ++i) {
        if (actual.shape[i] > shape[i] || (!dynamic && actual.shape[i] != shape[i])) {
            throw std::invalid_argument("Runtime shape mismatch");
        }
    }
}

Preview preview(const Descriptor &descriptor, size_t width, size_t height, Rect requested,
                double scale, bool allow_approximation) {
    const auto [x, y, w, h] = requested;
    if (!w || !h || w > width || h > height || x > width - w || y > height - h ||
        !std::isfinite(scale) || scale <= 0) {
        throw std::invalid_argument("Invalid preview region");
    }
    const Rect full{0, 0, width, height};
    if (descriptor.global && !allow_approximation) {
        return {requested, full, scale, false};
    }
    // Clip each margin before adding, including a caller-supplied SIZE_MAX halo.
    const auto left = std::min(x, descriptor.halo), top = std::min(y, descriptor.halo);
    const auto right = std::min(width - x - w, descriptor.halo);
    const auto bottom = std::min(height - y - h, descriptor.halo);
    const Rect support{x - left, y - top, w + left + right, h + top + bottom};
    return {requested, support, scale, descriptor.global && support != full};
}

Plan::Plan(Graph graph, std::vector<Layout> sources, std::vector<Descriptor> descriptors,
           std::span<const Id> outputs, PlanLimits limits, std::stop_token stop)
    : graph_(std::move(graph)), selected_(graph_.select(outputs, stop)),
      sources_(std::move(sources)) {
    const auto &recipe = graph_.recipe();
    if (sources_.size() != recipe.sources.size()) {
        throw std::invalid_argument("Missing source layout");
    }
    for (auto index : selected_.sources) {
        validate(recipe.sources[index].type, sources_[index]);
    }
    bind(std::move(descriptors), stop);
    allocate(limits, stop);
}

const Buffer &Plan::buffer(Slot slot) const & {
    if (!slot.node) {
        throw std::invalid_argument("External sources have no working block");
    }
    return steps_.at(positions_.at(*slot.node)).outputs.at(slot.port);
}

void Plan::bind(std::vector<Descriptor> descriptors, std::stop_token stop) {
    const auto &nodes = graph_.recipe().nodes;
    if (descriptors.size() > nodes.size()) {
        throw std::invalid_argument("Too many stage descriptors");
    }
    std::unordered_map<Id, size_t> index;
    for (size_t i = 0; i < descriptors.size(); ++i) {
        if (!index.emplace(descriptors[i].node, i).second) {
            throw std::invalid_argument("Duplicate stage descriptor");
        }
    }
    positions_.assign(nodes.size(), selected_.nodes.size());
    steps_.reserve(selected_.nodes.size());
    for (auto position : selected_.nodes) {
        poll(stop);
        const auto &node = nodes[position];
        auto found = index.find(node.id);
        if (found == index.end()) {
            throw std::invalid_argument("Missing stage descriptor");
        }
        auto &descriptor = descriptors[found->second];
        if (!descriptor.supported || descriptor.operation != node.operation ||
            descriptor.outputs.size() != node.outputs.size()) {
            throw std::invalid_argument("Unsupported operation or signature");
        }
        const auto current = steps_.size();
        positions_[position] = current;
        Step step{position, std::move(descriptor), {}};
        check_inputs(graph_, step, [&](Slot slot) -> const Layout & {
            return slot.node ? buffer(slot).layout : sources_[slot.port];
        });
        for (size_t i = 0; i < node.outputs.size(); ++i) {
            const auto &layout = step.descriptor.outputs[i];
            validate(node.outputs[i].type, layout);
            step.outputs.push_back({layout, current, current, 0});
        }
        for (auto link : graph_.inputs(position)) {
            if (link.from.node) {
                steps_[positions_[*link.from.node]].outputs[link.from.port].last = current;
            }
        }
        scratch_ = std::max(scratch_, step.descriptor.scratch);
        steps_.push_back(std::move(step));
    }
    for (const auto &node : nodes) {
        index.erase(node.id);
    }
    if (!index.empty()) {
        throw std::invalid_argument("Descriptor for unknown node");
    }
}

void Plan::allocate(PlanLimits limits, std::stop_token stop) {
    if (scratch_ > limits.scratch) {
        throw std::length_error("Stage scratch budget exceeded");
    }
    charge(reserved_, scratch_, limits.bytes);
    for (auto output : selected_.outputs) {
        const auto slot = graph_.output(output);
        if (slot.node) {
            auto &product = steps_[positions_[*slot.node]].outputs[slot.port];
            // Different public names may pin the same stage output.
            if (product.last == steps_.size()) {
                continue;
            }
            product.last = steps_.size();
        }
        const auto &layout = slot.node ? buffer(slot).layout : sources_[slot.port];
        charge(retained_, layout.bytes(), limits.retained);
    }

    // Release only after the final consumer returns. Current input and
    // output storage therefore never overlap, even at a fork or join.
    std::vector<std::vector<size_t>> release(steps_.size() + 1);
    std::multimap<size_t, size_t> free;
    for (size_t i = 0; i < steps_.size(); ++i) {
        poll(stop);
        for (auto &output : steps_[i].outputs) {
            const auto size = output.layout.bytes();
            auto slot = free.lower_bound(size);
            if (slot == free.end()) {
                charge(reserved_, size, limits.bytes);
                output.block = blocks_.size();
                blocks_.push_back(size);
            } else {
                output.block = slot->second;
                free.erase(slot);
            }
            release[output.last].push_back(output.block);
        }
        for (auto block : release[i]) {
            free.emplace(blocks_[block], block);
        }
    }
}

} // namespace didpix::pipe

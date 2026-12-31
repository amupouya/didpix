#include <didpix/pipe/run.hpp>
#include <algorithm>
#include <cstring>
#include <exception>
#include <system_error>
#include <unordered_map>

namespace didpix::pipe {

std::span<const std::byte> Product::bytes() const & {
    const auto size = layout.bytes();
    if (!storage || storage->size() < size) {
        throw std::invalid_argument("Incomplete product storage");
    }
    return std::span(*storage).first(size);
}

RunError::RunError(std::vector<Report> reports)
    : std::runtime_error("Pipeline stage failed or was cancelled"), stages(std::move(reports)) {}

namespace {

// Convert validated port IDs to edge positions once. Skipping a wide stage
// then needs one indexed read per output, even for shuffled declarations.
std::vector<size_t> bind_bypass(const Graph &graph, size_t index) {
    const auto &node = graph.recipe().nodes[index];
    if (node.bypass.size() != node.outputs.size()) {
        return {};
    }
    std::unordered_map<Id, size_t> inputs, routes;
    const auto links = graph.inputs(index);
    for (size_t i = 0; i < links.size(); ++i) {
        inputs.emplace(node.inputs[links[i].input].id, i);
    }
    for (const auto &route : node.bypass) {
        routes.emplace(route.output, inputs.at(route.input));
    }
    std::vector<size_t> positions;
    positions.reserve(node.outputs.size());
    for (const auto &port : node.outputs) {
        positions.push_back(routes.at(port.id));
    }
    return positions;
}

} // namespace

Runner::Runner(Plan plan, std::vector<Adapter> adapters) : plan_(std::move(plan)) {
    if (adapters.size() != plan_.steps().size()) {
        throw std::invalid_argument("Expected one adapter per selected stage");
    }
    std::unordered_map<Id, size_t> index;
    for (size_t i = 0; i < adapters.size(); ++i) {
        if (!adapters[i].kernel || !index.emplace(adapters[i].node, i).second) {
            throw std::invalid_argument("Invalid or duplicate adapter");
        }
    }
    stages_.reserve(adapters.size());
    for (const auto &step : plan_.steps()) {
        const auto found = index.find(step.descriptor.node);
        if (found == index.end() ||
            adapters[found->second].operation != step.descriptor.operation) {
            throw std::invalid_argument("Stage adapter mismatch");
        }
        stages_.push_back(
            {std::move(adapters[found->second]), bind_bypass(plan_.graph(), step.node)});
    }
}

namespace {

void poll(std::stop_token stop) {
    if (stop.stop_requested()) {
        throw std::system_error(std::make_error_code(std::errc::operation_canceled));
    }
}

void validate_feeds(const Plan &plan, std::span<const Feed> feeds, const RunKey &key) {
    validate(plan.graph(), plan.selection(), key);
    if (feeds.size() != key.inputs.size()) {
        throw std::invalid_argument("Missing pipeline input");
    }
    for (size_t i = 0; i < feeds.size(); ++i) {
        const auto &input = feeds[i];
        const auto &expected = key.inputs[i];
        plan.sources()[plan.selection().sources[i]].check(input.layout);
        if (input.port != expected.port ||
            input.origin != Origin{expected.source, expected.revision} ||
            input.calibration != expected.calibration || input.layout.shape != expected.shape ||
            input.layout.bytes() != input.bytes.size()) {
            throw std::invalid_argument("Incompatible input identity or storage");
        }
    }
}

void bypass(std::span<const size_t> routes, Call call) {
    if (routes.size() != call.outputs.size()) {
        throw std::invalid_argument("Skipped stage has no complete bypass");
    }
    for (size_t i = 0; i < routes.size(); ++i) {
        auto &output = call.outputs[i];
        const auto &input = call.inputs[routes[i]];
        output.layout.check(input.layout);
        output.layout = input.layout;
        std::memcpy(output.bytes.data(), input.bytes.data(), input.bytes.size());
    }
}

struct Block {
    std::shared_ptr<std::vector<std::byte>> data;
    Layout actual;
    std::optional<Placement> placement;
};

// Keep feed addresses, dynamic extents and placements local to this call.
// Nothing from a failed kernel is observable by the next job.
struct Frame {
    const Plan &plan;
    std::vector<const Feed *> sources;
    std::vector<Block> blocks;
    std::vector<Read> inputs;
    std::vector<Write> outputs;

    Frame(const Plan &plan, std::span<const Feed> feeds,
          std::vector<std::shared_ptr<std::vector<std::byte>>> &storage, std::stop_token stop)
        : plan(plan), sources(plan.sources().size()) {
        for (size_t i = 0; i < feeds.size(); ++i) {
            sources[plan.selection().sources[i]] = &feeds[i];
        }
        const auto sizes = plan.blocks();
        storage.resize(sizes.size());
        blocks.reserve(sizes.size());
        for (size_t i = 0; i < sizes.size(); ++i) {
            poll(stop);
            auto &bytes = storage[i];
            if (!bytes || bytes->size() != sizes[i]) {
                bytes.reset();
                bytes = std::make_shared<std::vector<std::byte>>(sizes[i]);
            } else {
                std::ranges::fill(*bytes, std::byte{});
            }
            blocks.push_back({bytes, {}, {}});
        }
    }

    Read read(Id port, Slot slot) const {
        if (!slot.node) {
            const auto &feed = *sources[slot.port];
            return {port, feed.layout, feed.bytes};
        }
        const auto &block = blocks[plan.buffer(slot).block];
        return {port, block.actual, std::span(*block.data).first(block.actual.bytes())};
    }

    void prepare(const Step &step, const Node &node) {
        inputs.clear();
        outputs.clear();
        for (auto link : plan.graph().inputs(step.node)) {
            auto input = read(node.inputs[link.input].id, link.from);
            if (!step.descriptor.inputs.empty()) {
                step.descriptor.inputs[link.input].check(input.layout);
            }
            if (step.descriptor.equal_inputs && !inputs.empty() &&
                input.layout.shape != inputs.front().layout.shape) {
                throw std::invalid_argument("Dynamic join mismatch");
            }
            inputs.push_back(input);
        }
        for (size_t i = 0; i < step.outputs.size(); ++i) {
            const auto &buffer = step.outputs[i];
            auto &storage = *blocks[buffer.block].data;
            const auto size = buffer.layout.bytes();
            if (buffer.last == plan.steps().size() && storage.size() > size) {
                // This slot's previous value is dead. Release it before allocating
                // the pinned destination to keep the original peak reservation.
                std::vector<std::byte>().swap(storage);
                storage.resize(size);
            }
            outputs.push_back({node.outputs[i].id, buffer.layout, std::span(storage).first(size)});
        }
    }

    void commit(const Step &step, const Node &node, Trace &trace, std::stop_token stop) {
        for (size_t i = 0; i < outputs.size(); ++i) {
            auto &output = outputs[i];
            const auto &buffer = step.outputs[i];
            buffer.layout.check(output.layout);
            auto &block = blocks[buffer.block];
            if (output.port != node.outputs[i].id || output.bytes.data() != block.data->data() ||
                output.bytes.size() != buffer.layout.bytes()) {
                throw std::invalid_argument("Kernel replaced its destination");
            }
            block.actual = std::move(output.layout);
            block.placement = output.placement;
            if (trace.enabled() && !trace.truncated()) {
                Event event{node.id, node.operation, output.port};
                event.changes = std::move(output.changes);
                event.placement = output.placement;
                event.shape = block.actual.shape;
                event.dtype = node.outputs[i].type.scalar;
                for (auto link : plan.graph().inputs(step.node)) {
                    if (link.from.node) {
                        const auto &parent = plan.graph().recipe().nodes[*link.from.node];
                        event.inputs.push_back({parent.id, parent.outputs[link.from.port].id});
                    } else {
                        const auto &source = *sources[link.from.port];
                        event.inputs.push_back({{}, source.port});
                        event.sources.push_back(source.origin);
                    }
                }
                trace.record(std::move(event), output.bytes.first(block.actual.bytes()),
                             Capture::stored, stop);
            }
        }
    }

    Product product(size_t index) const {
        const auto slot = plan.graph().output(index);
        const auto id = plan.graph().recipe().outputs[index].id;
        if (slot.node) {
            const auto &block = blocks[plan.buffer(slot).block];
            // Do not expose the unused tail of a recycled block.
            block.data->resize(block.actual.bytes());
            return {id, block.actual, block.data, block.placement};
        }
        // Identity routes must not outlive borrowed caller memory.
        const auto &feed = *sources[slot.port];
        return {id,
                feed.layout,
                std::make_shared<std::vector<std::byte>>(feed.bytes.begin(), feed.bytes.end()),
                {}};
    }
};

} // namespace

Recording Runner::resolve(RunKey key, const DrawValue &draw, const SkipStage &skip,
                          ReplayLimits limits) const {
    poll(limits.stop);
    validate(plan_.graph(), plan_.selection(), key);
    if (key.sampler != Sampler::version || key.stages.size() > limits.stages) {
        throw std::invalid_argument("Unsupported sampler or stage count");
    }
    auto remaining = limits.draws;
    std::vector<Resolved> choices;
    choices.reserve(key.stages.size());
    for (const auto &stage : key.stages) {
        poll(limits.stop);
        if (stage.settings != stages_[choices.size()].adapter.settings ||
            (!stage.draws.empty() && !draw)) {
            throw std::invalid_argument("Unresolved stage parameters");
        }
        if (stage.draws.size() > remaining) {
            throw std::length_error("Draw budget exceeded");
        }
        remaining -= stage.draws.size();
        Resolved resolved{stage.stage, false, {}};
        resolved.draws.reserve(stage.draws.size());
        for (auto spec : stage.draws) {
            poll(limits.stop);
            const auto id = scope(key, stage.stage, spec.id);
            Sampler sampler(id, {.stop = limits.stop});
            resolved.draws.push_back({id, draw(stage, spec, sampler)});
        }
        resolved.skipped = skip && skip(stage, resolved.draws);
        choices.push_back(std::move(resolved));
    }
    return Recording(std::move(key), std::move(choices), limits);
}

Result Runner::run(std::span<const Feed> inputs, const RunKey &request, const Recording &record,
                   ReplayMode mode, TraceLimits trace, std::stop_token stop) const {
    Workspace workspace;
    return run_with(workspace, inputs, request, record, mode, std::move(trace), stop);
}

Result Runner::run_with(Workspace &workspace, std::span<const Feed> inputs, const RunKey &request,
                        const Recording &record, ReplayMode mode, TraceLimits trace,
                        std::stop_token stop) const {
    if (workspace.active_.test_and_set(std::memory_order_acquire)) {
        throw std::logic_error("Pipeline workspace is busy");
    }

    struct Release {
        std::atomic_flag &active;

        ~Release() { active.clear(std::memory_order_release); }
    } release{workspace.active_};

    poll(stop);
    validate_feeds(plan_, inputs, request);
    const auto reuse = record.match(request, mode, {.stop = stop});
    Result result{{}, {}, Trace(std::move(trace))};
    for (size_t i = 0; i < stages_.size(); ++i) {
        if (!reuse.indices[i] || stages_[i].adapter.settings != request.stages[i].settings) {
            throw std::invalid_argument("Unresolved stage settings");
        }
        result.stages.push_back({stages_[i].adapter.node, Status::pending});
    }

    workspace.scratch_.assign(plan_.scratch(), std::byte{});
    Frame work(plan_, inputs, workspace.storage_, stop);
    for (size_t i = 0; i < stages_.size(); ++i) {
        const auto &step = plan_.steps()[i];
        const auto &node = plan_.graph().recipe().nodes[step.node];
        const auto &choices = record.choices()[*reuse.indices[i]];
        try {
            poll(stop);
            work.prepare(step, node);
            Call call{work.inputs, work.outputs,
                      std::span(workspace.scratch_).first(step.descriptor.scratch), choices, stop};
            if (choices.skipped) {
                bypass(stages_[i].bypass, call);
            } else {
                stages_[i].adapter.kernel(call);
            }
            poll(stop);
            work.commit(step, node, result.trace, stop);
            result.stages[i].status = choices.skipped ? Status::skipped : Status::produced;
        } catch (...) {
            result.stages[i].status = stop.stop_requested() ? Status::cancelled : Status::failed;
            std::throw_with_nested(RunError(std::move(result.stages)));
        }
    }
    for (auto index : plan_.selection().outputs) {
        poll(stop);
        result.outputs.push_back(work.product(index));
        // Even a weak observer may lock delivered storage later. Remove it
        // from the workspace before releasing the call's exclusive access.
        const auto slot = plan_.graph().output(index);
        if (slot.node) {
            workspace.storage_[plan_.buffer(slot).block].reset();
        }
    }
    return result;
}

} // namespace didpix::pipe

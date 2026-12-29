#include <didpix/pipe/run.hpp>
#include <algorithm>
#include <cstring>
#include <exception>
#include <system_error>

namespace didpix::pipe {

std::span<const std::byte> Product::bytes() const & {
    return std::span(*storage).first(layout.bytes());
}

RunError::RunError(std::vector<Report> reports)
    : std::runtime_error("Pipeline stage failed or was cancelled"), stages(std::move(reports)) {}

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
    adapters_.reserve(adapters.size());
    for (const auto &step : plan_.steps()) {
        const auto found = index.find(step.descriptor.node);
        if (found == index.end() ||
            adapters[found->second].operation != step.descriptor.operation) {
            throw std::invalid_argument("Stage adapter mismatch");
        }
        adapters_.push_back(std::move(adapters[found->second]));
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

void bypass(const Node &node, Call call) {
    for (auto &output : call.outputs) {
        const auto route = std::ranges::find(node.bypass, output.port, &Bypass::output);
        if (route == node.bypass.end()) {
            throw std::invalid_argument("Skipped stage has no declared bypass");
        }
        const auto input = std::ranges::find(call.inputs, route->input, &Read::port);
        if (input == call.inputs.end() || input->bytes.size() > output.bytes.size()) {
            throw std::invalid_argument("Bypass input does not fit");
        }
        output.layout = input->layout;
        std::memcpy(output.bytes.data(), input->bytes.data(), input->bytes.size());
    }
}

struct Block {
    std::shared_ptr<std::vector<std::byte>> data;
    Layout actual;
    std::optional<Placement> placement;
};

// Mutable storage belongs to one invocation. The plan and kernels can be
// reused concurrently, and only retained blocks survive successful delivery.
struct Workspace {
    const Plan &plan;
    std::vector<const Feed *> sources;
    std::vector<Block> blocks;
    std::vector<std::byte> scratch;
    std::vector<Read> inputs;
    std::vector<Write> outputs;

    Workspace(const Plan &plan, std::span<const Feed> feeds, std::stop_token stop)
        : plan(plan), sources(plan.sources().size()), scratch(plan.scratch()) {
        for (size_t i = 0; i < feeds.size(); ++i) {
            sources[plan.selection().sources[i]] = &feeds[i];
        }
        blocks.reserve(plan.blocks().size());
        for (auto bytes : plan.blocks()) {
            poll(stop);
            blocks.push_back({std::make_shared<std::vector<std::byte>>(bytes), {}, {}});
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
            auto bytes = std::span(*blocks[buffer.block].data).first(buffer.layout.bytes());
            outputs.push_back({node.outputs[i].id, buffer.layout, bytes});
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
        if (stage.settings != adapters_[choices.size()].settings ||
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
    poll(stop);
    validate_feeds(plan_, inputs, request);
    const auto reuse = record.match(request, mode, {.stop = stop});
    Result result{{}, {}, Trace(std::move(trace))};
    for (size_t i = 0; i < adapters_.size(); ++i) {
        if (!reuse.indices[i] || adapters_[i].settings != request.stages[i].settings) {
            throw std::invalid_argument("Unresolved stage settings");
        }
        result.stages.push_back({adapters_[i].node, Status::pending});
    }

    Workspace work(plan_, inputs, stop);
    for (size_t i = 0; i < adapters_.size(); ++i) {
        const auto &step = plan_.steps()[i];
        const auto &node = plan_.graph().recipe().nodes[step.node];
        const auto &choices = record.choices()[*reuse.indices[i]];
        try {
            poll(stop);
            work.prepare(step, node);
            Call call{work.inputs, work.outputs,
                      std::span(work.scratch).first(step.descriptor.scratch), choices, stop};
            if (choices.skipped) {
                bypass(node, call);
            } else {
                adapters_[i].kernel(call);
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
    }
    return result;
}

} // namespace didpix::pipe

#include <didpix/model/invocation.hpp>

namespace didpix::model {
tensor::View Product::read() const & {
    if (const auto *owner = std::get_if<tensor::Tensor>(&data)) {
        return owner->read();
    }
    return std::get<tensor::View>(data);
}

Result run(Session &session, std::span<const Input> inputs, std::span<const Output> outputs,
           Limits limits, Phase phase) {
    return Invocation(session, inputs, outputs, limits).execute(phase);
}

Invocation::Invocation(Session &session, std::span<const Input> inputs,
                       std::span<const Output> outputs, Limits limits)
    : session_(session), plan_(prepare(session.signature(), inputs, outputs, limits)),
      limits_(limits) {
    const auto &plan = plan_;
    // Enforce the worker's combined limit before allocating host outputs.
    if (const auto &gpu = session.identity().cuda;
        gpu && (plan.input_bytes > gpu->io_bytes ||
                plan.output_bytes > gpu->io_bytes - plan.input_bytes)) {
        throw std::length_error("CUDA I/O budget exceeded");
    }
}

Result Invocation::execute(Phase phase) {
    if (consumed_) {
        throw std::logic_error("Model binding already consumed");
    }
    consumed_ = true;
    auto &plan = plan_;
    auto &session = session_;
    const auto &limits = limits_;
    Result result{{}, plan.input_bytes, plan.output_bytes, plan.owned_bytes, phase, false};
    // Keep owners stable while the backend borrows their buffers.
    result.outputs.reserve(plan.outputs.size());
    std::vector<Destination> destinations;
    destinations.reserve(plan.outputs.size());
    for (auto &slot : plan.outputs) {
        tensor::checkpoint(limits.stop);
        const auto &name = session.signature().outputs()[slot.index].name;
        const auto &role = session.identity().roles.at(name);
        if (slot.storage) {
            result.outputs.push_back({name, role, slot.storage->read()});
            destinations.push_back({slot.index, std::move(*slot.storage)});
        } else {
            result.outputs.push_back(
                {name, role, tensor::Tensor(slot.type, std::move(slot.shape), limits.outputs)});
            auto &owner = std::get<tensor::Tensor>(result.outputs.back().data);
            destinations.push_back({slot.index, owner.write()});
        }
    }
    result.cold = session.dispatch(plan.inputs, destinations, phase, limits.stop);
    return result;
}
} // namespace didpix::model

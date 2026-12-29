#include <didpix/model/run.hpp>

namespace didpix::model {
tensor::View Product::read() const & {
    if (const auto *owner = std::get_if<tensor::Tensor>(&data)) {
        return owner->read();
    }
    return std::get<tensor::View>(data);
}

Result run(Session &session, std::span<const Input> inputs, std::span<const Output> outputs,
           Limits limits, Phase phase) {
    auto plan = prepare(session.signature(), inputs, outputs, limits);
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

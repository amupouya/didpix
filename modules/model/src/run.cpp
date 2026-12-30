#include <didpix/model/invocation.hpp>
#include <algorithm>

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

namespace {

bool fits(const Session &session, const Binding &plan) {
    const auto &gpu = session.identity().cuda;
    return !gpu || (plan.input_bytes <= gpu->io_bytes &&
                    plan.output_bytes <= gpu->io_bytes - plan.input_bytes);
}

// Only a one-shot invocation can transfer its output shape and destination.
// Repeated row windows retain the plan and return fresh output owners.
Result dispatch(Session &session, Binding &plan, const Limits &limits, Phase phase, bool consume) {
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
                {name, role,
                 tensor::Tensor(slot.type, consume ? std::move(slot.shape) : slot.shape,
                                limits.outputs)});
            auto &owner = std::get<tensor::Tensor>(result.outputs.back().data);
            destinations.push_back({slot.index, owner.write()});
        }
    }
    result.cold = session.dispatch(plan.inputs, destinations, phase, limits.stop);
    return result;
}
} // namespace

Invocation::Invocation(Session &session, std::span<const Input> inputs,
                       std::span<const Output> outputs, Limits limits)
    : session_(session), plan_(prepare(session.signature(), inputs, outputs, limits)),
      limits_(limits) {
    if (!fits(session, plan_)) {
        throw std::length_error("CUDA I/O budget exceeded");
    }
}

Result Invocation::execute(Phase phase) {
    if (consumed_) {
        throw std::logic_error("Model binding already consumed");
    }
    consumed_ = true;
    return dispatch(session_, plan_, limits_, phase, true);
}

std::optional<RowInvocation> RowInvocation::prepare(Session &session, std::span<const Input> inputs,
                                                    std::span<const size_t> rows, size_t count,
                                                    std::span<const Output> outputs,
                                                    Limits limits) {
    tensor::checkpoint(limits.stop);
    if (!count || rows.empty() || rows.size() > inputs.size() ||
        std::ranges::any_of(outputs, [](const auto &out) { return out.storage.has_value(); })) {
        throw std::invalid_argument("Expected nonempty row bindings and owned outputs");
    }
    RowInvocation result(session, limits);
    result.sources_.reserve(rows.size());
    std::vector<Input> window(inputs.begin(), inputs.end());
    std::vector<bool> used(inputs.size());
    for (const auto i : rows) {
        tensor::checkpoint(limits.stop);
        if (i >= inputs.size() || used[i]) {
            throw std::invalid_argument("Invalid row input position");
        }
        used[i] = true;
        const auto &view = inputs[i].value;
        auto shape = view.layout().shape();
        if (shape.empty() || shape[0] < count) {
            throw std::invalid_argument("Invalid row count");
        }
        const auto bytes = view.flat();
        const auto stride = bytes.size() / shape[0];
        result.max_first_ = std::min(result.max_first_, shape[0] - count);
        result.sources_.push_back({session.signature().input(inputs[i].name), bytes, stride});
        shape[0] = count;
        window[i].value = tensor::View(bytes.first(count * stride), view.dtype(),
                                       tensor::Layout(std::move(shape)));
    }
    // Test the device ceiling before applying caller budgets. An oversized
    // probe may still yield a smaller, valid CUDA batch.
    const auto probe = session.identity().cuda ? Limits{SIZE_MAX, SIZE_MAX, limits.stop} : limits;
    result.binding_ = model::prepare(session.signature(), window, outputs, probe);
    if (!fits(session, result.binding_)) {
        return {};
    }
    if (result.binding_.input_bytes > limits.inputs ||
        result.binding_.output_bytes > limits.outputs) {
        throw std::length_error("Bound tensor budget exceeded");
    }
    return result;
}

Result RowInvocation::execute(size_t first, Phase phase) {
    tensor::checkpoint(limits_.stop);
    if (first > max_first_) {
        throw std::out_of_range("Window exceeds row input");
    }
    for (const auto &[port, bytes, stride] : sources_) {
        auto &view = binding_.inputs[port];
        // Each row advances by an integral number of elements. The first
        // window established type, alignment, compactness and payload size.
        const auto part = bytes.subspan(first * stride, view.storage().size());
        if (part.data() != view.storage().data()) {
            view = tensor::View(part, view.dtype(), view.layout());
        }
    }
    return dispatch(session_, binding_, limits_, phase, false);
}
} // namespace didpix::model

#include <didpix/model/bind.hpp>
#include <didpix/tensor/size.hpp>
#include <algorithm>

namespace didpix::model {
namespace {

void charge(size_t &total, size_t n, size_t limit) {
    if (n > limit - total) {
        throw std::length_error("Bound tensor budget exceeded");
    }
    total += n;
}

void check_storage(std::vector<Interval> *ranges, const auto &view, bool writer) {
    const auto bytes = view.flat();
    if (bytes.empty()) {
        return;
    }
    if (reinterpret_cast<uintptr_t>(bytes.data()) % tensor::width(view.dtype())) {
        throw std::invalid_argument("Unaligned model storage");
    }
    if (ranges) {
        const auto first = reinterpret_cast<uintptr_t>(bytes.data());
        ranges->push_back({first, first + bytes.size(), writer});
    }
}

} // namespace

// Keeping the farthest read and write handles nested read-only windows.
void check_ranges(std::span<Interval> ranges) {
    std::ranges::sort(ranges, {}, &Interval::first);
    uintptr_t read = 0, write = 0;
    for (const auto &range : ranges) {
        if (range.first > range.last) {
            throw std::invalid_argument("Reversed model interval");
        }
        if (range.first == range.last) {
            continue;
        }
        if (range.first < write || (range.writer && range.first < read)) {
            throw std::invalid_argument("Aliased model destination");
        }
        auto &end = range.writer ? write : read;
        end = std::max(end, range.last);
    }
}

namespace {
// A request with explicit shape contributes to symbol resolution even
// when it follows an output that needs those symbols.
struct Selected {
    size_t index;
    std::optional<size_t> bytes;
};

std::vector<Selected> selection(const Signature &signature, std::span<const Output> outputs,
                                Symbols &symbols, const std::stop_token &stop) {
    if (outputs.empty()) {
        return {};
    }
    const auto ports = signature.outputs();
    std::vector<bool> used(ports.size());
    std::vector<Selected> selected;
    selected.reserve(outputs.size());
    for (const auto &output : outputs) {
        tensor::checkpoint(stop);
        const auto i = signature.output(output.name);
        if (used[i] || !ports[i].dtype) {
            throw std::invalid_argument("Repeated or unsupported output");
        }
        used[i] = true;
        auto &item = selected.emplace_back(Selected{i, {}});
        if (output.storage) {
            const auto &value = *output.storage;
            if (output.shape && *output.shape != value.layout().shape()) {
                throw std::invalid_argument("Conflicting output shapes");
            }
            item.bytes = match_bytes(ports[i], value.dtype(), value.layout().shape(), symbols);
        } else if (output.shape) {
            item.bytes = match_bytes(ports[i], *ports[i].dtype, *output.shape, symbols);
        }
    }
    return selected;
}

// The common case is already in signature order. Allocate a permutation
// only after detecting a mismatch.
std::vector<const Input *> reorder(const Signature &signature, std::span<const Input> inputs) {
    if (std::ranges::equal(signature.inputs(), inputs, {}, &Port::name, &Input::name)) {
        return {};
    }
    std::vector<const Input *> ordered(inputs.size());
    for (const auto &input : inputs) {
        auto &entry = ordered[signature.input(input.name)];
        if (entry) {
            throw std::invalid_argument("Repeated model input");
        }
        entry = &input;
    }
    return ordered;
}

Slot slot(const Port &port, size_t index, const Output *request, const Symbols &symbols) {
    if (!port.dtype) {
        throw std::invalid_argument("Unsupported result type");
    }
    if (request && request->storage) {
        return {index, *port.dtype, request->storage->layout().shape(), request->storage};
    }
    if (request && request->shape) {
        return {index, *port.dtype, *request->shape, {}};
    }
    auto shape = resolve(port, symbols);
    if (!shape) {
        throw std::invalid_argument("Explicit output shape required for " + port.name);
    }
    return {index, *port.dtype, std::move(*shape), {}};
}

} // namespace

Binding prepare(const Signature &signature, std::span<const Input> inputs,
                std::span<const Output> outputs, Limits limits) {
    tensor::checkpoint(limits.stop);
    if (inputs.size() != signature.inputs().size() || outputs.size() > signature.outputs().size()) {
        throw std::invalid_argument("Binding count mismatch");
    }
    Binding result;
    Symbols symbols;
    std::vector<Interval> ranges;
    const auto ordered = reorder(signature, inputs);
    const bool borrowed =
        std::ranges::any_of(outputs, [](const Output &o) { return o.storage.has_value(); });
    if (borrowed) {
        ranges.reserve(inputs.size() + outputs.size());
    }
    result.inputs.reserve(inputs.size());
    for (size_t i = 0; i < inputs.size(); ++i) {
        tensor::checkpoint(limits.stop);
        const auto &view = ordered.empty() ? inputs[i].value : ordered[i]->value;
        const auto bytes =
            match_bytes(signature.inputs()[i], view.dtype(), view.layout().shape(), symbols);
        check_storage(borrowed ? &ranges : nullptr, view, false);
        charge(result.input_bytes, bytes, limits.inputs);
        result.inputs.push_back(view);
    }
    // Collect explicit symbols first so output order cannot affect inference.
    const auto selected = selection(signature, outputs, symbols, limits.stop);
    const auto count = outputs.empty() ? signature.outputs().size() : outputs.size();
    result.outputs.reserve(count);
    for (size_t i = 0; i < count; ++i) {
        tensor::checkpoint(limits.stop);
        const auto [index, known] = outputs.empty() ? Selected{i, {}} : selected[i];
        auto out = slot(signature.outputs()[index], index, outputs.empty() ? nullptr : &outputs[i],
                        symbols);
        const auto bytes = known ? *known : tensor::compact_size(out.shape).bytes(out.type);
        charge(result.output_bytes, bytes, limits.outputs);
        if (out.storage) {
            check_storage(&ranges, *out.storage, true);
        } else {
            result.owned_bytes += bytes;
        }
        result.outputs.push_back(std::move(out));
    }
    if (borrowed) {
        check_ranges(ranges);
    }
    return result;
}
} // namespace didpix::model

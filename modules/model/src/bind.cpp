#include <didpix/model/bind.hpp>
#include <algorithm>
#include <numeric>

namespace didpix::model {
namespace {

void charge(size_t &total, size_t n, size_t limit) {
    if (n > limit - total) {
        throw std::length_error("Bound tensor budget exceeded");
    }
    total += n;
}

struct Interval {
    const std::byte *first, *last;
    bool writer;
};

void add(std::vector<Interval> &ranges, const auto &view, bool writer) {
    const auto bytes = view.flat();
    if (bytes.empty()) {
        return;
    }
    if (reinterpret_cast<uintptr_t>(bytes.data()) % tensor::width(view.dtype())) {
        throw std::invalid_argument("Unaligned model storage");
    }
    ranges.push_back({bytes.data(), bytes.data() + bytes.size(), writer});
}

// Track the farthest read and write separately. Nested read-only views
// may overlap one another without hiding a conflict with a later writer.
void check_ranges(std::vector<Interval> &ranges) {
    const std::less<const std::byte *> before;
    std::ranges::sort(ranges, before, &Interval::first);
    const std::byte *read = nullptr, *write = nullptr;
    for (const auto &range : ranges) {
        if ((write && before(range.first, write)) ||
            (range.writer && read && before(range.first, read))) {
            throw std::invalid_argument("Aliased model destination");
        }
        auto &end = range.writer ? write : read;
        if (!end || before(end, range.last)) {
            end = range.last;
        }
    }
}

std::vector<size_t> selection(const Signature &signature, std::span<const Output> outputs,
                              Symbols &symbols) {
    const auto ports = signature.outputs();
    if (outputs.empty()) {
        std::vector<size_t> all(ports.size());
        std::iota(all.begin(), all.end(), 0);
        return all;
    }
    std::vector<bool> used(ports.size());
    std::vector<size_t> indices;
    for (const auto &output : outputs) {
        const auto i = signature.output(output.name);
        if (used[i] || !ports[i].dtype) {
            throw std::invalid_argument("Repeated or unsupported output");
        }
        used[i] = true;
        indices.push_back(i);
        if (output.storage) {
            const auto &value = *output.storage;
            if (output.shape && *output.shape != value.layout().shape()) {
                throw std::invalid_argument("Conflicting output shapes");
            }
            match(ports[i], value.dtype(), value.layout().shape(), symbols);
        } else if (output.shape) {
            match(ports[i], *ports[i].dtype, *output.shape, symbols);
        }
    }
    return indices;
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
    std::vector<const Input *> ordered(inputs.size());
    for (const auto &input : inputs) {
        auto &entry = ordered[signature.input(input.name)];
        if (entry) {
            throw std::invalid_argument("Repeated model input");
        }
        entry = &input;
    }
    result.inputs.reserve(inputs.size());
    for (size_t i = 0; i < ordered.size(); ++i) {
        tensor::checkpoint(limits.stop);
        const auto &view = ordered[i]->value;
        match(signature.inputs()[i], view.dtype(), view.layout().shape(), symbols);
        add(ranges, view, false);
        charge(result.input_bytes, view.footprint().size(), limits.inputs);
        result.inputs.push_back(view);
    }
    // Collect explicit symbols first so output order cannot affect inference.
    const auto indices = selection(signature, outputs, symbols);
    result.outputs.reserve(indices.size());
    for (size_t i = 0; i < indices.size(); ++i) {
        tensor::checkpoint(limits.stop);
        const auto index = indices[i];
        auto out = slot(signature.outputs()[index], index, outputs.empty() ? nullptr : &outputs[i],
                        symbols);
        const auto bytes = tensor::Layout(out.shape).bytes(out.type);
        charge(result.output_bytes, bytes, limits.outputs);
        if (out.storage) {
            add(ranges, *out.storage, true);
        } else {
            result.owned_bytes += bytes;
        }
        result.outputs.push_back(std::move(out));
    }
    check_ranges(ranges);
    return result;
}
} // namespace didpix::model

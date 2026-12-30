#include <didpix/predict/contract.hpp>
#include <didpix/tensor/cast.hpp>

#include <stdexcept>

namespace didpix::predict {
namespace {
std::map<std::string, std::string> roles(std::span<const model::Port> ports,
                                         std::span<const Meaning> specs, auto lookup) {
    std::map<std::string, std::string> result;
    if (ports.size() != specs.size()) {
        throw std::invalid_argument("Incomplete model interpretation");
    }
    for (size_t pos = 0; pos < specs.size(); ++pos) {
        const auto &spec = specs[pos];
        if (spec.role.empty() || !result.emplace(spec.name, spec.role).second) {
            throw std::invalid_argument("Missing role or repeated port");
        }
        // Preserve the model's separate input and output namespaces.
        // Ordered declarations need no lookup in the signature index.
        size_t index = pos;
        if (ports[pos].name != spec.name) {
            try {
                index = lookup(spec.name);
            } catch (const std::out_of_range &) {
                throw std::invalid_argument("Unknown or conflicting port layout");
            }
        }
        const auto &port = ports[index];
        if (!port.shape || !port.dtype || port.shape->size() != spec.axes.size() ||
            (!port.axes.empty() && port.axes != spec.axes)) {
            throw std::invalid_argument("Unknown or conflicting port layout");
        }
        for (size_t i = 0; i < spec.axes.size(); ++i) {
            char c = spec.axes[i];
            if (c < 'A' || c > 'Z' || spec.axes.find(c) != i) {
                throw std::invalid_argument("Ambiguous axes");
            }
        }
    }
    return result;
}
} // namespace

Contract describe(const model::Signature &s, std::span<const Meaning> inputs,
                  std::span<const Meaning> outputs) {
    return {roles(s.inputs(), inputs, [&](const auto &name) { return s.input(name); }),
            roles(s.outputs(), outputs, [&](const auto &name) { return s.output(name); })};
}

void unpack(const tensor::View &source, std::span<float> output, std::optional<tensor::Quant> quant,
            std::stop_token stop) {
    tensor::Layout layout(source.layout().shape());
    if (layout.bytes(tensor::DType::f32) != output.size_bytes()) {
        throw std::invalid_argument("Incorrect result capacity");
    }
    tensor::Writable dest(std::as_writable_bytes(output), tensor::DType::f32, std::move(layout));
    if (quant) {
        tensor::dequantize(source, dest, *quant, stop);
    } else {
        tensor::cast(source, dest, tensor::Overflow::reject, stop);
    }
}
} // namespace didpix::predict

#include <algorithm>
#include <didpix/predict/contract.hpp>
#include <didpix/tensor/cast.hpp>

#include <stdexcept>

namespace didpix::predict {
namespace {
std::map<std::string, std::string> roles(std::span<const model::Port> ports,
                                         std::span<const Meaning> specs) {
    std::map<std::string, std::string> result;
    if (ports.size() != specs.size()) {
        throw std::invalid_argument("Incomplete model interpretation");
    }
    for (const auto &spec : specs) {
        if (spec.role.empty() || !result.emplace(spec.name, spec.role).second) {
            throw std::invalid_argument("Missing role or repeated port");
        }
        auto it = std::ranges::find(ports, spec.name, &model::Port::name);
        if (it == ports.end() || !it->shape || !it->dtype ||
            it->shape->size() != spec.axes.size() || (!it->axes.empty() && it->axes != spec.axes)) {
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
    return {roles(s.inputs(), inputs), roles(s.outputs(), outputs)};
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

#include <didpix/apps/inspector/ports.hpp>
#include <didpix/tensor/view.hpp>
#include <algorithm>

namespace didpix::apps::inspector {

Interface ports(const model::Signature &signature, const model::Symbols &assumptions,
                std::stop_token stop) {
    Interface result;
    for (auto group : {signature.inputs(), signature.outputs()}) {
        for (auto &port : group) {
            tensor::checkpoint(stop);
            if (!port.shape) {
                continue;
            }
            for (auto &dim : *port.shape) {
                if (dim.symbol.empty()) {
                    continue;
                }
                auto &bound = result.bounds.try_emplace(dim.symbol, dim).first->second;
                bound.min = std::max(bound.min, dim.min);
                bound.max = std::min(bound.max, dim.max);
            }
        }
    }
    for (auto &[key, value] : assumptions) {
        auto it = result.bounds.find(key);
        if (it == result.bounds.end() || value < it->second.min || value > it->second.max) {
            throw std::invalid_argument("Unknown or out-of-range shape assumption");
        }
    }
    result.resolved = assumptions;
    for (auto &[key, bound] : result.bounds) {
        if (bound.min == bound.max) {
            result.resolved.emplace(key, bound.min);
        }
    }
    auto describe = [&](auto group, auto &out) {
        out.reserve(group.size());
        for (auto &p : group) {
            tensor::checkpoint(stop);
            auto shape = model::resolve(p, result.resolved);
            std::optional<size_t> bytes;
            if (shape && p.dtype) {
                bytes = tensor::Layout(*shape).bytes(*p.dtype);
            }
            bool dynamic =
                !p.shape || std::ranges::any_of(*p.shape, [](auto &d) { return d.min != d.max; });
            out.push_back({out.size(), dynamic, std::move(shape), bytes});
        }
    };
    describe(signature.inputs(), result.inputs);
    describe(signature.outputs(), result.outputs);
    return result;
}

} // namespace didpix::apps::inspector

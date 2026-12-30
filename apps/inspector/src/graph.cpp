#include <didpix/apps/inspector/graph.hpp>
#include <didpix/tensor/view.hpp>
#include <algorithm>
#include <unordered_set>

namespace didpix::apps::inspector {

Route route(const model::Graph &graph, std::string_view value, std::stop_token stop) {
    tensor::checkpoint(stop);
    if (value.empty()) {
        throw std::invalid_argument("Empty graph value");
    }
    auto &info = graph.info();
    Route result;
    result.incomplete = !info.limitations.empty();
    std::unordered_set<std::string_view> needed{value};
    // ONNX nodes have already been checked in producer order. Removing each
    // consumed output also handles multiple outputs from a single node.
    for (size_t i = info.nodes.size(); i-- > 0 && !needed.empty();) {
        tensor::checkpoint(stop);
        auto &node = info.nodes[i];
        bool active = false;
        for (auto &name : node.outputs) {
            active |= needed.erase(name) != 0;
        }
        if (!active) {
            continue;
        }
        result.nodes.push_back(i);
        for (auto &name : node.inputs) {
            if (!name.empty()) {
                needed.emplace(name);
            }
        }
    }
    std::ranges::reverse(result.nodes);
    auto collect = [&](auto &indices, const auto &items) {
        for (size_t i = 0; i < items.size() && !needed.empty(); ++i) {
            tensor::checkpoint(stop);
            if (needed.erase(items[i].name)) {
                indices.push_back(i);
            }
        }
    };
    collect(result.inputs, info.signature.inputs());
    collect(result.weights, info.weights);
    if (result.nodes.empty() && result.inputs.empty() && result.weights.empty()) {
        throw std::out_of_range("Unknown graph value");
    }
    result.incomplete |= !needed.empty();
    return result;
}

} // namespace didpix::apps::inspector

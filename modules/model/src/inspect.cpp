#include <didpix/model/inspect.hpp>
#include <system_error>

namespace didpix::model {
namespace {

void poll(std::stop_token stop) {
    if (stop.stop_requested()) {
        throw std::system_error(std::make_error_code(std::errc::operation_canceled));
    }
}

void add(size_t &total, size_t count) {
    if (count > SIZE_MAX - total) {
        throw std::overflow_error("Model size overflow");
    }
    total += count;
}

std::optional<size_t> storage(std::span<const Port> ports, const Symbols &symbols, Report &report,
                              std::stop_token stop) {
    size_t bytes = 0;
    bool complete = true;
    for (const auto &port : ports) {
        poll(stop);
        const auto shape = resolve(port, symbols);
        if (!shape || !port.dtype) {
            report.unresolved.push_back(port.name);
            complete = false;
        } else {
            add(bytes, tensor::Layout(*shape).bytes(*port.dtype));
        }
    }
    if (!complete) {
        return {};
    }
    return bytes;
}

using Weights = std::unordered_map<std::string_view, const Weight *>;

void record(Report &report, const Weights &weights, const Node &op, size_t index,
            const std::string &name, size_t start) {
    if (start >= op.inputs.size() || op.inputs[start].empty()) {
        throw std::invalid_argument("Missing quantization scale");
    }
    Quantization q{index, name, op.inputs[start], {}, op.axis};
    if (start + 1 < op.inputs.size()) {
        q.zero = op.inputs[start + 1];
    }
    if (auto scale = weights.find(q.scale); scale != weights.end()) {
        q.scales = scale->second->values;
        if (scale->second->shape.empty()) {
            q.axis.reset();
        }
    }
    if (auto zero = weights.find(q.zero); zero != weights.end()) {
        q.zeros = zero->second->values;
    }
    report.quantization.push_back(std::move(q));
}
} // namespace

Report inspect(const Graph &graph, const Symbols &symbols, std::stop_token stop) {
    poll(stop);
    Report report;
    const auto &info = graph.info();
    report.inputs = storage(info.signature.inputs(), symbols, report, stop);
    report.outputs = storage(info.signature.outputs(), symbols, report, stop);
    Weights weights;
    for (const auto &w : info.weights) {
        poll(stop);
        add(report.elements, tensor::Layout(w.shape).size());
        if (report.weights && w.bytes) {
            add(*report.weights, *w.bytes);
        } else {
            report.weights.reset();
        }
        weights.emplace(w.name, &w);
    }
    for (size_t i = 0; i < info.nodes.size(); ++i) {
        poll(stop);
        const auto &op = info.nodes[i];
        ++report.operators[{op.domain, op.op}];
        if (!op.domain.empty()) {
            continue;
        }
        if (op.op == "QuantizeLinear" || op.op == "DequantizeLinear") {
            record(report, weights, op, i,
                   op.op == "QuantizeLinear" ? op.outputs.at(0) : op.inputs.at(0), 1);
        } else if (op.op == "QLinearConv" || op.op == "QLinearMatMul") {
            record(report, weights, op, i, op.inputs.at(0), 1);
            record(report, weights, op, i, op.inputs.at(3), 4);
            record(report, weights, op, i, op.outputs.at(0), 6);
        }
    }
    return report;
}
} // namespace didpix::model

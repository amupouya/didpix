#include <didpix/model/inspect.hpp>
#include <didpix/tensor/size.hpp>
#include <system_error>
#include <algorithm>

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

// The signature owns the intersection. Each result owns its assumptions
// and its ordered bounds so it can safely outlive the source model.
Interface assumptions(const Signature &signature, const Symbols &values, std::stop_token stop) {
    poll(stop);
    Interface result;
    for (const auto &[key, value] : values) {
        poll(stop);
        const auto it = signature.bounds().find(key);
        if (it == signature.bounds().end() || value < it->second.min || value > it->second.max) {
            throw std::invalid_argument("Unknown or out-of-range shape assumption");
        }
    }
    result.resolved = values;
    for (const auto &[key, bound] : signature.bounds()) {
        poll(stop);
        result.bounds.emplace(key, bound);
        if (bound.min == bound.max) {
            result.resolved.emplace(key, bound.min);
        }
    }
    return result;
}

// A standalone description has no aggregate limit. A compact report does
// not retain shapes or per-port rows. The combined path emits both at once.
std::optional<size_t> storage(std::span<const Port> ports, const Symbols &symbols, Report *report,
                              std::vector<PortInfo> *rows, std::stop_token stop) {
    size_t total = 0;
    bool complete = true;
    if (rows) {
        rows->reserve(ports.size());
    }
    for (const auto &port : ports) {
        poll(stop);
        auto shape = resolve(port, symbols);
        std::optional<size_t> bytes;
        if (shape && port.dtype) {
            bytes = tensor::compact_size(*shape).bytes(*port.dtype);
            if (report) {
                add(total, *bytes);
            }
        } else if (report) {
            report->unresolved.push_back(port.name);
            complete = false;
        }
        if (rows) {
            const bool dynamic = !port.shape || std::ranges::any_of(*port.shape, [](auto &d) {
                return d.min != d.max;
            });
            rows->push_back({rows->size(), dynamic, std::move(shape), bytes});
        }
    }
    return complete ? std::optional{total} : std::nullopt;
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

void measure_graph(const Description &info, Report &report, std::stop_token stop) {
    Weights weights;
    for (const auto &w : info.weights) {
        poll(stop);
        add(report.elements, w.elements);
        if (report.weights && w.bytes) {
            add(*report.weights, *w.bytes);
        } else {
            report.weights.reset();
        }
        // The parser marks every possible scale and zero-point input, even
        // when its values are unavailable. Ordinary weights need no index.
        if (w.coefficient) {
            weights.emplace(w.name, &w);
        }
    }
    for (size_t i = 0; i < info.nodes.size(); ++i) {
        poll(stop);
        const auto &op = info.nodes[i];
        ++report.operators[{op.domain, op.op}];
        for (const auto &port : quant_ports(op)) {
            const auto &name = port.input ? op.inputs.at(*port.input) : op.outputs.at(0);
            record(report, weights, op, i, name, port.scale);
        }
    }
}

} // namespace

Interface describe(const Signature &signature, const Symbols &values, std::stop_token stop) {
    auto result = assumptions(signature, values, stop);
    storage(signature.inputs(), result.resolved, nullptr, &result.inputs, stop);
    storage(signature.outputs(), result.resolved, nullptr, &result.outputs, stop);
    return result;
}

Inspection inspect_detailed(const Graph &graph, const Symbols &values, std::stop_token stop) {
    const auto &info = graph.info();
    Inspection result{assumptions(info.signature, values, stop), {}};
    auto &[ports, report] = result;
    report.inputs = storage(info.signature.inputs(), ports.resolved, &report, &ports.inputs, stop);
    report.outputs =
        storage(info.signature.outputs(), ports.resolved, &report, &ports.outputs, stop);
    measure_graph(info, report, stop);
    return result;
}

Report inspect(const Graph &graph, const Symbols &symbols, std::stop_token stop) {
    poll(stop);
    const auto &info = graph.info();
    Report report;
    report.inputs = storage(info.signature.inputs(), symbols, &report, nullptr, stop);
    report.outputs = storage(info.signature.outputs(), symbols, &report, nullptr, stop);
    measure_graph(info, report, stop);
    return report;
}
} // namespace didpix::model

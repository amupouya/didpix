#include "graph.hpp"
#include <google/protobuf/arena.h>
#include <unordered_set>
#include <utility>
#include <system_error>

namespace didpix::model {
std::span<const QuantPort> quant_ports(const Node &node) {
    static constexpr QuantPort encode[]{{{}, 1}};
    static constexpr QuantPort decode[]{{0, 1}};
    static constexpr QuantPort product[]{{0, 1}, {3, 4}, {{}, 6}};
    if (!node.domain.empty()) {
        return {};
    }
    if (node.op == "QuantizeLinear") {
        return encode;
    }
    if (node.op == "DequantizeLinear") {
        return decode;
    }
    if (node.op == "QLinearConv" || node.op == "QLinearMatMul") {
        return product;
    }
    return {};
}

namespace {
// These sets never escape parse(). Their keys refer to the unchanged
// protobuf message. The returned graph owns its independent strings.
using Names = std::unordered_set<std::string_view>;

void charge(size_t &remaining, size_t count, const GraphLimits &limits) {
    if (limits.stop.stop_requested()) {
        throw std::system_error(std::make_error_code(std::errc::operation_canceled));
    }
    if (count > remaining) {
        throw std::length_error("Graph limit exceeded");
    }
    remaining -= count;
}

Metadata metadata(const onnx::ModelProto &model) {
    Metadata m{model.graph().name(),
               model.producer_name(),
               model.producer_version(),
               model.domain(),
               model.doc_string(),
               model.ir_version(),
               model.model_version(),
               {},
               {}};
    for (const auto &op : model.opset_import()) {
        if (op.version() <= 0 || !m.opsets.emplace(op.domain(), op.version()).second) {
            throw std::invalid_argument("Invalid opset import");
        }
    }
    for (const auto &pair : model.metadata_props()) {
        if (!m.properties.emplace(pair.key(), pair.value()).second) {
            throw std::invalid_argument("Duplicate metadata key");
        }
    }
    return m;
}

Port port(const onnx::ValueInfoProto &value) {
    const auto &type = value.type().tensor_type();
    Port p{value.name(), detail::dtype(type.elem_type()), {}};
    p.native_type = type.elem_type();
    if (type.has_shape()) {
        p.shape.emplace();
        p.shape->reserve(type.shape().dim_size());
        for (const auto &dim : type.shape().dim()) {
            if (dim.has_dim_value()) {
                if (!std::in_range<size_t>(dim.dim_value())) {
                    throw std::invalid_argument("Negative dimension");
                }
                p.shape->push_back(Dim::fixed(dim.dim_value()));
            } else {
                p.shape->push_back({0, SIZE_MAX, dim.dim_param()});
            }
        }
    }
    return p;
}

Node operation(const onnx::NodeProto &node, const Metadata &meta, Names &defined, bool &nested,
               GraphLimits &limits) {
    charge(limits.values, size_t(node.input_size()) + node.output_size(), limits);
    if (node.op_type().empty() || !meta.opsets.contains(node.domain())) {
        throw std::invalid_argument("Undeclared operation");
    }
    Node op{node.name(), node.domain(), node.op_type(), {}, {}};
    op.inputs.reserve(node.input_size());
    op.outputs.reserve(node.output_size());
    for (const auto &input : node.input()) {
        if (!input.empty() && !defined.contains(input)) {
            throw std::invalid_argument("Unresolved graph input");
        }
        op.inputs.push_back(input);
    }
    for (const auto &output : node.output()) {
        if (!output.empty() && !defined.insert(output).second) {
            throw std::invalid_argument("Repeated graph producer");
        }
        op.outputs.push_back(output);
    }
    for (const auto &a : node.attribute()) {
        if (a.name() == "axis" && a.has_i()) {
            op.axis = a.i();
        }
        if (a.has_g() || a.graphs_size() || a.has_sparse_tensor() || a.sparse_tensors_size() ||
            a.tensors_size() || (a.has_t() && a.t().data_location() == detail::Proto::EXTERNAL)) {
            nested = true;
        }
    }
    return op;
}

Description parse(const Artifact &artifact, GraphLimits limits) {
    const auto bytes = artifact.bytes();
    charge(limits.bytes, bytes.size(), limits);
    // A parse owns one short-lived protobuf arena. Only the checked graph
    // and selected coefficients survive after the source message is released.
    google::protobuf::Arena arena;
    auto &model = *google::protobuf::Arena::Create<onnx::ModelProto>(&arena);
    if (bytes.size() > INT_MAX ||
        !model.ParseFromArray(bytes.data(), static_cast<int>(bytes.size())) || !model.has_graph() ||
        model.ir_version() <= 0) {
        throw std::invalid_argument("Invalid ONNX model");
    }
    const auto &graph = model.graph();
    charge(limits.nodes, graph.node_size(), limits);
    charge(limits.values,
           size_t(graph.input_size()) + graph.output_size() + graph.initializer_size() +
               graph.sparse_initializer_size(),
           limits);
    Names defined;
    defined.reserve(size_t(graph.initializer_size()) + graph.input_size() + graph.node_size());
    std::vector<Weight> weights;
    std::vector<External> manifest;
    std::vector<std::string> issues;
    if (model.functions_size() || model.training_info_size() || graph.sparse_initializer_size()) {
        issues.push_back(
            "Local functions, training graphs or sparse weights require further inspection");
    }
    for (const auto &sparse : graph.sparse_initializer()) {
        defined.insert(sparse.values().name());
    }
    for (const auto &w : graph.initializer()) {
        if (w.name().empty() || !defined.insert(w.name()).second) {
            throw std::invalid_argument("Ambiguous weight");
        }
    }
    std::vector<Port> inputs, outputs;
    outputs.reserve(graph.output_size());
    Names input_names;
    input_names.reserve(graph.input_size());
    for (const auto &v : graph.input()) {
        if (!input_names.insert(v.name()).second) {
            throw std::invalid_argument("Repeated graph input");
        }
        // An initializer listed as input has a default and is not required.
        if (defined.insert(v.name()).second) {
            inputs.push_back(port(v));
        }
    }
    auto meta = metadata(model);
    std::vector<Node> nodes;
    nodes.reserve(graph.node_size());
    Names coefficients;
    bool nested = false;
    for (const auto &node : graph.node()) {
        nodes.push_back(operation(node, meta, defined, nested, limits));
        for (const auto &port : quant_ports(nodes.back())) {
            for (auto i : {port.scale, port.scale + 1}) {
                if (i < size_t(node.input_size()) && !node.input(int(i)).empty()) {
                    coefficients.insert(node.input(int(i)));
                }
            }
        }
    }
    // A large unrelated initializer must not exhaust the coefficient budget.
    weights.reserve(graph.initializer_size());
    size_t skip = 0;
    for (const auto &w : graph.initializer()) {
        charge(limits.values, 0, limits);
        const bool coefficient = coefficients.contains(w.name());
        auto &budget = coefficient ? limits.coefficients : skip;
        weights.push_back(detail::weight(w, manifest, budget));
        weights.back().coefficient = coefficient;
    }
    if (nested) {
        issues.push_back("Nested graph or tensor attributes require a separate weight manifest");
    }
    for (const auto &v : graph.output()) {
        if (!defined.contains(v.name())) {
            throw std::invalid_argument("Unknown graph output");
        }
        outputs.push_back(port(v));
    }
    return {std::move(meta),     Signature(std::move(inputs), std::move(outputs)),
            std::move(nodes),    std::move(weights),
            std::move(manifest), std::move(issues)};
}
} // namespace

Graph::Graph(const Artifact &artifact, GraphLimits limits)
    : info_(parse(artifact, limits)), digest_(artifact.digest()) {}
} // namespace didpix::model

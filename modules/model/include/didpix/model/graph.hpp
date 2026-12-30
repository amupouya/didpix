#pragma once
/// @file
/// @brief Offline ONNX topology, tensor declarations and initializer evidence.
#include <didpix/model/meta.hpp>
#include <didpix/model/signature.hpp>

namespace didpix::model {
struct Node {
    std::string name, domain, op;
    std::vector<std::string> inputs, outputs;
    std::optional<std::int64_t> axis = {};
};

/// A scale is followed by its optional zero point. A missing input index
/// denotes the operator's first output. Both parsing and reporting use
/// this table so the extraction budget and the reported evidence agree.
struct QuantPort {
    std::optional<std::size_t> input;
    std::size_t scale;
};

[[nodiscard]] std::span<const QuantPort> quant_ports(const Node &node);

struct Weight {
    std::string name;
    int native_type;
    tensor::Shape shape;
    std::optional<std::size_t> bytes;
    // Small quantization vectors only. Model weights stay in the artifact.
    std::vector<double> values = {};
    /// Logical count checked while decoding the initializer layout.
    std::size_t elements = 0;
    /// True even if the coefficient budget prevented reading its values.
    bool coefficient = false;
};

struct GraphLimits {
    std::size_t bytes = 1u << 28, nodes = 1u << 18, values = 1u << 20, coefficients = 4096;
    std::stop_token stop = {};
};

/// Evidence describes the main graph. Unsupported nested structures are
/// reported explicitly and cannot pass the execution compatibility gate.
struct Description {
    Metadata meta;
    Signature signature;
    std::vector<Node> nodes;
    std::vector<Weight> weights;
    std::vector<External> manifest;
    std::vector<std::string> limitations;
};

class Graph {
public:
    explicit Graph(const Artifact &artifact, GraphLimits limits = {});

    [[nodiscard]] const Description &info() const & noexcept { return info_; }

    const Description &info() const && = delete;

    [[nodiscard]] const std::string &digest() const & noexcept { return digest_; }

    const std::string &digest() const && = delete;

private:
    Description info_;
    std::string digest_;
};
} // namespace didpix::model

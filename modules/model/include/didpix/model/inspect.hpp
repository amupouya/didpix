#pragma once
/// @file
/// @brief Operator counts, quantization evidence and logical storage estimates.
#include <didpix/model/graph.hpp>

namespace didpix::model {
/// Arguments may be dynamic or external. An absent vector is not a default value.
struct Quantization {
    std::size_t node;
    std::string tensor, scale, zero;
    std::optional<std::int64_t> axis;
    std::vector<double> scales = {}, zeros = {};
};

struct Report {
    std::map<std::pair<std::string, std::string>, std::size_t> operators;
    std::vector<Quantization> quantization;
    /// Includes constants in dense initializers. This is not a trainable parameter count.
    std::size_t elements = 0;
    std::optional<std::size_t> weights = 0, inputs = 0, outputs = 0;
    std::vector<std::string> unresolved;
};

/// Compact logical payloads for all ports at the supplied dimensions.
/// Excludes intermediate activations, backend arenas and allocator overhead.
[[nodiscard]] Report inspect(const Graph &graph, const Symbols &symbols = {},
                             std::stop_token stop = {});
} // namespace didpix::model

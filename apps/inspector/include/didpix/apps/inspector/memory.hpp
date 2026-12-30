#pragma once

/// @file
/// @brief Estimate resident logical payloads under documented concurrency assumptions.

#include <didpix/model/inspect.hpp>

namespace didpix::apps::inspector {

struct Assumptions {
    /// Each worker owns a complete set of compact inputs and outputs.
    size_t workers = 1;
    bool shared_weights = true;
};

struct Memory {
    Assumptions assumptions;
    size_t initializer_elements;
    /// Known contributions only when total is unresolved.
    size_t known_bytes;
    std::optional<size_t> weights, inputs, outputs, total;
};

/// Counts dense initializers, including constants. Excludes intermediate
/// activations, workspaces, compiled kernels, alignment and allocation overhead.
[[nodiscard]] Memory memory(const model::Report &inspection, Assumptions assumptions = {});

} // namespace didpix::apps::inspector

#pragma once

/// @file
/// @brief Compare captured inputs and raw outputs separately in logical tensor order.

#include <didpix/model/bind.hpp>
#include <didpix/tensor/compare.hpp>

namespace didpix::apps::inspector {

struct Capture {
    /// Canonical names supplied by the host. Include full tensors, never sampled prefixes.
    std::span<const model::Input> inputs, outputs;
};
enum class Stage { input, output };

struct Comparison {
    std::string name;
    Stage stage;
    bool missing_actual = false, missing_reference = false;
    bool shape = false, dtype = false;
    std::optional<tensor::Difference> values = {};
};

struct Tolerances {
    tensor::Tolerance inputs = {}, outputs = {};
    bool require_dtype = true;
};

struct Parity {
    Tolerances tolerances;
    std::vector<Comparison> rows;
    std::optional<Stage> first;
    bool incomplete = false;

    [[nodiscard]] bool passed() const noexcept { return !incomplete && !first; }
};

/// Return the earliest observed difference. Missing inputs prevent attribution
/// of a downstream mismatch to the runtime. Logical byte budgets include both runs.
[[nodiscard]] Parity parity(Capture actual, Capture reference, Tolerances policy = {},
                            model::Limits limits = {});

} // namespace didpix::apps::inspector

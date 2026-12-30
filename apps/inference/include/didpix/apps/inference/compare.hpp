#pragma once

/// @file
/// @brief Compare two runs on identical frame keys, before and after suppression.

#include <didpix/apps/inference/tune.hpp>

namespace didpix::apps::inference {

enum class Boundary { input, raw, decoded, selected };
enum class State { unknown, equal, different, incompatible };

struct Comparison {
    predict::Tolerance tolerance;
    std::array<State, 4> states{};
    std::optional<predict::Difference> input, raw;
    std::optional<Boundary> first_observed;
    std::vector<size_t> decoded_changes, selected_changes;
};

/// Compare decoded rows in order. Shape mismatches are reported separately
/// from missing captures. Coordinates and scores use the numeric tolerance.
[[nodiscard]] Comparison compare(const Batch &actual, const Batch &reference,
                                 const Policy &actual_policy = {},
                                 const Policy &reference_policy = {},
                                 predict::Tolerance tolerance = {}, std::stop_token stop = {});

/// Invoke each prepared worker on the same borrowed batch before releasing it.
struct Pair {
    Batch actual, reference;
    Comparison comparison;
};

[[nodiscard]] Pair paired(const predict::Worker &actual, const predict::Worker &reference,
                          std::span<const Job> jobs, const Policy &actual_policy = {},
                          const Policy &reference_policy = {}, predict::Tolerance tolerance = {},
                          predict::Budget budget = {}, std::stop_token stop = {});

} // namespace didpix::apps::inference

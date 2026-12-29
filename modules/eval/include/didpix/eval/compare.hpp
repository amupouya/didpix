#pragma once

/// @file
/// @brief Controlled comparisons on a fixed sample roster and pinned protocol.

#include <didpix/eval/slice.hpp>

#include <string>

namespace didpix::eval {
/// Versions pin the sample data, model run (including preprocessing),
/// labels and schema. Geometry and visibility name the actual policies.
struct Versions {
    Id data, model, labels, schema;
    std::string similarity, frame, units, visibility;
};

struct Run {
    Versions versions;
    std::span<const Sample> roster;
    const Matches &matches;
};
enum class Change { model, labels };

struct Difference {
    Id sample;
    Counts before, after;
    /// Indices of false positives and false negatives in the respective runs.
    std::vector<size_t> old_errors, new_errors;
};

struct Comparison {
    Change change;
    Rates before, after;
    /// All samples with errors in either run, including equal counts where
    /// the affected objects may differ.
    std::vector<Difference> evidence;
};

/// Reject a different population, protocol or simultaneous model and label
/// changes. No object identity equivalence is inferred across model runs.
[[nodiscard]] Comparison compare(const Run &before, const Run &after, std::stop_token stop = {});
} // namespace didpix::eval

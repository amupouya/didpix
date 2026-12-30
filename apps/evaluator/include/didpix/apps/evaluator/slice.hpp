#pragma once

/// @file
/// @brief Trace scored slices to source objects and distinguish human-confirmed causes.

#include <didpix/apps/evaluator/detect.hpp>

namespace didpix::apps::evaluator {

/// A durable detection error key, including model and label provenance.
/// Extra detections use prediction IDs. Misses use reference IDs.
struct Error {
    data::Version cohort, model, labels;
    data::Ref sample;
    eval::Status status;
    eval::Id object, label;
    auto operator<=>(const Error &) const = default;
};

struct Slice {
    eval::Filter filter;
    std::vector<data::Ref> samples;
    eval::Counts counts;
    eval::Rates rates;
    /// Original event offsets, including hits. Errors carry portable IDs.
    std::vector<size_t> events;
    std::vector<Error> errors;
};

/// Match once before filtering. The size interval is half-open and uses
/// reference size on hits and predicted size for unmatched predictions.
[[nodiscard]] Slice slice(const Detection &run, eval::Filter filter = {}, data::Limits limits = {});

enum class Cause { model, annotation, unresolved };

struct Finding {
    Error error;
    Cause cause;
};

struct Causes {
    size_t model, annotation, unresolved;
};

/// Only confirmed human findings can attribute a cause. Missing decisions
/// stay unresolved. Reject duplicates and findings from another slice.
[[nodiscard]] Causes attribute(const Slice &selected, std::span<const Finding> findings,
                               data::Limits limits = {});

} // namespace didpix::apps::evaluator

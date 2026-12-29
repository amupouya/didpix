#pragma once

/// @file
/// @brief Source, scene, class and size slices over frozen match evidence.

#include <didpix/eval/match.hpp>

#include <map>

namespace didpix::eval {
struct Sample {
    Id id, scene, source;
    bool operator==(const Sample &) const = default;
};

struct Filter {
    std::optional<Id> scene = {}, source = {}, label = {};
    /// Half-open size interval in caller-declared units, such as pixel area.
    std::optional<std::pair<double, double>> size = {};
};

struct Sizes {
    std::map<Key, double> predictions, references;
};

struct Slice {
    std::vector<Id> samples;
    Counts counts;
    /// Offsets in Matches::events allow direct navigation to both identities.
    std::vector<size_t> events;
};

/// Slice after matching. A hit uses reference size. An extra uses predicted
/// size. The sample roster includes empty frames in selected scenes/sources.
/// No matches are reassigned by an object filter.
[[nodiscard]] Slice slice(const Matches &matches, std::span<const Sample> roster,
                          Filter filter = {}, const Sizes &sizes = {}, std::stop_token stop = {});
} // namespace didpix::eval

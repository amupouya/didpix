#pragma once

/// @file
/// @brief Compute explainable within-class and within-source risk percentiles.

#include <didpix/apps/review/scope.hpp>
#include <array>

namespace didpix::apps::review {

/// In order: uncertainty, disagreement and small-object risk. Higher values
/// mean higher priority. Missing evidence is distinct from a measured zero.
using Signals = std::array<std::optional<double>, 3>;

struct Evidence {
    data::Ref ref;
    Signals values;
};

struct Scoring {
    data::Id version = 1;
    std::array<double, 3> weights{.4, .4, .2};
    bool operator==(const Scoring &) const = default;
};

struct Score {
    Signals raw = {}, percentile = {};
    std::optional<double> priority = {};
};

/// Return one slot per scope member in canonical order. Excluded members do
/// not influence ranks. Ties use a midrank and a singleton receives 0.5.
/// No usable signals leaves the priority unset for seeded fallback.
[[nodiscard]] std::vector<Score> rank(const Scope &scope, std::span<const Evidence> evidence,
                                      Scoring scoring = {}, data::Limits limits = {});

} // namespace didpix::apps::review

#pragma once

/// @file
/// @brief Separate deliberate sensor and point dropout from missing or filtered observations.

#include <didpix/apps/augmentor/recipe.hpp>
#include <didpix/pipe/spatial.hpp>
#include <didpix/pipe/labels.hpp>

namespace didpix::apps::augmentor {

struct SensorDrop {
    std::optional<scene::Id> scene;
    pipe::Scope scope;
    std::vector<scene::Id> sensors;
};

/// Sample in sorted sensor order so reordering streams preserves the choice.
[[nodiscard]] SensorDrop dropout(const scene::Rig &rig, pipe::Scope scope, double probability,
                                 std::stop_token stop = {});
[[nodiscard]] std::vector<pipe::Observation>
observe(const scene::Rig &rig, std::span<const scene::Query> queries, const SensorDrop &choice,
        size_t slots = 1u << 20, std::stop_token stop = {});

struct Density {
    pipe::Scope scope;
    scene::Source source;
    scene::Counts before;
    std::vector<scene::Point> points;
    std::vector<scene::Id> retained, removed;
};

/// One sweep per call. Selection and missing flags are honored before the
/// random gate. Retained IDs are sorted for sparse annotation intersection.
[[nodiscard]] Density density(const scene::Sweep &sweep, pipe::Scope scope, double keep,
                              size_t max_points = 1u << 24, std::stop_token stop = {});
[[nodiscard]] pipe::Derived selection(const Density &result, const pipe::Label &label,
                                      pipe::Origin origin, pipe::LabelLimits limits = {});

} // namespace didpix::apps::augmentor

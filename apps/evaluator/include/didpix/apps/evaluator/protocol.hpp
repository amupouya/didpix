#pragma once

/// @file
/// @brief Pin the class vocabulary, geometry conventions and matching policy.

#include <didpix/apps/evaluator/roster.hpp>
#include <didpix/eval/overlap.hpp>

namespace didpix::apps::evaluator {

enum class Geometry { box, rotated, polygon, mask, volume, bird_eye, voxels };
enum class Units { pixels, cells, frame };
enum class Visibility { all, visible, known };

/// The host maps labels to the sorted canonical vocabulary before evaluation.
/// Use one shared physical frame for cuboids and one grid for each mask pair.
/// Visibility describes the supplied reference policy. Exclusions are explicit
/// on each reference using eval::Use, including ignored and crowd objects.
struct Protocol {
    data::Version schema;
    std::vector<eval::Id> classes;
    Geometry geometry = Geometry::box;
    eval::Protocol matching = {};
    std::optional<geo::Frame> frame = {};
    Visibility visibility = Visibility::all;
    eval::Interpolation interpolation = eval::Interpolation::all_points;
    bool operator==(const Protocol &) const = default;
    [[nodiscard]] Units units() const noexcept;
    [[nodiscard]] bool accepts(eval::Id label) const noexcept;
    void validate() const;
};

} // namespace didpix::apps::evaluator

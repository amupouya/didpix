#pragma once

/// @file
/// @brief Plan synchronized scene windows and map cuboids through calibrated source frames.

#include <didpix/scene/sync.hpp>
#include <didpix/scene/calib.hpp>
#include <didpix/predict/spatial.hpp>

namespace didpix::apps::inference {

enum class Availability { ready, missing, time_gap };

struct Observation {
    scene::Id scene;
    scene::Query query;
    scene::Match match;
    Availability state;
};

/// Query-major, in the sensor order of the rig. Distinguish out-of-tolerance
/// samples from the absence of any candidate in the requested direction.
[[nodiscard]] std::vector<Observation> spatial(const scene::Rig &rig,
                                               std::span<const scene::Query> queries,
                                               size_t limit = 1u << 20, std::stop_token stop = {});

struct Mapped {
    scene::Source source, target;
    scene::Alignment alignment;
    std::vector<predict::Volume> boxes;
};

/// Require the same query, scene, segment and calibration history. Return
/// no mapping when a sample, calibration or required motion estimate is absent.
[[nodiscard]] std::optional<Mapped>
map_boxes(predict::Matrix rows, const predict::Classes &classes, predict::Anchor anchor,
          const Observation &from, const scene::History &source, const Observation &to,
          const scene::History &target, const scene::Trajectory *motion = nullptr,
          uint64_t max_gap_ns = 0, size_t limit = 1u << 20, std::stop_token stop = {});

} // namespace didpix::apps::inference

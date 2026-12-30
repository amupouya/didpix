#pragma once

/// @file
/// @brief Follow recorded sensor and object correspondence in either direction through a scene.

#include <didpix/apps/debugger/session.hpp>
#include <didpix/pipe/spatial.hpp>

namespace didpix::apps::debugger {

enum class Kind { point, face, box, track, voxel, pixel, observation };

struct Entity {
    Kind kind;
    Id scene, sensor, sample, id;
    auto operator<=>(const Entity &) const = default;
};
enum class Phase { sync, projection, voxelization, postprocess };
enum class Status { mapped, missing, occluded, dropped, outside, unknown };

struct Link {
    Entity from;
    std::optional<Entity> to;
    Status status = Status::mapped;
    std::optional<pipe::Tick> before = {}, after = {};
    std::optional<Id> calibration = {};
    std::optional<geo::Point2> pixel = {};
};

struct Layer {
    Id stage;
    Phase phase;
    std::vector<Link> links;
};

struct Trail {
    std::vector<Layer> steps;
    std::vector<Entity> endpoints;
    bool incomplete = false;
};

/// Follow explicit many-to-many links in the supplied execution order.
/// A recorded loss terminates that path. An absent edge remains unknown.
[[nodiscard]] Trail follow(Entity start, std::span<const Layer> layers, bool reverse = false,
                           data::Limits limits = {});
/// Preserve every sparse contributor to each occupied voxel.
[[nodiscard]] Layer voxel_links(Id stage, scene::Source grid, const pipe::Representatives &points,
                                data::Limits limits = {});

} // namespace didpix::apps::debugger

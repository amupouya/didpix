#pragma once

/// @file
/// @brief Create marked calibration images and deterministic, labeled occlusions outside real
/// holdouts.

#include <didpix/apps/augmentor/image.hpp>

namespace didpix::apps::augmentor {

enum class Destination { diagnostic, training, real_holdout };

struct Target {
    data::Id id;
    geo::XYXY box;
};

struct Mark {
    Target original;
    double visibility;
};

/// The recipe is sufficient to recreate an occluder. Boxes use half-open
/// integer pixel edges. Color components are in image storage order.
struct Occlusion {
    pipe::Window window;
    std::array<std::uint8_t, 3> color;
};

struct Synthetic {
    static constexpr auto origin = ann::Origin::synthetic;
    Destination destination;
    std::optional<data::Ref> parent;
    std::optional<Occlusion> occlusion;
    std::vector<Mark> marks;
};

/// Write the RGB8 ramp into a caller-owned image and identify its four
/// asymmetric corner pixels. IDs follow row-major corner order.
[[nodiscard]] Synthetic pattern(img::Writable dest,
                                Destination destination = Destination::diagnostic);
/// Paint an opaque rectangle. Preserve the amodal targets and independently
/// measure the fraction of each in-frame box that remains visible.
[[nodiscard]] Synthetic occlude(Original input, img::Writable dest, std::span<const Target> targets,
                                Occlusion patch, Destination destination = Destination::diagnostic,
                                data::Limits limits = {});

} // namespace didpix::apps::augmentor

#pragma once

/// @file
/// @brief Apply the pixel backend's exact mapping to planar annotation evidence.

#include <didpix/img/warp.hpp>
#include <didpix/media/image.hpp>
#include <didpix/pipe/labels.hpp>

namespace didpix::apps::cleaner {

struct Correction {
    unsigned orientation = 1;
    std::optional<geo::Extent2> size = {};
    img::Sample sample = img::Sample::linear;
};

struct Corrected {
    pipe::Origin origin;
    media::Image image;
    pipe::Placement placement;
    std::vector<pipe::Derived> labels;
};

/// Move a decoded image into the operation to reuse unchanged storage.
/// Input labels use stored pixel edges. Resize follows EXIF orientation.
/// The decoded byte limit applies to each working frame. At most two are
/// live during a transform. A reflected sensor does not rename joints.
[[nodiscard]] Corrected correct(pipe::Origin origin, media::Image image,
                                std::span<const pipe::Label> labels, Correction options = {},
                                media::Limits limits = {}, pipe::LabelLimits label_limits = {});

} // namespace didpix::apps::cleaner

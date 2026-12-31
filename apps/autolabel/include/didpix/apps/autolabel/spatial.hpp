#pragma once
/// @file
/// @brief Original element IDs, physical support and per-view visibility.
#include <didpix/apps/autolabel/evidence.hpp>
#include <didpix/scene/depth.hpp>
#include <didpix/scene/volume.hpp>
#include <didpix/ann/visibility.hpp>
#include <didpix/ann/shape.hpp>
#include <map>

namespace didpix::apps::autolabel {
struct ElementGroup {
    ann::Selection selection;
    /// Aligned with selection.ids. Do not invent a single confidence for a whole cloud.
    std::vector<predict::Score> scores;
};

/// One winning prediction per original point, vertex or face. Missing IDs stay unlabelled.
[[nodiscard]] std::map<ann::ClassId, ElementGroup> group(const Ticket &, const ann::Elements &,
                                                         ann::Element,
                                                         std::span<const predict::Label>,
                                                         std::stop_token stop = {});

struct Support {
    uint64_t valid = 0, unknown = 0;

    [[nodiscard]] bool complete() const noexcept { return !unknown; }
};

/// Inspect only predicted foreground, using a fixed scratch block for depth.
[[nodiscard]] Support depth(const Ticket &, const scene::Depth &, const mask::Runs &,
                            std::stop_token stop = {});

struct VolumeSupport {
    geo::Frame frame;
    geo::Grid3 grid;
    Support support;
};

[[nodiscard]] VolumeSupport volume(const Ticket &, const scene::Volume &, const mask::Runs &,
                                   std::stop_token stop = {});
/// Never overwrite a human override with a projection.
[[nodiscard]] std::vector<ann::Display>
linked(const Ticket &, std::span<const ann::Observation>,
       std::span<const std::optional<scene::Id>> calibration);
} // namespace didpix::apps::autolabel

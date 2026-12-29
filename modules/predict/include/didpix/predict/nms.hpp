#pragma once

/// @file
/// @brief Deterministic class-aware suppression with cross-tile evidence.

#include <didpix/predict/map.hpp>

namespace didpix::predict {
struct Suppression {
    double iou = .5;
    bool class_agnostic = false;
    /// Compare only different tiles after within-tile suppression.
    bool seams_only = false;
    /// Optional containment rule for partial objects across a seam.
    std::optional<double> seam_cover = {};
    size_t max_kept = 1000, max_candidates = 1u << 20;
};

struct Merge {
    size_t kept, removed;
    double iou;
};

struct Selection {
    std::vector<size_t> kept, limited;
    std::vector<Merge> suppressed;
};

/// One source revision per call. Higher confidence wins. Ties use input
/// order. Suppress only above the threshold, retaining original indices.
[[nodiscard]] Selection nms(std::span<const Region> regions, Suppression policy = {},
                            std::stop_token stop = {});
} // namespace didpix::predict

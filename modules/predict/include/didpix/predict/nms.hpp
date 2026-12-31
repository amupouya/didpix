#pragma once

/// @file
/// @brief Deterministic class-aware suppression with cross-tile evidence.

#include <didpix/predict/map.hpp>
#include <map>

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

/// Suppress a subset without copying polygons. Excluded indices must be strictly
/// increasing and in range. Results refer to the original span. Only surviving
/// candidates need valid geometry. The input limit covers the entire span.
[[nodiscard]] Selection nms_except(std::span<const Region> regions,
                                   std::span<const size_t> excluded, Suppression policy = {},
                                   std::stop_token stop = {});

/// Refine axis-aligned winners using the unmodified rows and suppression
/// witnesses of the same NMS call. Each same-class witness at or above
/// min_iou votes once, weighted by confidence. Zero total retains the winner.
/// Output follows kept order and preserves winner provenance and confidence.
/// Retain the original selection to audit contributing row and tile identities.
[[nodiscard]] std::vector<Region> voted_boxes(std::span<const Region> regions,
                                              const Selection &selection, double min_iou,
                                              std::stop_token stop = {});

struct Cutoffs {
    /// An absent cutoff retains the recorded channel floor.
    std::optional<double> confidence = {};
    std::map<ann::ClassId, double> classes = {};
    predict::Suppression nms = {};
};

struct Filtered {
    std::vector<size_t> below;
    Selection selection;
};

/// Re-select retained rows. Cutoffs cannot recover values excluded by the original mapping.
[[nodiscard]] Filtered retune(const Classes &classes, std::span<const Region> rows,
                              const Cutoffs &policy = {}, std::stop_token stop = {});
} // namespace didpix::predict

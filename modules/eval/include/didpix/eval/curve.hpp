#pragma once

/// @file
/// @brief Precision envelopes, score cutoffs and per-class mean average precision.

#include <didpix/eval/match.hpp>

#include <map>

namespace didpix::eval {
enum class Interpolation { all_points, recall_101 };

struct Point {
    double threshold;
    Counts counts;
};

struct Curve {
    size_t references = 0;
    Metric ap;
    /// Equal scores form a single operating point. AP uses the protocol's
    /// deterministic ranking within ties before collapsing thresholds.
    std::vector<Point> points;
};

struct Summary {
    std::map<Id, Curve> classes;
    Metric map;
};

/// Use confidence zero to retain the full ranked list. Class-agnostic
/// matches cannot support per-class AP.
[[nodiscard]] Summary summarize(const Matches &matches,
                                Interpolation interpolation = Interpolation::all_points);

struct Level {
    Protocol protocol;
    Summary summary;
    Counts counts;
};

struct Grid {
    Interpolation interpolation;
    size_t samples;
    std::vector<Level> levels;
    Metric map;
};

/// Strictly increasing thresholds. Release individual matches between levels.
/// Use match() separately at a selected threshold to inspect individual errors.
[[nodiscard]] Grid evaluate(std::span<const Prediction> predictions,
                            std::span<const Truth> references, const Similarity &quality,
                            std::span<const double> thresholds, Protocol base = {},
                            Interpolation interpolation = Interpolation::all_points,
                            std::stop_token stop = {});
} // namespace didpix::eval

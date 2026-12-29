#pragma once

/// @file
/// @brief Validation-only score selection, reliability bins and selective risk.

#include <didpix/eval/curve.hpp>

namespace didpix::eval {
enum class Split { train, validation, test };

struct Costs {
    double fp, fn;
};

/// An absent cutoff means reject all, including predictions scoring one.
struct Decision {
    std::optional<double> cutoff;
    Counts counts;
    double cost;
};

/// Minimize FP and FN costs on validation. Ties favor fewer predictions.
/// Use a full score curve built before confidence filtering.
[[nodiscard]] Decision choose(const Curve &curve, Split split, Costs costs);

struct Trial {
    double confidence;
    bool correct;
};

struct Bin {
    size_t count;
    Metric confidence, accuracy;
};

struct Risk {
    double threshold, coverage, risk;
};

struct Calibration {
    std::vector<Bin> bins;
    std::vector<Risk> risk;
    Metric ece, brier;
};

/// One population per call. Bins are left-closed with 1 in the last bin.
/// Risk is the observed error fraction among retained predictions.
[[nodiscard]] Calibration calibrate(std::span<const Trial> rows, size_t bins = 10,
                                    std::stop_token stop = {});
} // namespace didpix::eval

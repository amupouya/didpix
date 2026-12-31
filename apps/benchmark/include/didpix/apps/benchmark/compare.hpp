#pragma once
/// @file Pair independent rounds by index. Only complete, equivalent work is comparable.
#include <didpix/apps/benchmark/run.hpp>

namespace didpix::apps::benchmark {
struct Requirements {
    std::vector<Axis> allowed;
    /// Optional index of an independent identical configuration in the baseline experiment.
    std::optional<size_t> control;
    std::optional<double> min_items_per_second, min_quality;
    std::optional<Tick> max_request_p95;
    std::optional<Memory> counter;
    std::optional<uint64_t> max_peak;
    bool operator==(const Requirements &) const = default;
};
enum class Verdict { descriptive, inconclusive, improved, regressed, invalid };

struct Comparison {
    std::vector<Axis> axes;
    size_t pairs = 0, missing = 0;
    /// Candidate / baseline. Interval is a paired percentile bootstrap for the time ratio.
    std::optional<double> time, throughput, mad, lower, upper, noise;
    std::vector<std::string> reasons;
    Verdict verdict = Verdict::descriptive;
};

[[nodiscard]] Comparison compare(const Experiment &a, size_t baseline, const Experiment &b,
                                 size_t candidate, const Requirements &rules = {});
} // namespace didpix::apps::benchmark

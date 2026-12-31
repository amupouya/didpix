#pragma once
/// @file Evidence is collected outside timed windows. Quality scores use higher-is-better units.
#include <didpix/tensor/compare.hpp>
#include <didpix/apps/benchmark/workload.hpp>

namespace didpix::apps::benchmark {
enum class Proof { unknown, parity, evaluation };

struct Check {
    Proof proof = Proof::unknown;
    std::string reference, metric;
    uint64_t samples = 0, elements = 0, mismatches = 0;
    double absolute = 0, relative = 0;
    bool equal_nan = false;
    std::optional<double> score;
    bool operator==(const Check &) const = default;
};

/// Reference identifies the exact output set, evaluation split and protocol.
[[nodiscard]] Check parity(std::string reference, tensor::Tolerance tolerance = {});
/// Append one output per ordered sample. For structured output, supply a flattened
/// view with the same externally verified output schema on both sides.
void check(Check &, const Sample &actual, const Sample &expected, const tensor::View &,
           const tensor::View &reference);
[[nodiscard]] Check evaluation(std::string reference, std::string metric, uint64_t samples,
                               double score);
void validate(const Check &);
} // namespace didpix::apps::benchmark

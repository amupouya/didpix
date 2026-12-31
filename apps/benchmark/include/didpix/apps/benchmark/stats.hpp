#pragma once
/// @file Statistics over completed work. Outer elapsed time includes idle and overlapping stages.
#include <didpix/apps/benchmark/memory.hpp>
#include <didpix/apps/benchmark/workload.hpp>
#include <tuple>

namespace didpix::apps::benchmark {
struct Block {
    uint32_t index = 0;
    Tick wall = 0;
    std::vector<Observation> samples;
    std::vector<Memory> memory;
    std::string issue;
    bool operator==(const Block &) const = default;
};

struct Distribution {
    size_t count = 0;
    std::optional<Tick> median, mad, p95, p99;
};

using Timing = std::tuple<Stage, Clock, Completion>;

struct Summary {
    Units offered, completed;
    uint64_t accepted = 0, rejected = 0, dropped = 0, failed = 0, cancelled = 0, late = 0;
    Tick wall = 0;
    size_t incomplete = 0;
    Distribution request, batch;
    std::map<Timing, Distribution> stages;
    std::map<size_t, size_t> batches;
};

/// Check batch boundaries, timings and delivery without sorting any latency samples.
/// Returns false for a valid partial or failed round. Corrupt evidence raises an error.
[[nodiscard]] bool complete(const Block &, const Layout &, size_t workers);

/// Nearest rank with at least ten expected samples above each reported tail.
[[nodiscard]] Distribution distribution(std::vector<Tick> values);
[[nodiscard]] std::optional<double> per_second(uint64_t units, Tick elapsed);
[[nodiscard]] Summary summarize(const Workload &, std::span<const Block>);
} // namespace didpix::apps::benchmark

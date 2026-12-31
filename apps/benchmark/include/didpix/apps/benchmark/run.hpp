#pragma once
/// @file A worker is prepared once per lane. Its callable owns any state needed until teardown.
#include <didpix/apps/benchmark/check.hpp>
#include <didpix/apps/benchmark/plan.hpp>
#include <didpix/apps/benchmark/stats.hpp>

namespace didpix::apps::benchmark {
enum class Phase { first, warmup, steady };
using Now = std::function<Tick()>;

struct Call {
    std::span<const Sample> rows;
    size_t first;
    Phase phase;
    std::stop_token stop;
    const Now &now;
    Tick start;
    Trace &trace;
    std::vector<Receipt> &receipts;
};

struct Worker {
    std::function<void(Call)> invoke;
    bool fresh = false;
    /// Optional host-measured setup components. Absent for a borrowed session.
    std::optional<Tick> read = {}, construct = {};
};

using Factory = std::function<Worker(size_t configuration, size_t lane)>;

struct Startup {
    Tick setup = 0;
    bool fresh = false;
    std::optional<Tick> read, construct, first;
    std::vector<Tick> warmups;
    bool operator==(const Startup &) const = default;
};

struct Run {
    Spec spec;
    std::string excluded, issue;
    std::vector<Startup> startup;
    std::vector<Block> blocks;
    Check evidence;
    /// Releasing the pool only destroys resources owned by the worker closures.
    std::optional<Tick> teardown;
    bool operator==(const Run &) const = default;
};

struct Experiment {
    Workload workload;
    Protocol protocol;
    std::vector<Run> runs;
    bool operator==(const Experiment &) const = default;
};

struct Hooks {
    Now now;
    std::stop_token stop;
    /// Called after the wall timer stops. The sink may stream completed blocks.
    std::function<void(Trial, const Block &)> progress;
    /// Start a host monitor and return its finalizer. Times relative to block start.
    std::function<std::function<std::vector<Memory>(Tick)>(Trial)> monitor;
};

/// Setup and warmup run serially. Only steady work uses concurrent lanes.
/// Use a separate single-block plan and fresh factory for independent cold trials.
[[nodiscard]] Experiment run(Plan, const Factory &, Hooks hooks = {});
} // namespace didpix::apps::benchmark

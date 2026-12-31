#pragma once
/// @file Reproducible conditions for one measurement. Use opaque IDs rather than source paths.
#include <cstdint>
#include <map>
#include <string>
#include <vector>

namespace didpix::apps::benchmark {
enum class Scope { model, pipeline, end_to_end };
enum class Placement { host, resident };
enum class Cache { unknown, cold, reused };
enum class Axis {
    model,
    build,
    hardware,
    runtime,
    device,
    precision,
    threads,
    workers,
    batch,
    placement
};

/// Device is the configured backend (for example cuda:0+cpu). Operator placement
/// is separate evidence and cannot be inferred from that identifier.
struct Spec {
    std::string model, build, hardware, runtime, device, precision;
    std::map<std::string, std::string> sidecars;
    std::string preprocessing, postprocessing, placement_evidence;
    Scope scope = Scope::model;
    Placement placement = Placement::host;
    Cache cache = Cache::unknown;
    uint32_t threads = 1, workers = 1, batch = 1;
    bool profiling = false;
    bool operator==(const Spec &) const = default;
};

void validate(const Spec &spec);
/// Report every changed axis. Different scopes or processing contracts cannot be paired.
[[nodiscard]] std::vector<Axis> changes(const Spec &a, const Spec &b);
[[nodiscard]] std::string name(Axis axis);
} // namespace didpix::apps::benchmark

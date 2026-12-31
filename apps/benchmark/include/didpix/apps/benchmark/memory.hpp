#pragma once
/// @file Host-provided memory counters, in bytes. No implicit polling or device synchronization.
#include <didpix/apps/benchmark/trace.hpp>

namespace didpix::apps::benchmark {
enum class Counter { process_rss, live, reserved, device_used };

struct Memory {
    Counter kind;
    std::string source;
    /// Zero identifies an exact high-water counter. Polling requires a positive period.
    Tick period;
    uint64_t baseline, peak;
    Tick first, last;
    uint64_t readings;
    [[nodiscard]] uint64_t growth() const;
    bool operator==(const Memory &) const = default;
};

/// Start a fresh interval for every block. Timestamps are offsets from its start.
[[nodiscard]] Memory baseline(Counter kind, std::string source, Tick period, uint64_t bytes,
                              Tick at = 0);
void observe(Memory &, Tick at, uint64_t bytes);
[[nodiscard]] bool comparable(const Memory &, const Memory &);
void validate(const Memory &);
} // namespace didpix::apps::benchmark

#pragma once
/// @file Pairing policy, explicit exclusions and preflight limits.
#include <didpix/apps/benchmark/spec.hpp>
#include <didpix/apps/benchmark/workload.hpp>
#include <functional>
#include <memory>

namespace didpix::apps::benchmark {
struct Protocol {
    uint32_t warmups = 2, blocks = 10;
    size_t max_samples = 1u << 20, max_workers = 32;
    uint64_t seed = 0;
    bool operator==(const Protocol &) const = default;
};

struct Case {
    Spec spec;
    std::string excluded;
    std::shared_ptr<const Layout> layout;
};

struct Trial {
    size_t index;
    uint32_t block;
    bool operator==(const Trial &) const = default;
};

struct Plan {
    Workload workload;
    Protocol protocol;
    std::vector<Case> cases;
    std::vector<Trial> order;
};

/// Return an exclusion reason for an unsupported shape, device or tail. No session is created.
using Support = std::function<std::string(const Spec &, const Layout &)>;
/// Duplicate a configuration explicitly to obtain an independently prepared A/A control.
[[nodiscard]] Plan plan(Workload workload, std::span<const Spec> cases, Protocol protocol = {},
                        const Support &support = {});
} // namespace didpix::apps::benchmark

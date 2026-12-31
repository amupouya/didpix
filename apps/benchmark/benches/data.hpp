#pragma once
#include "check.hpp"
#include "../tests/fixture.hpp"
#include <didpix/apps/benchmark/saved.hpp>
namespace bm = didpix::apps::benchmark;

namespace {
[[maybe_unused]] bm::Workload inputs(size_t n) {
    bm::Workload w{"generated", true, 17, {}};
    w.samples.reserve(n);
    for (size_t i = 0; i < n; ++i) {
        w.samples.push_back({i + 1, 1, {3, 224, 224}, {1, 1}});
    }
    return w;
}

[[maybe_unused]] bm::Experiment evidence(size_t n) {
    bm::Experiment x{inputs(n), {.blocks = 10}, {}};
    for (bm::Tick t : {100, 120, 101}) {
        auto &r = x.runs.emplace_back();
        r.spec = bm::test::spec();
        r.spec.batch = n;
        r.evidence = bm::evaluation("split", "accuracy", n, .9);
        for (uint32_t i = 0; i < 10; ++i) {
            r.blocks.push_back({i, t, {{0, n, 0, 0, t, {}, {}}}, {}, {}});
        }
    }
    return x;
}
} // namespace

#include "check.hpp"
#include <fstream>
#include <cstdlib>
#include "../tests/fixture.hpp"
#include <didpix/apps/autolabel/filter.hpp>

namespace didpix::apps::autolabel {
namespace {
void RetuneRetained(benchmark::State &state) {
    auto s = test::spec();
    s.retention = Retention::rows;
    Profile p(s, *test::schema());
    const auto n = size_t(state.range(0));
    std::vector<predict::Region> rows;
    for (size_t i = 0; i < n; ++i) {
        rows.push_back({{3, 2}, 0, i, {7, i % 2 ? .75 : .25, 0}, {0, 0, 1, 1}});
    }
    bench::measure(state, n, [&] {
        auto out = select(p, rows, 1, {{.confidence = .5}});
        return out.rows.below.size() == (n + 1) / 2 &&
               out.rows.selection.suppressed.size() == n / 2 - 1;
    });
}

// Same prepared atlas and independent OpenCV survivors as the predict.nms benchmark.
void RetuneCoco(benchmark::State &state) {
    std::ifstream input(std::getenv("DIDPIX_BENCH_NMS"));
    size_t n = 0, k = 0;
    if (!(input >> n >> k) || !k || k > n || n > (1u << 20)) {
        state.SkipWithError("Invalid NMS fixture");
        return;
    }
    std::vector<predict::Region> rows(n);
    for (size_t i = 0; i < n; ++i) {
        auto &r = rows[i];
        r.origin = {3, 2};
        r.row = i;
        r.score = {7, 0, 0};
        auto &b = r.bounds;
        input >> b.x1 >> b.y1 >> b.x2 >> b.y2 >> r.score.value;
    }
    std::vector<size_t> expected(k);
    for (auto &id : expected) {
        input >> id;
    }
    if (!input) {
        state.SkipWithError("Incomplete NMS fixture");
        return;
    }
    auto s = test::spec();
    s.retention = Retention::rows;
    s.limits.candidates = n;
    s.channels = {{7}};
    Profile profile(s, *test::schema());
    Filter filter{{.nms = {.class_agnostic = true, .max_kept = n}}};
    bench::measure(state, n, [&] {
        auto result = select(profile, rows, 1, filter);
        return result.rows.selection.kept == expected &&
               result.rows.selection.suppressed.size() == n - k;
    });
}

[[maybe_unused]] const auto coco = std::getenv("DIDPIX_BENCH_NMS")
                                       ? benchmark::RegisterBenchmark("RetuneCoco", RetuneCoco)
                                       : nullptr;

BENCHMARK(RetuneRetained)->Arg(36335);
} // namespace
} // namespace didpix::apps::autolabel

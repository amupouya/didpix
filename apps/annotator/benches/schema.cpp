#include "check.hpp"
#include <didpix/apps/annotator/schema.hpp>

namespace didpix::apps::annotator {
namespace {
void PredictMergeImpact(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    ann::Schema from(1, {{1, "car"}, {2, "bus"}, {3, "tree"}}),
        to(2, {{1, "vehicle", {"car"}}, {3, "tree"}});
    ann::ClassMap merge{2, 1};
    std::vector<Assignment> rows;
    for (unsigned i = 0; i < n; ++i) {
        rows.push_back({{}, 1, 2 + i % 2, i % 5});
    }
    bench::measure(state, n, [&] {
        auto r = impact(from, to, {&merge, 1}, rows);
        return r.remap.size() == n / 2 && r.affected.size() == n / 2;
    });
}

BENCHMARK(PredictMergeImpact)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::apps::annotator

#include "check.hpp"
#include <didpix/data/split.hpp>

namespace didpix::data {
namespace {
void AuditDisjointVideos(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    Partition parts[]{{0}, {1}};
    Relation hard[]{Relation::video};
    std::vector<Assignment> rows;
    std::vector<Membership> facts;
    for (unsigned i = 0; i < n; ++i) {
        Ref key{{7, i}, 2};
        rows.push_back({key, 0, (i / 16) % 2});
        facts.push_back({{Relation::video, 0, i / 16}, key, i + 1});
    }
    bench::measure(state, n, [&] {
        Split plan(rows, facts, nullptr, {parts, hard});
        return plan.report().valid();
    });
}

BENCHMARK(AuditDisjointVideos)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::data

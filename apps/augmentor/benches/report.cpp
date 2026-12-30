#include "check.hpp"
#include <didpix/apps/augmentor/report.hpp>

namespace didpix::apps::augmentor {
namespace {
void AggregateSurvival(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    Assessment a{{{{1, 7}, 3}, 100, 100, img::Format::gray}, {5, 1}, {44}, 1, 2, {}, {8, 4}};
    a.rows.push_back({{{7, 3}, {12, 1}, 2, 1, 7, {}},
                      {40, geo::Point2{90, 10}},
                      {12, 7, ann::Action::drop, ann::Reason::visibility},
                      8,
                      false,
                      .2,
                      8});
    std::vector<Assessment> runs;
    for (unsigned i = 1; i <= n; ++i) {
        a.seed.seed = i;
        a.rows[0].decision.action = i % 2 ? ann::Action::keep : ann::Action::drop;
        runs.push_back(a);
    }
    bench::measure(state, n, [&] {
        auto r = report(runs);
        return r.classes.at(7).survival() == .5 && r.seeds.size() == n;
    });
}

BENCHMARK(AggregateSurvival)->Arg(1024)->Arg(16384);
} // namespace
} // namespace didpix::apps::augmentor

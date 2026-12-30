#include "check.hpp"
#include <didpix/apps/review/resume.hpp>

namespace didpix::apps::review {
namespace {
void ResumeReviewQueue(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<Sample> samples;
    for (unsigned i = 1; i <= n; ++i) {
        samples.push_back({{{1, i}, 1}, 5, 4, Partition::train, true});
    }
    Scope scope({1, 7}, samples);
    auto q = choose(scope, {8, 12, {n, 0}});
    bench::measure(state, n, [&] {
        auto pos = cursor(q);
        for (unsigned i = 0; i < n; ++i) {
            if (!pos.next) {
                return false;
            }
            pos = advance(q, pos, *pos.next);
        }
        return !pos.next;
    });
}

BENCHMARK(ResumeReviewQueue)->Arg(1024)->Arg(16384);
} // namespace
} // namespace didpix::apps::review

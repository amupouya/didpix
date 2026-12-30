#include "check.hpp"
#include <didpix/apps/review/passes.hpp>

namespace didpix::apps::review {
namespace {
void ResolveIndependentOpinions(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    ann::Opinion votes[]{{{7, 2}, 1, 1, 3, 11}, {{7, 2}, 2, 2, 4, 12}, {{7, 2}, 3, 3, 3, 13}};
    bench::measure(state, n, [&] {
        for (unsigned i = 0; i < n; ++i) {
            benchmark::ClobberMemory();
            Passes p({{1, 1}, 2}, {5, 1}, votes, ann::Opinion{{7, 2}, 4, 4, 4, 14});
            if (!p.disputed()) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(ResolveIndependentOpinions)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::apps::review

#include "check.hpp"
#include <didpix/apps/autolabel/profile.hpp>

namespace didpix::apps::autolabel {
namespace {
void ReuseMapping(benchmark::State &state) {
    Profile profile(
        {Route::saved, Task::classify, 1, 2, 3, "model", "cpu", "RGB", "NC", {{7, .25}}},
        ann::Schema(1, {{7, "cat"}}));
    const auto n = size_t(state.range(0));
    bench::measure(state, n, [&] {
        size_t count = 0;
        for (size_t i = 0; i < n; ++i) {
            count += profile.classes().resolve(0, (i % 2) * .5).has_value();
        }
        return count == n / 2;
    });
}

BENCHMARK(ReuseMapping)->Arg(10000)->Arg(1000000);
} // namespace
} // namespace didpix::apps::autolabel

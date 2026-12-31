#include "check.hpp"
#include "../tests/fixture.hpp"

namespace didpix::apps::autolabel {
namespace {
void RetainEvidence(benchmark::State &state) {
    auto t = test::ticket();
    const auto n = size_t(state.range(0));
    bench::measure(state, n, [&] {
        size_t bytes = 0;
        for (size_t i = 0; i < n; ++i) {
            bytes += test::item(t, i).bytes();
        }
        return bytes >= n * sizeof(Evidence);
    });
}

BENCHMARK(RetainEvidence)->Arg(100000);
} // namespace
} // namespace didpix::apps::autolabel

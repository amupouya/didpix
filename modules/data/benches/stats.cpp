#include "check.hpp"
#include <didpix/data/stats.hpp>

namespace didpix::data {
namespace {
void HistogramBatches(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    Scale scale{{1, 0}, 0, {1, 2, 4, 6}};
    std::vector<Measure> values;
    for (unsigned i = 0; i < n; ++i) {
        values.push_back({double(i % 4 + 1)});
    }
    bench::measure(state, n, [&] {
        Histogram out(scale);
        out.add(values);
        return out.mean() == 2.5 && out.bins()[0] == n / 4 && out.bins()[1] == n / 2;
    });
}

BENCHMARK(HistogramBatches)->Arg(65536)->Arg(1048576);
} // namespace
} // namespace didpix::data

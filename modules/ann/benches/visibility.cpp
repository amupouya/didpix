#include "check.hpp"
#include <didpix/ann/visibility.hpp>

namespace didpix::ann {
namespace {
void ResolveProjectedVisibility(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    Evidence seen{scene::Sight::visible, 9};
    std::vector<Observation> rows;
    for (unsigned i = 0; i < n; ++i) {
        rows.push_back({{{i, 5}, 2, 1, 7, 0}, 0, {}, seen});
    }
    bench::measure(state, n, [&] {
        for (auto &row : rows) {
            if (resolve(row, 9).source != VisibilitySource::projection) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(ResolveProjectedVisibility)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::ann

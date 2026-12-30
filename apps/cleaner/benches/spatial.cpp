#include "check.hpp"
#include <didpix/apps/cleaner/spatial.hpp>

namespace didpix::apps::cleaner {
namespace {
void DetectIsolatedReturns(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<scene::Point> cloud;
    for (unsigned i = 0; i < n; ++i) {
        cloud.push_back({{double(i), 0, 0}, {{}, i}});
    }
    bench::measure(state, n, [&] {
        auto r = points(cloud, .25);
        return r.size() == n && r.back().fault == Fault::isolated;
    });
}

BENCHMARK(DetectIsolatedReturns)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::apps::cleaner

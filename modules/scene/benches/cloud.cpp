#include "check.hpp"
#include <didpix/scene/cloud.hpp>

namespace didpix::scene {
namespace {
void ScanPoints(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<geo::Point3> points(n, {1, 2, 3});
    Attributes attributes({7, 8, 2}, n, {});
    std::array sweeps{Sweep{points, attributes, geo::Pose({1}, {3})}};
    bench::measure(state, n, [&] {
        size_t seen = 0;
        auto counts = scan(sweeps, nullptr, [&](auto block) { seen += block.size(); });
        return seen == n && counts.kept == n;
    });
}

BENCHMARK(ScanPoints)->Arg(64)->Arg(4096);
} // namespace
} // namespace didpix::scene

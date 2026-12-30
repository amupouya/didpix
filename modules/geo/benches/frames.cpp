#include "check.hpp"
#include <didpix/geo/frames.hpp>

namespace didpix::geo {
namespace {
void BuildOrthonormalFrames(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    bench::measure(state, n, [&] {
        for (unsigned i = 0; i < n; ++i) {
            benchmark::ClobberMemory();
            auto r = basis({0, 1, 0}, {-1, 0, 0}, {0, 0, 1});
            if (norm(r.x_axis() - Vec3{0, 1, 0}) > 1e-14) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(BuildOrthonormalFrames)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::geo

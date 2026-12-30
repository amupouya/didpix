#include "check.hpp"
#include <didpix/eval/depth.hpp>

namespace didpix::eval {
namespace {
void DepthResiduals(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<scene::Reading> p(n, {5, true, 5, {}}), r(n, {4, true, 4, {}});
    bench::measure(state, n, [&] {
        auto d = depth(p, r);
        return d.coverage.value == 1 && d.mae_m.value == 1;
    });
}

BENCHMARK(DepthResiduals)->Arg(65536)->Arg(1048576);
} // namespace
} // namespace didpix::eval

#include "check.hpp"
#include <didpix/geo/polys.hpp>

namespace didpix::geo {
namespace {
void EncloseCloud(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    Ring p{{0, 0}, {8, 0}, {8, 4}, {0, 4}};
    for (unsigned i = 4; i < n; ++i) {
        p.push_back({double(i % 8), double(i % 4)});
    }
    bench::measure(state, n, [&] {
        auto q = minimum_rectangle(p);
        return q && signed_area(*q) * signed_area(*q) == 1024;
    });
}

BENCHMARK(EncloseCloud)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::geo

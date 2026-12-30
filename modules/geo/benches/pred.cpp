#include "check.hpp"
#include <didpix/geo/pred.hpp>

namespace didpix::geo {
namespace {
void NearCollinearSigns(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    Point2 b{134217728, 134217727}, c{134217729, 134217728};
    bench::measure(state, n, [&] {
        for (unsigned i = 0; i < n; ++i) {
            benchmark::ClobberMemory();
            if (orientation({}, b, c) != 1) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(NearCollinearSigns)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::geo

#include "check.hpp"
#include <didpix/pipe/trace.hpp>

namespace didpix::pipe {
namespace {
void TraceFirstMovement(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    Trace trace;
    Element object{{3, 4}, 10};
    trace.record({1, {1, 2}, 0, {}, {{3, 4}}, {{object, Change::unchanged}}});
    trace.record({2, {1, 2}, 0, {{1, 0}}, {{3, 4}}, {{object, Change::moved}}});
    bench::measure(state, n, [&] {
        for (unsigned i = 0; i < n; ++i) {
            benchmark::ClobberMemory();
            auto r = trace.earliest(object);
            if (r.incomplete || r.outputs.size() != 1 || r.outputs.front() != Wire{2, 0}) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(TraceFirstMovement)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::pipe

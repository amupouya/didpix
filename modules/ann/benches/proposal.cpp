#include "check.hpp"
#include <didpix/ann/proposal.hpp>

namespace didpix::ann {
namespace {
void DeferSuggestions(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    Context context{2, 3, 4, 5, 6, 7, 8, 9, ObjectKey{11, 12}};
    Proposal p({1, 42, context, .85, "mask:v1"});
    Resolution action{Disposition::deferred, 1, 1, "inspect"};
    bench::measure(state, n, [&] {
        for (unsigned i = 0; i < n; ++i) {
            benchmark::ClobberMemory();
            auto result = p.decide(context, action);
            if (result.state() != Disposition::deferred || p.state() != Disposition::suggested) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(DeferSuggestions)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::ann

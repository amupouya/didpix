#include "check.hpp"
#include <didpix/apps/review/decision.hpp>

namespace didpix::apps::review {
namespace {
void RecordCorrections(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    data::Ref ref{{1, 4}, 1};
    data::Id id = 4;
    Finding finding{id, {1, 7}, ref, {4, 2}, {6, 3}, Issue::category, Box{{6, 3}, 5, {0, 0, 2, 2}}};
    ann::ReviewEvent event{
        {6, 3}, 1, 2, ann::Role::reviewer, 3, ann::Verdict::correct, "wrong class", "", {}, id, {}};
    Correction result{{1, 8}, {ref.key, 2}, {4, 3}, Box{{6, 4}, 9, {0, 0, 2, 2}}};
    bench::measure(state, n, [&] {
        for (unsigned i = 0; i < n; ++i) {
            benchmark::ClobberMemory();
            Decision d(finding, event, result);
            if (!d.result() || d.finding().sample != ref) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(RecordCorrections)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::apps::review

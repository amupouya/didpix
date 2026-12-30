#include "check.hpp"
#include <didpix/pipe/plan.hpp>

namespace didpix::pipe {
namespace {
void PlanImageStage(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    const Type gray{Kind::image, "HW", "u8"};
    const Layout frame{{120, 100}, 1}, cropped{{120, 30}, 1};
    Graph graph({1,
                 {{0, "source", gray}},
                 {{1, {9, 1}, {{0, gray}}, {{0, gray}}}},
                 {{{{}, 0}, 1, 0}},
                 {{0, "crop", {1, 0}}}});
    std::array<Id, 1> ids{0};
    std::vector<Descriptor> stages{{1, {9, 1}, {cropped}}};
    bench::measure(state, n, [&] {
        for (unsigned i = 0; i < n; ++i) {
            benchmark::ClobberMemory();
            Plan prepared(graph, {frame}, stages, ids);
            if (prepared.buffer({0, 0}).last == 0) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(PlanImageStage)->Arg(256)->Arg(4096);
} // namespace
} // namespace didpix::pipe

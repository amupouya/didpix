#include "check.hpp"
#include <didpix/pipe/graph.hpp>

namespace didpix::pipe {
namespace {
void SelectStageChain(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    Type t{Kind::image, "HW", "u8"};
    Recipe r{1, {{0, "input", t}}, {}, {}, {{0, "final", {n, 0}}}};
    for (unsigned i = 1; i <= n; ++i) {
        r.nodes.push_back({i, {1, 2}, {{0, t}}, {{0, t}}});
        r.edges.push_back({i == 1 ? Wire{{}, 0} : Wire{i - 1, 0}, i, 0});
    }
    Graph graph(std::move(r));
    std::array<Id, 1> outputs{0};
    bench::measure(state, n, [&] {
        auto r = graph.select(outputs);
        return r.nodes.size() == n && r.sources.size() == 1;
    });
}

BENCHMARK(SelectStageChain)->Arg(256)->Arg(4096);
} // namespace
} // namespace didpix::pipe

#include "check.hpp"
#include <didpix/data/lineage.hpp>

namespace didpix::data {
namespace {
void TraceDerivedFrames(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<Node> nodes;
    std::vector<Edge> edges;
    Ref root{{1, 0}, 0};
    nodes.push_back({root, Origin::original});
    for (unsigned i = 1; i <= n; ++i) {
        Ref child{{1, i}, 1};
        nodes.push_back({child, Origin::derived, Version{2, 1}});
        edges.push_back({child, root, i, 0});
    }
    Lineage graph(nodes, edges);
    bench::measure(state, n, [&] {
        for (unsigned i = 1; i <= n; ++i) {
            auto trace = graph.trace({{1, i}, 1});
            if (trace.roots.size() != 1 || trace.roots[0] != root) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(TraceDerivedFrames)->Arg(1024)->Arg(16384);
} // namespace
} // namespace didpix::data

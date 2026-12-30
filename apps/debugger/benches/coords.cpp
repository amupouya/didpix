#include "check.hpp"
#include <didpix/apps/debugger/coords.hpp>

namespace didpix::apps::debugger {
namespace {
void ComposeCropPath(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    Capture c(Session({}, {{5, {{1, 2}, 1}}}));
    c.record({1, {}, 0, {{{}, 5}}, {}, {}, pipe::crop_map({8, 6}, {4, 3}, 2, 1)});
    std::vector<Hop> hops{{{1}}};
    for (unsigned i = 2; i <= n; ++i) {
        c.record({i, {}, 0, {{i - 1, 0}}});
        hops.push_back({{i}, true});
    }
    Timeline t(std::move(c));
    bench::measure(state, n, [&] {
        auto p = coordinates(t, 5, {8, 6}, hops);
        return p && p->backward({0, 0}) == geo::Point2{2, 1};
    });
}

BENCHMARK(ComposeCropPath)->Arg(256)->Arg(4096);
} // namespace
} // namespace didpix::apps::debugger

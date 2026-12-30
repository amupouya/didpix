#include "check.hpp"
#include <didpix/apps/debugger/case.hpp>

namespace didpix::apps::debugger {
namespace {
void IsolateFirstHalf(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    pipe::Type t{pipe::Kind::scalar, "", "u8"};
    pipe::Layout byte{{}, 1};
    pipe::Recipe recipe{9, {{3, "raw", t}}, {}, {}, {{0, "output", {n, 7}}}};
    std::vector<pipe::Descriptor> desc;
    pipe::RunKey key{9, 3, 5, 0, false, 7, "cpu", 0, {{3, 5, 2, {}, t}}, {}};
    std::vector<pipe::Resolved> choices;
    pipe::Wire prev{{}, 3};
    for (unsigned i = 1; i <= n; ++i) {
        recipe.nodes.push_back({i, {1, 2}, {{5, t}}, {{7, t}}});
        recipe.edges.push_back({prev, i, 5});
        prev = {i, 7};
        desc.push_back({i, {1, 2}, {byte}});
        key.stages.push_back({i, {1, 2}, 1, {}});
        choices.push_back({i, false, {}});
    }
    pipe::Plan plan(pipe::Graph(std::move(recipe)), {byte}, std::move(desc), std::array<Id, 1>{0});
    Session s({{1, 9}, {2, 1}, 7}, {{3, {{1, 5}, 2}}});
    Record record(s, pipe::Recording(key, std::move(choices)));
    bench::measure(state, n, [&] {
        auto c = isolate(plan, record, {n / 2, 7});
        return c.plan.steps().size() == n / 2 && c.inputs.size() == 1;
    });
}

BENCHMARK(IsolateFirstHalf)->Arg(256)->Arg(4096);
} // namespace
} // namespace didpix::apps::debugger

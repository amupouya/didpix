#include "check.hpp"
#include <didpix/model/compat.hpp>
#include <algorithm>

namespace didpix::model {
namespace {
void MatchNamedConventions(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<Port> supplied;
    for (unsigned i = 0; i < n; ++i) {
        supplied.push_back({"lidar" + std::to_string(i),
                            tensor::DType::f32,
                            std::vector<Dim>{{}, Dim::fixed(3)},
                            "PF",
                            "m",
                            {"x", "y", "z"},
                            {},
                            "world"});
    }
    const Signature signature(supplied, {{"out", {}, {}}});
    std::ranges::reverse(supplied);
    supplied.front().unit = "mm";
    bench::measure(state, n, [&] {
        const auto issues = conventions(signature, supplied);
        return issues.size() == 1 && issues[0].issue == Issue::unit &&
               issues[0].subject == supplied.front().name;
    });
}

BENCHMARK(MatchNamedConventions)->Arg(1024)->Arg(65536);
} // namespace
} // namespace didpix::model

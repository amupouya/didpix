#include "check.hpp"
#include <didpix/apps/converter/mapping.hpp>

namespace didpix::apps::converter {
namespace {
void MapObjects(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    Mapping mapping({1, 3}, {91, 0});
    std::vector<Label> rows;
    for (unsigned i = 0; i < n; ++i) {
        rows.push_back({{i, 1}, {0}});
    }
    bench::measure(state, n, [&] {
        auto links = mapping.bind({{4, 5}, 6}, {2, 1}, rows);
        return links.findings.empty() && links.rows.size() == n && links.rows.back().index == 1;
    });
}

BENCHMARK(MapObjects)->Arg(64)->Arg(4096);
} // namespace
} // namespace didpix::apps::converter

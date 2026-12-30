#include "check.hpp"
#include <didpix/fmt/ids.hpp>

namespace didpix::fmt {
namespace {
void ResolveWireIds(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    const Scope key{"bench", 0, 1, Entity::object};
    Ids ids({{key, uint64_t(7), 1}});
    std::vector<WireId> keys(n, uint64_t(7));
    bench::measure(state, n, [&] {
        auto rows = ids.resolve(key, keys);
        return rows.size() == n && rows.back() == 1;
    });
}

BENCHMARK(ResolveWireIds)->Arg(64)->Arg(4096);
} // namespace
} // namespace didpix::fmt

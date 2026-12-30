#include "check.hpp"
#include <didpix/ann/schema.hpp>

namespace didpix::ann {
namespace {
void PlanSchemaChanges(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    Schema a(1, {{1, "auto"}, {2, "van"}, {3, "truck"}, {4, "old"}, {5, "plane"}});
    Schema b(2, {{1, "car", {"auto"}}, {6, "light"}, {7, "heavy"}, {8, "plane"}}, {1, 2});
    const ClassMap links[]{{4, {}}, {3, 7}, {2, 1}, {3, 6}};
    bench::measure(state, n, [&] {
        for (unsigned i = 0; i < n; ++i) {
            benchmark::ClobberMemory();
            auto p = preview(a, b, links, 9, 0);
            if (p.changes.size() != 6) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(PlanSchemaChanges)->Arg(256)->Arg(4096);
} // namespace
} // namespace didpix::ann

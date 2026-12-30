#include "check.hpp"
#include <didpix/apps/annotator/labels.hpp>

namespace didpix::apps::annotator {
namespace {
void ResolveFavoriteAliases(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    ann::Schema schema(9, {{4, "shoe", {"boot"}}, {3, "pair"}}, {1, 2});
    std::string_view names[]{"boot", "pair"};
    bench::measure(state, n, [&] {
        for (unsigned i = 0; i < n; ++i) {
            benchmark::ClobberMemory();
            if (favorite(schema, names, 1) != 4) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(ResolveFavoriteAliases)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::apps::annotator

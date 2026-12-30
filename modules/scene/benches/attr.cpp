#include "check.hpp"
#include <didpix/scene/attr.hpp>

namespace didpix::scene {
namespace {
void ResolveStablePointIds(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<Id> ids;
    for (unsigned i = 0; i < n; ++i) {
        ids.push_back(i + 17);
    }
    Attributes attrs({8, 9, 10}, n, {}, ids);
    bench::measure(state, n, [&] {
        for (unsigned i = 0; i < n; ++i) {
            if (attrs.ref(i).index != i + 17) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(ResolveStablePointIds)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::scene

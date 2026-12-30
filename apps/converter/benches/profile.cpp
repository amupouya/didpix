#include "check.hpp"
#include <didpix/apps/converter/profile.hpp>
#include <didpix/fmt/coco.hpp>
#include <didpix/fmt/yolo.hpp>
#include <didpix/fmt/kitti.hpp>

namespace didpix::apps::converter {
namespace {
void ResolveConversionRoutes(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    auto catalog = profiles();
    auto source = fmt::coco::profile(fmt::coco::Task::instances).key;
    auto target = fmt::yolo::profile(fmt::yolo::Task::detect).key;
    bench::measure(state, n, [&] {
        for (unsigned i = 0; i < n; ++i) {
            benchmark::ClobberMemory();
            if (route(catalog, source, target) != Route::coco_to_yolo) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(ResolveConversionRoutes)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::apps::converter

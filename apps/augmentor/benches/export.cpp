#include "check.hpp"
#include <didpix/apps/augmentor/export.hpp>

namespace didpix::apps::augmentor {
namespace {
void ExportChosenWindows(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    Source src{{}, 20, 10, img::Format::rgb};
    Recipe recipe({}, {{3, {{Crop{10, 7}}}}});
    std::vector<Replay> runs;
    for (unsigned i = 0; i < n; ++i) {
        runs.emplace_back(Sample(recipe, src, {i}), src);
    }
    bench::measure(state, n, [&] {
        for (const auto &run : runs) {
            auto code = export_code(run);
            if (!code.unsupported.empty() || code.python.empty()) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(ExportChosenWindows)->Arg(1024)->Arg(16384);
} // namespace
} // namespace didpix::apps::augmentor

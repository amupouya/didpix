#include "check.hpp"
#include <didpix/apps/probe/export.hpp>

namespace didpix::apps::probe {
namespace {
void GenerateOpenCvRecipes(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    Inference r;
    r.plausible = 1;
    r.ranked.push_back({{Axes::chw, 11, 9, 3, 1},
                        tensor::DType::f32,
                        geometry({21, 17}, {11, 9}, Mode::stretch),
                        img::Sample::linear,
                        {{0, 1, 2}, {1, 1, 1}, {}, {}, 0}});
    bench::measure(state, n, [&] {
        for (unsigned i = 0; i < n; ++i) {
            benchmark::ClobberMemory();
            if (generate(r, Backend::opencv).code.find("INTER_LINEAR") == std::string::npos) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(GenerateOpenCvRecipes)->Arg(1024)->Arg(16384);
} // namespace
} // namespace didpix::apps::probe

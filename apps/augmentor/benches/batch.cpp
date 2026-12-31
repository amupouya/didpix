#include "check.hpp"
#include <didpix/apps/augmentor/batch.hpp>

namespace didpix::apps::augmentor {
namespace {
template <bool retain>
void SeededCrops(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<std::byte> bytes(256 * 256);
    img::View image({bytes, img::DType::u8, tensor::Layout({256, 256})}, img::Format::gray);
    std::vector<Input> inputs;
    for (unsigned i = 1; i <= n / 2; ++i) {
        inputs.push_back({{{{1, i}, 1}, image}});
    }
    Seed seeds[]{{8, 1, 7}, {8, 2, 7}};
    Recipe r({}, {{1, {{Crop{224, 224}}}}});
    ann::Schema schema(1, {{1, "car"}});
    ann::Policy policy(1, schema, {});
    bench::measure(state, n, [&] {
        if constexpr (retain) {
            auto page = collect(r, inputs, seeds, 1, policy, size_t(n) * 224 * 224);
            return page.size() == n && page.back().image().cols() == 224 &&
                   page.back().assessment.seed == seeds[1];
        }
        size_t count = 0;
        batch(r, inputs, seeds, 1, policy, [&](const Variation &v) {
            if (v.image.pixels.cols() == 224 && v.assessment.seed == seeds[v.index % 2]) {
                ++count;
            }
        });
        return count == n;
    });
}

void StreamSeededCrops(benchmark::State &state) {
    SeededCrops<false>(state);
}

void CollectSeededCrops(benchmark::State &state) {
    SeededCrops<true>(state);
}

BENCHMARK(CollectSeededCrops)->Arg(256)->Arg(1024);
BENCHMARK(StreamSeededCrops)->Arg(256)->Arg(4096);
} // namespace
} // namespace didpix::apps::augmentor

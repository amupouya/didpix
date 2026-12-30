#include "check.hpp"
#include <didpix/apps/inference/tiles.hpp>
#include "../../../tests/inference/detector.hpp"

namespace didpix::apps::inference {
namespace {
void TiledDetector(benchmark::State &state) {
    const auto side = static_cast<uint32_t>(state.range(0));
    const size_t count = side * side / 4;
    const auto backend = model::onnx_cpu();
    if (!backend) {
        state.SkipWithError("Missing CPU runtime");
        return;
    }
    didpix::test::Detector detector(*backend);
    std::vector<uint8_t> pixels(size_t(side) * side * 3, 128);
    img::View image{
        {std::as_bytes(std::span(pixels)), img::DType::u8, tensor::Layout({side, side, 3})},
        img::Format::rgb};
    bench::measure(state, count, [&] {
        auto first = detector.session.history().inferences;
        const auto result = tiled(detector.worker, {5, 3, 7}, image, {2, 2, 0, 0, count},
                                  {.confidence = .75}, {.items = 64});
        return result.windows.size() == count && result.regions.size() == count &&
               result.decision.below.size() == count && result.regions.back().score.value == .5 &&
               result.regions.back().tile == count && result.batches.size() == count / 64 &&
               detector.session.history().inferences == first + count / 64;
    });
}

BENCHMARK(TiledDetector)->Arg(128)->Arg(512)->UseRealTime();
} // namespace
} // namespace didpix::apps::inference

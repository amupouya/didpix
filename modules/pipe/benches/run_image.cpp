#include "check.hpp"
#include <didpix/pipe/run.hpp>

namespace didpix::pipe {
namespace {
void ReplayCrop(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    const Type gray{Kind::image, "HW", "u8"};
    const Layout frame{{120, 100}, 1}, cropped{{120, 30}, 1};
    Graph graph({1,
                 {{0, "source", gray}},
                 {{1, {9, 1}, {{0, gray}}, {{0, gray}}}},
                 {{{{}, 0}, 1, 0}},
                 {{0, "crop", {1, 0}}}});
    Plan plan(std::move(graph), {frame}, {{1, {9, 1}, {cropped}}}, std::array<Id, 1>{0});
    Runner runner(std::move(plan), {{1,
                                     {9, 1},
                                     3,
                                     image_kernel(img::Format::gray, tensor::DType::u8, Crop{41, 0},
                                                  {}, Plane::color, 0)}});
    const RunKey key{1,
                     99,
                     5,
                     0,
                     false,
                     7,
                     "cpu",
                     0,
                     {{0, 5, 6, {120, 100}, gray}},
                     {{1, {9, 1}, 3, {{3, DrawKind::crop}}}}};
    const Recording recording(
        key, {{1, false, {{scope(key, 1, 3), CropChoice{Window{0, 0, 30, 120}, 1, false}}}}});
    std::vector<std::byte> bytes(12000);
    bytes[29] = std::byte{91};
    const std::array feeds{Feed{0, {5, 6}, frame, bytes}};
    bench::measure(state, n, [&] {
        for (unsigned i = 0; i < n; ++i) {
            benchmark::ClobberMemory();
            auto result = runner.run(feeds, key, recording, ReplayMode::exact);
            auto crop = result.outputs.front().bytes();
            if (crop.size() != 3600 || crop[29] != std::byte{91}) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(ReplayCrop)->Arg(256)->Arg(4096);
} // namespace
} // namespace didpix::pipe

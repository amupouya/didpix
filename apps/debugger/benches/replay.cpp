#include "check.hpp"
#include <didpix/apps/debugger/replay.hpp>

namespace didpix::apps::debugger {
namespace {
void ReplayRecordedCrop(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    pipe::Type gray{pipe::Kind::image, "HW", "u8", "pixels", 7};
    pipe::Layout frame{{n, n}, 1}, cropped{{n, n / 2}, 1};
    pipe::Graph graph({1,
                       {{0, "raw", gray}},
                       {{1, {9, 1}, {{0, gray}}, {{0, gray}}}},
                       {{{{}, 0}, 1, 0}},
                       {{0, "crop", {1, 0}}}});
    pipe::Plan plan(std::move(graph), {frame}, {{1, {9, 1}, {cropped}}}, std::array<Id, 1>{0});
    pipe::Runner runner(std::move(plan),
                        {{1,
                          {9, 1},
                          3,
                          pipe::image_kernel(img::Format::gray, tensor::DType::u8, pipe::Crop{0, 0},
                                             {}, pipe::Plane::color, 0)}});
    pipe::RunKey key{1,
                     99,
                     5,
                     0,
                     false,
                     7,
                     "cpu",
                     0,
                     {{0, 5, 6, {n, n}, gray}},
                     {{1, {9, 1}, 3, {{3, pipe::DrawKind::crop}}}}};
    Session session({{3, 1}, {1, 1}, 7}, {{0, {{1, 5}, 6}}});
    Record record(
        session,
        pipe::Recording(key, {{1,
                               false,
                               {{pipe::scope(key, 1, 3),
                                 pipe::CropChoice{pipe::Window{1, 0, n / 2, n}, 1, false}}}}}));
    std::vector<std::uint8_t> raw(n * n);
    for (size_t i = 0; i < raw.size(); ++i) {
        raw[i] = i % 256;
    }
    std::array feeds{pipe::Feed{0, {5, 6}, frame, std::as_bytes(std::span(raw))}};

    bench::measure(state, n * n / 2, [&] {
        auto r = replay(record, session, runner, feeds, pipe::ReplayMode::exact);
        return r.outputs[0].bytes().size() == n * n / 2 && r.outputs[0].bytes()[0] == std::byte{1};
    });
}

BENCHMARK(ReplayRecordedCrop)->Arg(512)->Arg(2048);
} // namespace
} // namespace didpix::apps::debugger

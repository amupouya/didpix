#include <didpix/apps/debugger/replay.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::debugger {

TEST(Replay, ExecuteRecordedCropOnRealProviderAndRefuseChangedPins) {
    pipe::Type gray{pipe::Kind::image, "HW", "u8", "pixels", 7};
    pipe::Layout frame{{2, 4}, 1}, cropped{{2, 2}, 1};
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
                     {{0, 5, 6, {2, 4}, gray}},
                     {{1, {9, 1}, 3, {{3, pipe::DrawKind::crop}}}}};
    Session session({{3, 1}, {1, 1}, 7}, {{0, {{1, 5}, 6}}});
    Record record(session, pipe::Recording(
                               key, {{1,
                                      false,
                                      {{pipe::scope(key, 1, 3),
                                        pipe::CropChoice{pipe::Window{1, 0, 2, 2}, 1, false}}}}}));
    std::uint8_t raw[]{1, 2, 3, 4, 5, 6, 7, 8};
    std::array feeds{pipe::Feed{0, {5, 6}, frame, std::as_bytes(std::span(raw))}};
    auto r = replay(record, session, runner, feeds, pipe::ReplayMode::exact,
                    {.mode = pipe::TraceMode::all, .capture_bytes = 4});
    EXPECT_EQ(r.outputs[0].bytes()[0], std::byte{2});
    EXPECT_EQ(r.timeline.image(0)->row(1)[1], std::byte{7});
    EXPECT_EQ(r.timeline.context(0).frame, 7u);
    auto pins = session.pins();
    pins.policy = 8;
    Session relaxed(pins, {{0, {{1, 5}, 6}}});
    EXPECT_THROW((void)replay(record, relaxed, runner, feeds), std::invalid_argument);
    auto alternative = replay(record, relaxed, runner, feeds, pipe::ReplayMode::policy);
    EXPECT_EQ(alternative.outputs[0].bytes()[2], std::byte{6});
    pins.model = data::Version{1, 2};
    EXPECT_THROW((void)replay(record, Session(pins, {{0, {{1, 5}, 6}}}), runner, feeds,
                              pipe::ReplayMode::policy),
                 std::invalid_argument);
}

TEST(Replay, RefuseRecordingFromAnotherSource) {
    pipe::RunKey key{1, 99, 5, 0, false, 7, "cpu", 0, {{0, 5, 6, {2, 4}, {pipe::Kind::image}}}, {}};
    Session s({{1, 1}, {2, 1}, 7}, {{0, {{1, 5}, 9}}});
    EXPECT_THROW((void)Record(s, pipe::Recording(key, {})), std::invalid_argument);
}

} // namespace didpix::apps::debugger

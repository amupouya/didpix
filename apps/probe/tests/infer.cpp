#include <didpix/apps/probe/infer.hpp>
#include <stdexcept>
#include <didpix/apps/probe/target.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::probe {

TEST(Infer, DistinguishSixSpatialAndChannelCombinations) {
    auto input = target(Pattern::mixed, 47, 29);
    img::View src(input.read(), img::Format::rgb);
    for (auto mode : {Mode::stretch, Mode::center, Mode::letterbox}) {
        auto resized = render(src, {23, 21}, mode);
        img::View frame(resized.read(), img::Format::rgb);
        for (int first : {0, 2}) {
            tensor::Tensor packed(tensor::DType::f32, {1, 3, 21, 23}, 10000);
            img::Channel order[]{{first, .01f, -1}, {1, .02f, 3}, {2 - first, .1f, 0}};
            img::prepare({&frame, 1}, packed.write(), img::Axes::chw, order);
            auto result = infer(src, {packed.read(), Site::input});
            ASSERT_NE(result.unique(), nullptr);
            EXPECT_EQ(result.unique()->geometry.mode, mode);
            EXPECT_EQ(result.unique()->transform.order[0], first);
            EXPECT_NEAR(result.unique()->transform.scale[1], .02, 1e-6);
            EXPECT_EQ(result.unique()->layout.axes, Axes::nchw);
        }
    }
}

TEST(Infer, GrayRequestsColorAndSquareResizeNeedsDifferentAspect) {
    auto gray = target(Pattern::intensity, 19, 13);
    auto result = infer({gray.read(), img::Format::rgb}, {gray.read(), Site::input});
    EXPECT_EQ(result.next, Next::color);
    EXPECT_FALSE(result.unique());
    auto color = target(Pattern::mixed, 17, 17);
    auto same = infer({color.read(), img::Format::rgb}, {color.read(), Site::input});
    EXPECT_EQ(same.next, Next::aspect);
    EXPECT_GT(same.plausible, 1u);
    EXPECT_THROW((void)infer({color.read(), img::Format::rgb}, {color.read(), Site::input}, 1),
                 std::out_of_range);
}

TEST(Infer, OutOfFamilyEvidenceDoesNotForceBestGuess) {
    auto src = target(Pattern::mixed, 17, 17);
    auto noise = target(Pattern::geometry, 13, 11);
    auto result = infer({src.read(), img::Format::rgb}, {noise.read(), Site::input});
    EXPECT_EQ(result.plausible, 0u);
    EXPECT_FALSE(result.unique());
}

TEST(Infer, UnscaledViewsKeepEveryEquivalentHypothesisWithoutScratch) {
    auto input = target(Pattern::mixed, 19, 13);
    img::View rgb(input.read(), img::Format::rgb);
    auto result = infer(rgb, {input.read(), Site::input}, 0, {.bytes = 0});
    EXPECT_EQ(result.plausible, 6u);
    EXPECT_EQ(result.next, Next::aspect);
    EXPECT_EQ(result.ranked.size(), 36u);
    std::stop_source cancelled;
    cancelled.request_stop();
    EXPECT_THROW((void)infer(rgb, {input.read(), Site::input}, 0, {.stop = cancelled.get_token()}),
                 std::runtime_error);
}

TEST(Infer, SinglePlaneAndMissingColorInformation) {
    auto source = target(Pattern::mixed, 16, 8);
    tensor::Tensor plane(tensor::DType::u8, {8, 16}, 128);
    img::View rgb(source.read(), img::Format::rgb);
    auto result = infer(rgb, {plane.read(), Site::input});
    EXPECT_EQ(result.next, Next::color);
    EXPECT_FALSE(result.unique());
    EXPECT_THROW((void)infer(rgb, {plane.read(), Site::input}, 1), std::out_of_range);
}
} // namespace didpix::apps::probe

#include <didpix/apps/playground/output.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::playground {

TEST(Output, ReplayFullOriginalAfterApproximatePreview) {
    std::uint8_t raw[]{0, 0, 1, 2};
    img::View image({std::as_bytes(std::span(raw)), img::DType::u8, tensor::Layout({1, 4})},
                    img::Format::gray);
    Original o{{{1, 2}, 5}, image};
    Preview p(Recipe({5, 1}, {{4, Effect{pipe::Equalize{}}}}), o, {2, 0, 2, 1}, true);
    ASSERT_TRUE(p.region().approximate);
    auto full = output(p, o);
    EXPECT_TRUE(full.recipe().same(p.recipe()));
    EXPECT_EQ(full.spec().width, 4);
    EXPECT_EQ(full.image().row(0)[2], std::byte{128});
    EXPECT_EQ(full.image().row(0)[3], std::byte{255});
    EXPECT_EQ(raw[2], 1);
    EXPECT_THROW((void)output(p, o, 3), std::length_error);
    ++o.ref.key.dataset;
    EXPECT_THROW((void)output(p, o), std::invalid_argument);
}

TEST(Output, RejectRewrappedFullPreviewAndChangedInputBehindResize) {
    std::array<std::byte, 4> b{};
    img::View image({b, img::DType::u8, tensor::Layout({2, 2})}, img::Format::gray);
    Preview p(Recipe({}, {{1, Warp{pipe::Resize{}, 2, 2}}}), {{}, image}, {0, 0, 2, 2});
    EXPECT_THROW((void)output(p, {{}, img::View(p.view(), img::Format::gray)}),
                 std::invalid_argument);
    EXPECT_THROW((void)output(p, {{}, image.roi(0, 0, 1, 1)}), std::invalid_argument);
    std::stop_source stop;
    stop.request_stop();
    EXPECT_THROW((void)output(p, {{}, image}, 1024, stop.get_token()), data::Cancelled);
}

} // namespace didpix::apps::playground

#include <didpix/apps/playground/preview.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::playground {

TEST(Preview, LocalHaloIncludesNeighborAndFitsTileBudget) {
    std::array<std::byte, 81> b{};
    b[4 * 9 + 2] = std::byte{255};
    img::View image({b, img::DType::u8, tensor::Layout({9, 9})}, img::Format::gray);
    Recipe r({1, 1}, {{4, Effect{pipe::Blur{3}}}});
    Preview p(r, {{}, image}, {3, 3, 3, 3}, false, 25);
    EXPECT_EQ(p.region().support, (pipe::Rect{2, 2, 5, 5}));
    EXPECT_EQ(img::View(p.view(), img::Format::gray).row(1)[0], std::byte{32});
    EXPECT_THROW((void)Preview(r, {{}, image}, {3, 3, 3, 3}, false, 24), std::length_error);
}

TEST(Preview, GlobalEffectsAndWarpKeepDistinctSupportRules) {
    std::array<std::byte, 25> b{};
    img::View image({b, img::DType::u8, tensor::Layout({5, 5})}, img::Format::gray);
    Recipe r({1, 1}, {{4, Effect{pipe::Equalize{}}}});
    Preview exact(r, {{}, image}, {1, 1, 2, 2});
    EXPECT_EQ(exact.region().support.width, 5u);
    EXPECT_TRUE(Preview(r, {{}, image}, {1, 1, 2, 2}, true).region().approximate);
    auto warp = r.adjust(4, Warp{pipe::Resize{}, 8, 8});
    Preview warped(warp, {{}, image}, {5, 5, 2, 2}, true);
    EXPECT_FALSE(warped.region().approximate);
    EXPECT_EQ(warped.region().support.width, 8u);
    EXPECT_THROW((void)Preview(r, {{}, image}, {5, 5, 2, 2}), std::invalid_argument);
}

} // namespace didpix::apps::playground

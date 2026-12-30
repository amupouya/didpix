#include <didpix/apps/augmentor/synthetic.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::augmentor {

TEST(Synthetic, FourKnownBoundaryMarkersAndHoldoutProtection) {
    std::array<std::byte, 192> b{};
    img::Writable dest({b, img::DType::u8, tensor::Layout({8, 8, 3})}, img::Format::rgb);
    EXPECT_THROW((void)pattern(dest, Destination::real_holdout), std::invalid_argument);
    EXPECT_EQ(b[2], std::byte{0});
    auto r = pattern(dest);
    EXPECT_EQ(r.origin, ann::Origin::synthetic);
    EXPECT_EQ(b[2], std::byte{32});
    EXPECT_EQ(b.back(), std::byte{224});
    EXPECT_EQ(r.marks.back().original.box, (geo::XYXY{7, 7, 8, 8}));
}

TEST(Synthetic, OpaquePatchTracksFullPartialAndUnaffectedTargets) {
    std::array<std::byte, 8> input{}, pixels{};
    Original o{{{1, 2}, 1},
               img::View({input, img::DType::u8, tensor::Layout({2, 4})}, img::Format::gray)};
    img::Writable dest({pixels, img::DType::u8, tensor::Layout({2, 4})}, img::Format::gray);
    Target targets[]{{5, {0, 0, 2, 2}}, {6, {1, 0, 3, 2}}, {7, {2, 0, 4, 2}}};
    Occlusion patch{{0, 0, 2, 2}, {99}};
    auto result = occlude(o, dest, targets, patch);
    EXPECT_EQ(result.marks[0].visibility, 0);
    EXPECT_EQ(result.marks[1].visibility, .5);
    EXPECT_EQ(result.marks[2].visibility, 1);
    EXPECT_EQ(pixels[5], std::byte{99});
    EXPECT_EQ(pixels[6], std::byte{0});
    EXPECT_EQ(input[5], std::byte{0});
    EXPECT_EQ(result.parent, o.ref);
    EXPECT_THROW((void)occlude(o, dest, targets, patch, Destination::real_holdout),
                 std::invalid_argument);
    patch.window.x = 3;
    EXPECT_THROW((void)occlude(o, dest, targets, patch), std::invalid_argument);
}

} // namespace didpix::apps::augmentor

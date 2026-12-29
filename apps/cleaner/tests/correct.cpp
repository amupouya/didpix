#include <didpix/apps/cleaner/correct.hpp>
#include <gtest/gtest.h>
#include <array>

namespace didpix::apps::cleaner {

namespace {

media::Image sample() {
    media::Image image{{3, 2, img::Format::gray, img::DType::u8}, {img::DType::u8, {2, 3}, 6}};
    unsigned char i = 0;
    for (auto &b : image.pixels.write().flat()) {
        b = std::byte(++i);
    }
    return image;
}

} // namespace

TEST(Correct, RotateThenDoubleBothAxes) {
    ann::Attachment shape{7, {4, 3}, 2, {9}, geo::XYXY{0, 0, 2, 1}};
    pipe::Label label{{9, 1}, shape, 3};
    auto x = correct({9, 1}, sample(), {&label, 1}, {6, geo::Extent2{4, 6}, img::Sample::nearest});
    EXPECT_EQ(x.image.view().row(0)[0], std::byte{4});
    EXPECT_EQ(x.image.view().row(0)[3], std::byte{1});
    EXPECT_EQ(x.image.view().row(5)[0], std::byte{6});
    ASSERT_EQ(x.labels.size(), 1u);
    EXPECT_EQ(std::get<geo::XYXY>(x.labels[0].geometry.value()), (geo::XYXY{2, 0, 4, 4}));
    EXPECT_EQ(x.labels[0].evidence.witness.shape, 7u);
    EXPECT_EQ(x.placement.loss, pipe::Loss::resample);
}

TEST(Correct, AllExifCornersAndRejection) {
    std::array<int, 8> first{1, 3, 6, 4, 1, 4, 6, 3};
    for (unsigned i = 1; i <= 8; ++i) {
        auto x = correct({}, sample(), {}, {i});
        EXPECT_EQ(std::to_integer<int>(x.image.view().row(0).front()), first[i - 1]);
        EXPECT_EQ(x.placement.loss, pipe::Loss::none);
    }
    ann::Attachment shape{7, {4, 3}, 2, {9}, geo::XYXY{0, 0, 2, 1}};
    pipe::Label label{{9, 1}, shape, 3};
    EXPECT_THROW((void)correct({9, 2}, sample(), {&label, 1}), std::invalid_argument);
    EXPECT_THROW((void)correct({}, sample(), {}, {0}), std::invalid_argument);
    EXPECT_THROW((void)correct({}, sample(), {}, {1, geo::Extent2{4, 4}}, {.decoded = 8}),
                 std::length_error);
}

} // namespace didpix::apps::cleaner

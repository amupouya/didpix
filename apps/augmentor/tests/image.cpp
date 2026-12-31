#include <didpix/apps/augmentor/image.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::augmentor {

TEST(Image, WarpAndPhotometryUseOriginalPixelsEveryTime) {
    std::uint8_t raw[]{1, 2, 3, 4, 5, 6};
    Original input{
        {{1, 5}, 2},
        img::View({std::as_bytes(std::span(raw)), img::DType::u8, tensor::Layout({2, 3})},
                  img::Format::gray)};
    Recipe r({}, {{9, {{Crop{2, 2, pipe::Window{1, 0, 2, 2}}}}},
                  {8, {{Warp{pipe::Reflect{true, false}, 2, 2}}}},
                  {7, {{Uniform{Parameter::threshold, 2, 2}}}}});
    auto src = input.source();
    Replay replay(Sample(r, src, {1}), src);
    Workspace w(8);
    auto image = w.render(replay, input);
    EXPECT_EQ(image.pixels.row(0)[0], std::byte{255});
    EXPECT_EQ(image.pixels.row(0)[1], std::byte{0});
    EXPECT_EQ(image.maps.size(), 2u);
    EXPECT_TRUE(image.maps.back().horizontal);
    auto ptr = image.pixels.bytes().data();
    EXPECT_EQ(w.render(replay, input).pixels.bytes().data(), ptr);
    EXPECT_EQ(raw[2], 3);
    Workspace small(7);
    EXPECT_THROW((void)small.render(replay, input), std::length_error);
}

TEST(Image, IdentityBorrowsAndRejectsChangedRevision) {
    std::array<std::byte, 4> pixels{};
    Original o{{}, img::View({pixels, img::DType::u8, tensor::Layout({2, 2})}, img::Format::gray)};
    auto src = o.source();
    Replay replay(Sample(Recipe({}, {}), src, {3}), src);
    Workspace w(0);
    EXPECT_EQ(w.render(replay, o).pixels.bytes().data(), pixels.data());
    img::Writable alias({pixels, img::DType::u8, tensor::Layout({2, 2})}, img::Format::gray);
    EXPECT_THROW((void)w.render_into(replay, o, alias), std::invalid_argument);
    std::array<std::byte, 5> dest{};
    img::Writable wrong({dest, img::DType::u8, tensor::Layout({1, 4})}, img::Format::gray);
    EXPECT_THROW((void)w.render_into(replay, o, wrong), std::invalid_argument);
    dest[2] = std::byte{99};
    img::Writable out({dest, img::DType::u8, tensor::Layout({2, 2}, {3, 1})}, img::Format::gray);
    EXPECT_EQ(w.render_into(replay, o, out).pixels.bytes().data(), dest.data());
    EXPECT_EQ(dest[2], std::byte{99});
    ++o.ref.revision;
    EXPECT_THROW((void)w.render(replay, o), std::invalid_argument);
}

} // namespace didpix::apps::augmentor

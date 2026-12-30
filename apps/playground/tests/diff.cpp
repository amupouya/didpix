#include <didpix/apps/playground/diff.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::playground {

TEST(Diff, LocalEqualizationDiffersFromFullReplay) {
    std::uint8_t input[]{0, 0, 1, 2};
    img::View v({std::as_bytes(std::span(input)), img::DType::u8, tensor::Layout({1, 4})},
                img::Format::gray);
    Original o{{{1, 1}, 2}, v};
    Recipe r({1, 1}, {{9, Effect{pipe::Equalize{}}}});
    Preview local(r, o, {2, 0, 2, 1}, true);
    auto d = diff(local, o);
    EXPECT_EQ(d.pixels, (std::vector<double>{128, 0}));
    EXPECT_EQ(d.mean, 64);
    EXPECT_EQ(d.changed, 1u);
    EXPECT_EQ(diff(local, o, 128).changed, 0u);
    EXPECT_EQ(diff(Preview(r, o, {2, 0, 2, 1}), o).peak, 0);
    ++o.ref.revision;
    EXPECT_THROW((void)diff(local, o), std::invalid_argument);
}

TEST(Diff, PlanarChannelsAndBoundedOutput) {
    std::array<std::byte, 18> b{};
    b[9] = std::byte{99};
    Original o{{}, img::View({b, img::DType::u8, tensor::Layout({2, 3, 3})}, img::Format::rgb)};
    Recipe r({1, 2}, {{3, pipe::Packing{img::Axes::chw, {{2}, {0, 2}, {1}}}}});
    Preview p(r, o, {0, 1, 2, 1});
    EXPECT_EQ(diff(p, o).pixels, (std::vector<double>{0, 0}));
    EXPECT_THROW((void)diff(p, o, 0, 128, {.output = 1}), std::length_error);
}

TEST(Diff, MultiStageHaloAndStridedFloatPixels) {
    std::array<float, 9 * 8> raw{};
    raw[2 * 9 + 2] = 1;
    Original o{
        {},
        img::View({std::as_bytes(std::span(raw)), img::DType::f32, tensor::Layout({8, 8}, {9, 1})},
                  img::Format::gray)};
    Recipe r({}, {{1, Effect{pipe::Blur{3}}}, {2, Effect{pipe::Sharpen{3}}}});
    Preview p(r, o, {3, 3, 2, 2});
    EXPECT_EQ(p.region().support, (pipe::Rect{1, 1, 6, 6}));
    EXPECT_EQ(diff(p, o, 1e-6).changed, 0u);
}

TEST(Diff, SixteenBitPreviewPreservesLowBitsAndTheFullUnsignedRange) {
    std::array<uint16_t, 6> samples{0, 1, 255, 256, 32768, 65535};
    Original o{
        {},
        img::View({std::as_bytes(std::span(samples)), img::DType::u16, tensor::Layout({2, 3})},
                  img::Format::gray)};
    Recipe recipe({1, 1}, {{1, Warp{pipe::Reflect{true, false}, 3, 2}}});
    Preview p(recipe, o, {0, 0, 2, 2});
    EXPECT_EQ(diff(p, o).pixels, (std::vector<double>{0, 0, 0, 0}));
    Recipe bad({1, 2}, {{1, Effect{pipe::Color{}, img::Format::lab}}});
    EXPECT_THROW((void)Plan(bad, {3, 2, img::Format::rgb, img::DType::u16}), std::invalid_argument);
}
} // namespace didpix::apps::playground

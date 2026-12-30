#include <didpix/apps/probe/profile.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::probe {

TEST(Profile, ArchivePinsSourceReferenceAndTolerance) {
    std::array<uint8_t, 2> x{0, 255};
    std::array<float, 2> y{-1, 1};
    tensor::View source(std::as_bytes(std::span(x)), tensor::DType::u8, tensor::Layout({2}));
    Capture c{{std::as_bytes(std::span(y)), tensor::DType::f32, tensor::Layout({2})}, Site::input};
    auto bytes = freeze(source, c, 9, {.absolute = .01});
    x[1] = 0;
    y[1] = 0;
    auto p = restore(bytes);
    EXPECT_EQ(p.source().flat()[1], std::byte{255});
    EXPECT_EQ(tensor::stats(p.reference()).maximum, 1);
    EXPECT_EQ(p.revision(), 9u);
    EXPECT_DOUBLE_EQ(p.tolerance().absolute, .01);
    EXPECT_THROW((void)restore(bytes, {.decoded = 4}), std::length_error);
    EXPECT_THROW((void)freeze(source, c, 0), std::invalid_argument);
    EXPECT_THROW((void)freeze(source, c, 9, {.relative = -1}), std::invalid_argument);
}

TEST(Profile, BfloatBitsAndNonfiniteBaseline) {
    uint16_t bits[]{0x3f80, 0x4000};
    tensor::View v(std::as_bytes(std::span(bits)), tensor::DType::bf16, tensor::Layout({2}));
    auto p = restore(freeze(v, {v, Site::input}, 1));
    EXPECT_EQ(p.reference().dtype(), tensor::DType::bf16);
    EXPECT_EQ(tensor::stats(p.reference()).mean, 1.5);
    bits[0] = 0x7f80;
    EXPECT_THROW((void)freeze(v, {v, Site::input}, 1), std::invalid_argument);
}

TEST(Profile, UnknownArchiveRevisionIsRejected) {
    std::array<uint64_t, 4> meta{2, 1, 0, 0};
    std::array<double, 2> rules{};
    std::array fields{media::field("pixelprobe", meta), media::field("tolerance", rules)};
    auto bad = media::encode_npz(fields);
    EXPECT_THROW((void)restore(bad), media::Unsupported);
    meta[0] = 1;
    auto incomplete = media::encode_npz(fields);
    EXPECT_THROW((void)restore(incomplete), media::Corrupt);
}
} // namespace didpix::apps::probe

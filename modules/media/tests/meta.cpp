#include <didpix/media/meta.hpp>
#include <gtest/gtest.h>

namespace didpix::media {

namespace {

using namespace std::literals;

io::Reader reader(std::string_view s) {
    return io::Reader(std::as_bytes(std::span(s)));
}

} // namespace

TEST(Meta, BothByteOrdersAndMalformedOffsets) {
    EXPECT_EQ(orientation(reader("II*\0\x08\0\0\0\1\0\x12\1\3\0\1\0\0\0\6\0\0\0"sv)), 6u);
    EXPECT_EQ(orientation(reader("MM\0*\0\0\0\x08\0\1\1\x12\0\3\0\0\0\1\0\x08\0\0"sv)), 8u);
    EXPECT_THROW((void)orientation(reader("II*\0\xff\xff\xff\xff"sv)), Corrupt);
}

TEST(Meta, IndexSkipsPixelsAndRetainsRawColorBytes) {
    auto src = reader("\xff\xd8\xff\xe2\0\x12"
                      "ICC_PROFILE\0\1\1xy\xff\xda"sv);
    auto m = metadata(src);
    ASSERT_EQ(m.segments.size(), 1u);
    EXPECT_EQ(m.segments[0].tag, Tag::icc);
    EXPECT_EQ(payload(src, m.segments[0]).size(), 4u);
    EXPECT_FALSE(m.orientation);
    EXPECT_EQ(src.tell(), 0u);
    EXPECT_THROW((void)metadata(src, {.header = 12}), std::length_error);
}

TEST(Meta, SharedImageRetainsOffsetsAndRejectsLateCancellation) {
    std::stop_source stop;
    EncodedImage image(reader("\xff\xd8\xff\xe2\0\x12"
                              "ICC_PROFILE\0\1\1xy\xff\xda"sv),
                       {.stop = stop.get_token()});
    auto info = metadata(image);
    ASSERT_EQ(info.segments.size(), 1u);
    EXPECT_EQ(info.segments[0].tag, Tag::icc);
    EXPECT_EQ(info.segments[0].offset, 18u);
    stop.request_stop();
    EXPECT_THROW((void)metadata(image), std::system_error);
}
} // namespace didpix::media

#include <didpix/media/probe.hpp>
#include <gtest/gtest.h>

namespace didpix::media {

TEST(Probe, BoundedSignatureAtCurrentPosition) {
    using namespace std::literals;
    auto bytes = std::as_bytes(std::span("XX\x89PNG\r\n\x1a\n"sv));
    io::Reader reader(bytes);
    reader.seek(2);
    EXPECT_EQ(probe(reader), Format::png);
    EXPECT_EQ(probe(reader, {.header = 7}), Format::unknown);
    EXPECT_EQ(reader.tell(), 2u);
    Input input(reader, {});
    EXPECT_EQ(input.bytes().data(), bytes.data() + 2);
    EXPECT_THROW((void)Input(reader, Limits{.encoded = 7}), std::length_error);
}

TEST(Probe, ContainersAndHintsStayDistinct) {
    std::string_view zip = "PK\3\4";
    EXPECT_EQ(probe(io::Reader(std::as_bytes(std::span(zip)))), Format::zip);
    EXPECT_EQ(hint("capture.NPZ"), Format::npz);
    EXPECT_EQ(hint("file.png.bak"), Format::unknown);
    Limits l;
    EXPECT_THROW(l.check(UINT64_MAX, 8, SIZE_MAX), std::length_error);
    std::stop_source stop;
    stop.request_stop();
    l.stop = stop.get_token();
    EXPECT_THROW(l.checkpoint(), std::system_error);
}

TEST(Probe, OperationsAreProfileSpecific) {
    EXPECT_TRUE(capabilities(Format::tiff).region);
    EXPECT_FALSE(capabilities(Format::zip).read);
    EXPECT_TRUE(capabilities(Format::npz).read);
    EXPECT_TRUE(capabilities(Format::iso).seek);
    EXPECT_FALSE(capabilities(Format::iso).write);
    EXPECT_TRUE(capabilities(Format::matroska).write);
    EXPECT_FALSE(capabilities(Format::unknown).read);
}

} // namespace didpix::media

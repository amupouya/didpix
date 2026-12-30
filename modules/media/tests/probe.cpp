#include <didpix/media/encoded.hpp>
#include <fstream>
#include <random>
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

TEST(Probe, SharedImageRespectsWindowsBudgetsAndStorageLifetime) {
    using namespace std::literals;
    auto span = std::as_bytes(std::span("XX\x89PNG\r\n\x1a\n"sv));
    io::Reader reader(span);
    reader.seek(2);
    EncodedImage source(reader);
    EXPECT_EQ(source.format(), Format::png);
    EXPECT_EQ(source.bytes().data(), span.data() + 2);
    EXPECT_EQ(reader.tell(), 2u);
    EXPECT_THROW((void)EncodedImage(reader, {.encoded = 7}), std::length_error);
    EncodedImage other(reader, {.encoded = 1, .header = 7});
    EXPECT_EQ(other.format(), Format::unknown);
    EXPECT_TRUE(other.bytes().empty());
    std::stop_source stop;
    stop.request_stop();
    EXPECT_THROW((void)EncodedImage(reader, {.stop = stop.get_token()}), std::system_error);
}

TEST(Probe, FilePrefixAndTailCoverTheExactUnreadWindow) {
    namespace fs = std::filesystem;
    auto dir =
        fs::temp_directory_path() / ("didpix-probe-" + std::to_string(std::random_device{}()));
    ASSERT_TRUE(fs::create_directory(dir));

    struct Cleanup {
        fs::path dir;

        ~Cleanup() {
            std::error_code ec;
            fs::remove(dir / "window", ec);
            fs::remove(dir, ec);
        }
    } cleanup{dir};

    std::string bytes = "skipRIFF0000WEBP";
    while (bytes.size() < 1030) {
        bytes.push_back(char(bytes.size() % 127));
    }
    std::ofstream(dir / "window", std::ios::binary).write(bytes.data(), bytes.size());
    io::Reader input{io::File(dir / "window")};
    for (size_t length : {12, 511, 512, 513, 1024}) {
        auto window = input.window({4, length});
        EncodedImage source(window);
        EXPECT_EQ(source.format(), Format::webp);
        EXPECT_EQ(window.tell(), 0u);
        EXPECT_TRUE(
            std::ranges::equal(source.bytes(), std::as_bytes(std::span(bytes)).subspan(4, length)));
    }
}

} // namespace didpix::media

#include <didpix/media/cloud.hpp>
#include <gtest/gtest.h>
#include <cstring>

namespace didpix::media {

namespace {

io::Reader reader(std::string_view s) {
    return io::Reader(std::as_bytes(std::span(s)));
}

constexpr auto xyz =
    "ply\nformat ascii 1.0\nelement vertex 2\nproperty double x\nproperty double y\nproperty "
    "double z\nproperty ushort intensity\nend_header\n1.25 2 3 65535\n4 5 6 0\n";

} // namespace

TEST(Cloud, TypedBatchesAndStableSourceRows) {
    size_t calls = 0;
    read_cloud(reader(xyz), 1, [&](Points &&p) {
        auto attrs = p.attributes({1, 2, 3});
        EXPECT_EQ(attrs.ref(0).index, calls++);
        EXPECT_EQ(attrs.field("intensity").dtype(), tensor::DType::u16);
    });
    EXPECT_EQ(calls, 2u);
    EXPECT_THROW(read_cloud(reader(xyz), 1, [](Points &&) {}, {.decoded = 25}), std::length_error);
}

TEST(Cloud, PointProfilesPreserveMeasuredCoordinates) {
    read_cloud(reader(xyz), 2, [&](Points &&p) {
        for (auto f : {Format::ply, Format::pcd, Format::las, Format::laz}) {
            auto bytes = encode_cloud(p, f);
            EXPECT_EQ(probe(io::Reader(bytes)), f);
            size_t n = 0;
            read_cloud(io::Reader(bytes), 2, [&](Points &&part) {
                auto a = part.attributes({});
                double x;
                std::memcpy(&x, a.field("x").flat().data(), 8);
                EXPECT_DOUBLE_EQ(x, 1.25);
                EXPECT_EQ(a.field("intensity").flat()[0], std::byte{255});
                n += part.count;
            });
            EXPECT_EQ(n, 2u);
        }
    });
}

TEST(Cloud, UnknownVectorFieldsAndTruncation) {
    std::string text = "VERSION .7\nFIELDS x y z custom\nSIZE 4 4 4 8\nTYPE F F F U\nCOUNT 1 1 1 "
                       "2\nPOINTS 1\nDATA ascii\n1 2 3 9007199254740993 7\n";
    read_cloud(reader(text), 4, [](Points &&p) {
        auto a = p.attributes({});
        uint64_t value = 0;
        std::memcpy(&value, a.field("custom").flat().data(), 8);
        EXPECT_EQ(value, 9007199254740993ULL);
        EXPECT_THROW((void)encode_cloud(p, Format::las), Unsupported);
    });
    text.resize(text.size() - 3);
    EXPECT_THROW(read_cloud(reader(text), 1, [](Points &&) {}), Corrupt);
}

TEST(Cloud, EarlyExitReleasesCompressedStream) {
    read_cloud(reader(xyz), 2, [](Points &&p) {
        auto bytes = encode_cloud(p, Format::laz);
        EXPECT_THROW(
            read_cloud(io::Reader(bytes), 1, [](Points &&) { throw std::logic_error("sink"); }),
            std::logic_error);
        EXPECT_THROW(read_cloud(io::Reader(bytes), 1, [](Points &&) {}, {.records = 1}),
                     std::length_error);
        EXPECT_THROW((void)encode_cloud(p, Format::laz, {}, {{1e-20, 1, 1}}), Unsupported);
    });
}

} // namespace didpix::media

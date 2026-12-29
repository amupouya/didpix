#include <didpix/fmt/record.hpp>
#include <gtest/gtest.h>
#include <algorithm>

namespace didpix::fmt::record {

namespace {

// Two records generated independently with google-crc32c 1.9.1 and Python zlib.
constexpr uint8_t plain[]{0, 0, 0, 0, 0, 0, 0,   0,   41, 3,  152, 7, 216, 234, 130, 162, 3, 0,
                          0, 0, 0, 0, 0, 0, 176, 153, 73, 14, 65,  0, 66,  217, 46,  176, 91};
constexpr uint8_t compressed[]{120, 156, 99,  96,  128, 0,  77,  230, 25,  236, 55,  94,
                               53,  45,  98,  134, 242, 55, 204, 244, 228, 115, 100, 112,
                               186, 169, 183, 33,  26,  0,  108, 152, 7,   234};
constexpr uint8_t gzip[]{31,  139, 8,   0,  0,  0,  0,  0,   0,   3,   99,  96,  128, 0,   77,  230,
                         25,  236, 55,  94, 53, 45, 98, 134, 242, 55,  204, 244, 228, 115, 100, 112,
                         186, 169, 183, 33, 26, 0,  9,  170, 12,  236, 35,  0,   0,   0};

Bytes bytes(std::span<const uint8_t> in) {
    return std::as_bytes(in);
}

} // namespace

TEST(Record, ReferenceShardsAndNonzeroOrigin) {
    for (auto codec : {Compression::none, Compression::gzip, Compression::zlib}) {
        auto data = codec == Compression::none   ? bytes(plain)
                    : codec == Compression::gzip ? bytes(gzip)
                                                 : bytes(compressed);
        size_t called = 0;
        auto stats = scan(io::Reader(data), codec, [&](const Frame &f, Bytes payload) {
            EXPECT_EQ(f.ordinal, called++);
            EXPECT_EQ(f.payload.has_value(), codec == Compression::none);
            if (f.ordinal == 0) {
                EXPECT_TRUE(payload.empty());
                return;
            }
            EXPECT_EQ(f.logical, 16u);
            EXPECT_EQ(f.length, 3u);
            EXPECT_TRUE(std::ranges::equal(payload, bytes(plain).subspan(28, 3)));
        });
        EXPECT_EQ(called, 2u);
        EXPECT_EQ(stats.inflated, 35u);
        EXPECT_EQ(stats.encoded, data.size());
        EXPECT_THROW((void)scan(io::Reader(data), codec, {}, {.inflated = 34}), std::length_error);
    }
    io::Reader r(bytes(plain));
    r.seek(16);
    Index index(r);
    EXPECT_EQ(index.range(0).offset(), 12u);
    EXPECT_EQ(index.read(0).borrowed()->data(), bytes(plain).data() + 28);
    EXPECT_THROW((void)index.read(1), std::out_of_range);
    EXPECT_EQ(r.tell(), 16u);
    EXPECT_THROW((void)Index(r, {.index_bytes = 1}), std::length_error);
}

TEST(Record, ChecksumsAndTruncationBeforeDelivery) {
    for (unsigned i : {8, 12, 25, 29, 34}) {
        auto raw = std::to_array(plain);
        raw[i] ^= 1;
        size_t calls = 0;
        try {
            (void)scan(io::Reader(bytes(raw)), Compression::none, [&](auto &, Bytes) { ++calls; });
            FAIL();
        } catch (const Corrupt &e) {
            EXPECT_EQ(e.fault, i == 8 || i == 25 ? Fault::length_crc : Fault::payload_crc);
            EXPECT_EQ(calls, i >= 16 ? 1u : 0u);
        }
    }
    for (size_t n = 1; n < sizeof(plain); ++n) {
        if (n != 16) {
            EXPECT_THROW((void)scan(io::Reader(bytes(plain).first(n))), Corrupt);
        }
    }
    constexpr uint8_t huge[]{255, 255, 255, 255, 255, 255, 255, 255, 166, 123, 17, 58};
    EXPECT_THROW((void)scan(io::Reader(bytes(huge))), std::length_error);
    EXPECT_EQ(scan(io::Reader(Bytes{})).records, 0u);
    EXPECT_THROW((void)scan(io::Reader(bytes(gzip).first(41)), Compression::gzip), Corrupt);
}

TEST(Record, ChunkedWritingAndConcatenatedGzip) {
    std::vector<std::byte> out;
    auto sink = [&](Bytes b) { out.insert(out.end(), b.begin(), b.end()); };
    Writer raw(sink);
    raw.add({});
    raw.add(bytes(plain).subspan(28, 3));
    EXPECT_EQ(raw.finish().encoded, 35u);
    EXPECT_TRUE(std::ranges::equal(out, bytes(plain)));
    EXPECT_THROW(raw.add({}), std::logic_error);
    out.clear();
    std::vector<std::byte> body(100003);
    for (size_t i = 0; i < body.size(); ++i) {
        body[i] = std::byte(i % 251);
    }
    for (int i = 0; i < 2; ++i) {
        Writer emit(sink, Compression::gzip);
        emit.add(body);
        EXPECT_EQ(emit.finish().records, 1u);
    }
    auto info = scan(io::Reader(out), Compression::gzip,
                     [&](auto &, Bytes data) { EXPECT_TRUE(std::ranges::equal(body, data)); });
    EXPECT_EQ(info.records, 2u);
    EXPECT_EQ(info.inflated, 200038u);
}

TEST(Record, CancelledAndFailedSinksDoNotResume) {
    std::stop_source stop;
    stop.request_stop();
    EXPECT_THROW(
        (void)scan(io::Reader(bytes(plain)), Compression::none, {}, {.stop = stop.get_token()}),
        std::system_error);
    size_t calls = 0;
    Writer writer([&](Bytes) {
        ++calls;
        throw std::runtime_error("sink");
    });
    EXPECT_THROW(writer.add({}), std::runtime_error);
    EXPECT_THROW((void)writer.finish(), std::logic_error);
    EXPECT_EQ(calls, 1u);
    Writer bounded([&](Bytes) { ++calls; }, Compression::none, {.encoded = 15});
    EXPECT_THROW(bounded.add({}), std::length_error);
    EXPECT_EQ(calls, 1u);
}

} // namespace didpix::fmt::record

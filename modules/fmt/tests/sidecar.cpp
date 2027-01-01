#include <didpix/fmt/sidecar.hpp>
#include <gtest/gtest.h>
#include <array>

namespace didpix::fmt::sidecar {
namespace {
const ExportKey key{{"yolo", "1", "txt", "image", "detect"},
                    {1, 2},
                    {3, 4},
                    {5, 6},
                    {7, 8},
                    {9, 10},
                    "a\"b",
                    {{11, 12}}};

io::Reader reader(std::string_view s) {
    return io::Reader(std::as_bytes(std::span(s)));
}

TEST(Sidecar, CanonicalWireFieldsAndEscapesAreExact) {
    std::vector fields{Field{"key", "[true,1]"}};
    std::array rows{Row{{UINT64_MAX, 5}, 42, {}, 0}};
    View v{key, {{1, 2}, 3}, 4, "a.txt", "a.png", 9, 7, {}, fields, rows};
    std::string bytes;
    write(v, [&](auto part) {
        bytes.append(reinterpret_cast<const char *>(part.data()), part.size());
    });
    constexpr std::string_view expected =
        R"({"version":1,"path":"a.txt","image":4,"sample":[1,2,3],)"
        R"("profile":["yolo","1","txt","image","detect"],"source":[1,2],"selection":[3,4],)"
        R"("mapping":[5,6],"resources":[7,8],"prepared":[9,10],"settings":"a\"b",)"
        R"("sidecars":[[11,12]],"file":"a.png","width":9,"height":7,"license":null,)"
        R"("attributes":[["key","[true,1]"]],"rows":[[18446744073709551615,5,42,null,0]]})";
    EXPECT_EQ(bytes, expected);
    EXPECT_TRUE(matches(v, reader(expected)));
    EXPECT_FALSE(matches(v, reader(expected.substr(1))));
    EXPECT_FALSE(matches(v, reader(bytes + " ")));
    rows[0].object.version++;
    EXPECT_FALSE(matches(v, reader(expected)));
}

TEST(Sidecar, BoundedChunksRejectChangesInvalidEncodingAndCancellation) {
    std::vector<Row> rows(4096, {{3, 2}, 1, 9, 0});
    View v{key, {{1, 2}, 3}, 4, "a.txt", "a.png", 9, 7, 8, {}, rows};
    std::string bytes;
    size_t calls = 0;
    write(v, [&](auto part) {
        ++calls;
        EXPECT_LE(part.size(), 8192u);
        bytes.append(reinterpret_cast<const char *>(part.data()), part.size());
    });
    EXPECT_GT(calls, 1u);
    EXPECT_TRUE(matches(v, reader(bytes)));
    bytes[8192] ^= 1;
    EXPECT_FALSE(matches(v, reader(bytes)));
    std::stop_source stop;
    EXPECT_THROW(write(v, [&](auto) { stop.request_stop(); }, stop.get_token()), data::Cancelled);
    v.path = "\xff";
    EXPECT_THROW(write(v, [](auto) {}), std::invalid_argument);
}

TEST(Sidecar, OrderedManifestMatchesCanonicalLinesAcrossChunks) {
    auto at = [](size_t i) {
        return View{key, {{1, i}, 3}, i, "a.txt", "a.png", 9, 7, {}, {}, {}};
    };
    std::string expected, actual;
    for (size_t i = 0; i < 1024; ++i) {
        write(at(i), [&](auto bytes) {
            expected.append(reinterpret_cast<const char *>(bytes.data()), bytes.size());
        });
        expected += '\n';
    }
    size_t calls = 0;
    write_manifest(1024, at, [&](auto bytes) {
        ++calls;
        actual.append(reinterpret_cast<const char *>(bytes.data()), bytes.size());
    });
    EXPECT_EQ(actual, expected);
    EXPECT_EQ(calls, (expected.size() + 8191) / 8192);
    EXPECT_TRUE(matches_manifest(1024, at, reader(expected)));
    EXPECT_FALSE(matches_manifest(1023, at, reader(expected)));
    EXPECT_FALSE(matches_manifest(1024, [&](size_t i) { return at(1023 - i); }, reader(expected)));
    actual.pop_back();
    EXPECT_FALSE(matches_manifest(1024, at, reader(actual)));
    std::stop_source stop;
    EXPECT_THROW(write_manifest(
                     1024, at, [&](auto) { stop.request_stop(); }, stop.get_token()),
                 data::Cancelled);
    EXPECT_THROW(write_manifest(1, {}, [](auto) {}), std::invalid_argument);
}

} // namespace
} // namespace didpix::fmt::sidecar

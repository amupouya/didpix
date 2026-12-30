#include <didpix/media/array.hpp>
#include <didpix/media/mesh.hpp>
#include <gtest/gtest.h>
#include <array>
#include <string_view>

namespace didpix::media {
TEST(Codecs, MeshImportAndNpzExportShareOneProcess) {
    constexpr std::string_view triangle = "v 0 0 0\nv 1 0 0\nv 0 1 0\nf 1 2 3\n";
    auto mesh = read_mesh(io::Reader(std::as_bytes(std::span(triangle))), Format::obj);
    ASSERT_EQ(mesh.size(), 1u);
    ASSERT_EQ(mesh[0].faces.size(), 1u);
    std::array<uint64_t, 3> ids{7, 29, 1001};
    std::array entries{field("vertices", ids)};
    auto file = encode_npz(entries);
    auto names = members(io::Reader(file));
    ASSERT_EQ(names.size(), 1u);
    EXPECT_EQ(names[0], "vertices");
    auto arrays = read_npz(io::Reader(file));
    EXPECT_EQ((field<uint64_t, 3>(arrays, "vertices")), ids);
}
} // namespace didpix::media

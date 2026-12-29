#include <didpix/media/mesh.hpp>
#include <gtest/gtest.h>
namespace didpix::media {
namespace {
io::Reader document(std::string_view text) {
    return io::Reader(std::as_bytes(std::span(text)));
}
constexpr auto triangle =
    "o roof\nv 1 0 0\nv 0 2 0\nv 0 0 3\nvt 0 0\nvt 1 0\nvt 0 1\nvn 0 0 1\nf 1/1/1 2/2/1 3/3/1\n";
} // namespace
TEST(Mesh, ObjIndicesAndShading) {
    auto parts = read_mesh(document(triangle), Format::obj);
    ASSERT_EQ(parts.size(), 1u);
    auto &p = parts.front();
    EXPECT_EQ(p.faces.at(0), (geo::Face{0, 1, 2}));
    EXPECT_EQ(p.vertices.at(2).z, 3);
    EXPECT_EQ(p.uv.at(1).x, 1);
    EXPECT_EQ(p.normals.at(0).z, 1);
}
TEST(Mesh, AssetBundles) {
    auto parts = read_mesh(document(triangle), Format::obj);
    for (auto f : {Format::ply, Format::obj, Format::glb, Format::gltf}) {
        SCOPED_TRACE(int(f));

        auto file = encode_mesh(parts, f);
        SCOPED_TRACE(file.resources.empty() ? "no resources" : file.resources[0].name);
        std::vector<MeshPart> parsed;
        ASSERT_NO_THROW(parsed = read_mesh(io::Reader(file.primary), f, file.resources));
        auto &p = parsed.at(0);
        EXPECT_EQ(p.vertices.at(p.faces.at(0)[1]).y, 2);
        EXPECT_EQ(p.normals.at(0).z, 1);
        if (f == Format::gltf && !file.resources.empty()) {
            EXPECT_THROW((void)read_mesh(io::Reader(file.primary), f), Corrupt);
        }
    }
}
TEST(Mesh, RejectPolygonBadIndexAndOversize) {
    EXPECT_THROW(
        (void)read_mesh(document("v 0 0 0\nv 1 0 0\nv 1 1 0\nv 0 1 0\nf 1 2 3 4\n"), Format::obj),
        Unsupported);
    EXPECT_THROW((void)read_mesh(document(triangle), Format::obj, {}, {.records = 2}),
                 std::length_error);
    auto parts = read_mesh(document(triangle), Format::obj);
    parts[0].faces[0][1] = 3;
    EXPECT_THROW((void)encode_mesh(parts, Format::glb), std::invalid_argument);
}
} // namespace didpix::media

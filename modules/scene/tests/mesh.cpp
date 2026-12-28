#include <didpix/scene/mesh.hpp>
#include <gtest/gtest.h>

namespace didpix::scene {

namespace {

geo::Mesh triangles() {
    return geo::Mesh({{.1, .1, .2},
                      {.8, .1, .2},
                      {.8, .8, .2},
                      {.1, .8, .2},
                      {3, .1, .2},
                      {4, .1, .2},
                      {4, .8, .2}},
                     {{0, 1, 2}, {0, 2, 3}, {4, 5, 6}});
}

} // namespace

TEST(Mesh, OriginalFacesAndPerCornerUV) {
    std::array<geo::Point2, 3> uv[]{
        {{{0, 0}, {1, 0}, {1, 1}}}, {{{1, 1}, {0, 0}, {1, 0}}}, {{{0, 0}, {1, 0}, {1, 1}}}};
    Id textures[]{41, 42, 43};
    std::uint8_t labels[]{4, 5, 9};
    Attributes faces(
        {1, 3, 7}, 3,
        {{"segment", {std::as_bytes(std::span(labels)), tensor::DType::u8, tensor::Layout({3})}}},
        {81, 82, 83});
    Surface surface(triangles(), Attributes({1, 3, 7}, 7), std::move(faces), {{}, uv, textures});
    auto hit = surface.sample(0, {.5, .25, .25});
    EXPECT_EQ(hit.face.index, 81u);
    EXPECT_EQ(hit.vertices[2].index, 2u);
    EXPECT_EQ(hit.texture, 41u);
    EXPECT_EQ(hit.uv, (geo::Point2{.5, .25}));
    EXPECT_NEAR(hit.point.x, .45, 1e-12);
    EXPECT_EQ(hit.normal.z, 1);
    EXPECT_EQ(surface.sample(1, {1, 0, 0}).uv, (geo::Point2{1, 1}));
    EXPECT_EQ(surface.faces().field("segment").flat()[1], std::byte{5});
    EXPECT_THROW((void)surface.sample(0, {1, 1, 0}), std::invalid_argument);
}

TEST(Mesh, LossAndSharedTargets) {
    Surface s(triangles(), Attributes({}, 7), Attributes({}, 3, {}, {100, 101, 102}));
    std::array links{Link{1, 7}, Link{0, 7}, Link{0, 7}, Link{1, 8}};
    std::array<Coverage, 3> report;
    s.audit(links, report);
    EXPECT_EQ(report[0].targets, 1u);
    EXPECT_EQ(report[0].shared, 1u);
    EXPECT_EQ(report[1].targets, 2u);
    EXPECT_EQ(report[1].shared, 1u);
    EXPECT_EQ(report[2].targets, 0u);
    EXPECT_EQ(report[2].face.index, 102u);
    geo::Grid3 grid({1, 1, 1}, {}, {1, 1, 1});
    auto cells = s.voxelize(grid, {10, 2}, report);
    ASSERT_EQ(cells.size(), 2u);
    EXPECT_EQ(cells[0].face, 0u);
    EXPECT_EQ(cells[1].face, 1u);
    EXPECT_EQ(report[1].shared, 1u);
    EXPECT_EQ(report[2].targets, 0u);
    EXPECT_THROW((void)s.voxelize(grid, {10, 1}, report), std::length_error);
    links[0].face = 3;
    EXPECT_THROW(s.audit(links, report), std::out_of_range);
}

TEST(Mesh, InvalidAttachments) {
    EXPECT_THROW(Surface(triangles(), Attributes({}, 6), Attributes({}, 3)), std::invalid_argument);
    Id id[]{1, 2, 3};
    EXPECT_THROW(Surface(triangles(), Attributes({}, 7), Attributes({}, 3), {{}, {}, id}),
                 std::invalid_argument);
}

} // namespace didpix::scene

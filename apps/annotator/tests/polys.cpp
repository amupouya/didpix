#include <didpix/apps/annotator/polys.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::annotator {

TEST(Polys, HoleTopologyAndExplicitClosure) {
    geo::Polys p{{{{0, 0}, {6, 0}, {6, 6}, {0, 6}, {0, 0}}, {}}};
    auto q = hole(p, 0, {{1, 1}, {1, 3}, {3, 3}, {3, 1}});
    EXPECT_EQ(geo::area(q), 32);
    EXPECT_THROW((void)vertex(q, {0, 0}, 0, Vertex::move, {-1, 1}), std::invalid_argument);
    EXPECT_EQ(geo::area(remove_hole(q, {0, 0})), 36);
    EXPECT_EQ(geo::area(vertex(p, {0}, 0, Vertex::move, {-1, 0})), 39);
}

TEST(Polys, SnapWithinEdgeTileUsingGlobalCenters) {
    unsigned char p[]{0, 1, 1, 0};
    img::View edges({std::as_bytes(std::span(p)), img::DType::u8, tensor::Layout({2, 2})},
                    img::Format::gray);
    EXPECT_EQ(snap(edges, {100, 0}, {101, 1}, 1), (geo::Point2{101.5, .5}));
    EXPECT_FALSE(snap(edges, {100, 0}, {101, 1}, .5));
    EXPECT_THROW((void)snap(edges, {100, 0}, {101, 1}, 2, 3), std::length_error);
}

} // namespace didpix::apps::annotator

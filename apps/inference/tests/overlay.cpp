#include <didpix/apps/inference/overlay.hpp>
#include "fixture.hpp"
#include <gtest/gtest.h>

namespace didpix::apps::inference {

TEST(Overlay, KeepsExactOutlineIncludingHolesAndProvenance) {
    auto r = test::region();
    r.outline = {{{{1, 1}, {6, 1}, {6, 6}, {1, 6}}, {{{2, 2}, {3, 2}, {2, 3}}}}};
    auto o = overlay({5, 3, 7}, {&r, 1}, std::array<size_t, 1>{0});
    EXPECT_EQ(o.vertices.size(), 7u);
    EXPECT_EQ(o.marks.at(0).count, 2u);
    EXPECT_TRUE(o.contours.at(1).hole);
    EXPECT_EQ(o.vertices.back(), (Vertex{2, 3}));
}

TEST(Overlay, BoundsStayHalfOpenAndSourceMustMatch) {
    auto r = test::region();
    std::array<size_t, 1> chosen{0};
    EXPECT_EQ(overlay({5, 3, 1}, {&r, 1}, chosen).vertices.at(2), (Vertex{6, 6}));
    EXPECT_THROW((void)overlay({5, 3, 1}, {&r, 1}, chosen, 3), std::length_error);
    EXPECT_THROW((void)overlay({5, 4, 1}, {&r, 1}, chosen), std::invalid_argument);
}

} // namespace didpix::apps::inference

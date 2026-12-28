#include <didpix/geo/polys.hpp>
#include <gtest/gtest.h>

namespace {

using namespace didpix::geo;

TEST(Minimum, DiamondAndDegeneracies) {
    const Ring cloud{{0, 2}, {2, 0}, {0, -2}, {-2, 0}, {0, 0}};
    const auto q = minimum_rectangle(cloud);
    ASSERT_TRUE(q);
    EXPECT_NEAR(std::abs(signed_area(*q)), 8, 1e-14);
    EXPECT_FALSE(minimum_rectangle(Ring{{0, 0}, {1, 1}, {2, 2}}));
    EXPECT_FALSE(minimum_rectangle(Polys{}));
    EXPECT_THROW((void)minimum_rectangle(Ring{{NAN, 0}}), std::invalid_argument);
}

TEST(Minimum, AllComponentsContribute) {
    const Polys regions{{{{0, 0}, {1, 0}, {1, 2}, {0, 2}}, {}},
                        {{{5, 0}, {6, 0}, {6, 2}, {5, 2}}, {}}};
    const auto q = minimum_rectangle(regions);
    ASSERT_TRUE(q);
    EXPECT_DOUBLE_EQ(std::abs(signed_area(*q)), 12);
}

} // namespace

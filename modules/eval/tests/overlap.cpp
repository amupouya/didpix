#include <didpix/eval/overlap.hpp>
#include <gtest/gtest.h>

#include <array>

namespace didpix::eval {
TEST(Overlap, ImageCrowdAndRotation) {
    geo::XYXY a{0, 0, 1, 1}, b{0, 0, 2, 2};
    EXPECT_EQ(similarity(a, b), .25);
    EXPECT_EQ(similarity(a, b, Use::crowd), 1);
    EXPECT_NEAR(similarity(geo::OBB{0, 0, 4, 2, 0}, geo::OBB{0, 0, 4, 2, 1.5707963267948966}),
                1. / 3, 1e-12);
    std::array p{Prediction{{1, 7}, 4, .8}};
    std::array r{Truth{{1, 9}, 4, Use::crowd}};
    auto m = match(p, r, [&](size_t, size_t j) { return similarity(a, b, r[j].use); });
    EXPECT_EQ(m.events.front().status, Status::ignored);
}

TEST(Overlap, IdenticalFootprintsCanBeDisjointInHeight) {
    Solid a{{1}, {{0, 0, 0}, {2, 2, 2}}}, b = a;
    b.box.center.z = 3;
    EXPECT_EQ(similarity(a, b, Projection::volume), 0);
    EXPECT_EQ(similarity(a, b, Projection::bird_eye), 1);
    b.frame.meters_per_unit = .001;
    EXPECT_THROW((void)similarity(a, b, Projection::volume), std::invalid_argument);
}
} // namespace didpix::eval

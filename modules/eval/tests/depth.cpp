#include <didpix/eval/depth.hpp>
#include <gtest/gtest.h>

#include <array>
#include <cmath>

namespace didpix::eval {
TEST(Depth, MissingPredictionsReduceCoverageAndKeepOriginalPixel) {
    using R = scene::Reading;
    std::array r{R{2, true, 2, {}}, R{4, true, 4, {}}, R{4, true, 4, {}}, R{}};
    std::array p{R{2, true, 2, {}}, R{}, R{5, true, 5, {}}, R{99, true, 99, {}}};
    auto d = depth(p, r);
    EXPECT_DOUBLE_EQ(*d.coverage.value, 2. / 3);
    EXPECT_EQ(d.mae_m.value, .5);
    EXPECT_DOUBLE_EQ(*d.rmse_m.value, std::sqrt(.5));
    EXPECT_EQ(d.abs_relative.value, .125);
    EXPECT_EQ(d.delta.value, .5);
    EXPECT_EQ(d.worst, 2u);
}

TEST(Depth, NoMetricScaleIsNotAnEstimateInMeters) {
    std::array r{scene::Reading{1, true, 1, {}}}, p{scene::Reading{1, true, {}, {}}};
    EXPECT_THROW((void)depth(p, r), std::invalid_argument);
    p[0].valid = false;
    EXPECT_EQ(depth(p, r).mae_m.reason, Missing::no_matches);
    EXPECT_EQ(depth({}, {}).coverage.reason, Missing::no_references);
}
} // namespace didpix::eval

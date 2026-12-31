#include <didpix/predict/sam.hpp>
#include <gtest/gtest.h>
#include <cmath>

namespace didpix::predict {
TEST(Sam, RoundedCanvasAndSourceCoordinates) {
    auto size = sam_size({500, 334});
    EXPECT_EQ(size.resized.width, 1024u);
    EXPECT_EQ(size.resized.height, 684u);
    Click clicks[] = {{{250, 167}, true}, {{125, 0}, false}};
    auto result = sam_points({500, 334}, clicks);
    EXPECT_EQ(result.xy, (std::vector<float>{512, 342, 256, 0}));
    EXPECT_EQ(result.labels, (std::vector<int64_t>{1, 0}));
    EXPECT_EQ(sam_size({334, 500}).resized.width, 684u);
}

TEST(Sam, RejectsInvalidGeometryAndClickHistory) {
    EXPECT_THROW((void)sam_size({0, 1}), std::invalid_argument);
    EXPECT_THROW((void)sam_size({1, 4096}), std::invalid_argument);
    EXPECT_THROW((void)sam_points({4, 4}, {}), std::invalid_argument);
    std::vector<Click> clicks(257, {{2, 2}, true});
    EXPECT_THROW((void)sam_points({4, 4}, clicks), std::invalid_argument);
    clicks.resize(256);
    EXPECT_EQ(sam_points({4, 4}, clicks).labels.size(), 256u);
    for (double x : std::array<double, 3>{-1., 4., NAN}) {
        clicks[0].point.x = x;
        EXPECT_THROW((void)sam_points({4, 4}, clicks), std::invalid_argument);
    }
}
} // namespace didpix::predict

#include <didpix/predict/map.hpp>
#include <gtest/gtest.h>

#include <array>

namespace didpix::predict {
TEST(Map, CropThenLetterboxRejectsPaddingAndRetainsEdgeBox) {
    geo::Extent2 full{80, 60}, crop{20, 10}, net{40, 40};
    pipe::Path path({9, 2}, full,
                    {{1, pipe::crop_map(full, crop, 10, 20)},
                     {2, pipe::padded_map(crop, net, geo::letterbox(crop, net))}});
    std::array det{Detection{4, geo::XYXY{0, 0, 10, 10}, {1, .8, 0}},
                   Detection{5, geo::XYXY{0, 5, 40, 30}, {1, .7, 0}}};
    auto r = restore(path, 3, det);
    ASSERT_EQ(r.size(), 1u);
    EXPECT_EQ(r[0].row, 5u);
    EXPECT_EQ(r[0].bounds, (geo::XYXY{10, 20, 30, 30}));
    EXPECT_TRUE(r[0].outline.empty());
}

TEST(Map, RotatedAreaSurvivesWithoutEnvelopeInflation) {
    pipe::Path path({1, 1}, {40, 40}, {});
    std::array det{Detection{0, geo::OBB{10, 10, 6, 2, .75}, {1, 1, 1}}};
    auto r = restore(path, 1, det);
    ASSERT_EQ(r.size(), 1u);
    EXPECT_NEAR(geo::area(r[0].outline), 12, 1e-10);
}
} // namespace didpix::predict

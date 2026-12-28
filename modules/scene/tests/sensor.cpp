#include <didpix/scene/sensor.hpp>
#include <gtest/gtest.h>
#include <array>

namespace didpix::scene {

TEST(Sensor, PreserveSourceAndResolveDuplicates) {
    std::array samples{Sample{40, 7, 3}, Sample{10, 7, 3, false}, Sample{20, 7, 3, true, 81},
                       Sample{1, 1, 3}, Sample{2, 7, 4}};
    Series series({4, 19, Kind::lidar, {8}, Clock(1, 1000, 30)}, samples);
    EXPECT_EQ(series.records().size(), 5u);
    auto ids = series.eligible(3);
    ASSERT_EQ(ids.size(), 2u);
    const auto &r = series.records()[ids[1]];
    EXPECT_EQ(r.sample.id, 20u);
    EXPECT_EQ(r.row, 2u);
    EXPECT_EQ(r.time, 7000030);
    EXPECT_EQ(r.sample.calibration, 81u);
    EXPECT_FALSE(series.find(10)->sample.available);
    EXPECT_EQ(series.find(40)->sample.tick, 7);
    EXPECT_FALSE(series.find(99));
    EXPECT_TRUE(series.eligible(5).empty());
    EXPECT_EQ(series.eligible(4).size(), 1u);
}

TEST(Sensor, EmptyAndMalformedStreams) {
    Sensor s{3, 4, Kind::camera, {1}};
    Series empty(s, {});
    EXPECT_TRUE(empty.eligible(0).empty());
    EXPECT_FALSE(empty.find(0));
    EXPECT_THROW(Series(s, std::array{Sample{1, 42}, Sample{1, 43}}), std::invalid_argument);
    s.frame.meters_per_unit = 0;
    EXPECT_THROW(Series(s, {}), std::invalid_argument);
}

} // namespace didpix::scene

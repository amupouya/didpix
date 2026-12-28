#include <didpix/scene/sync.hpp>
#include <gtest/gtest.h>
#include <array>

namespace didpix::scene {

TEST(Sync, OffsetToleranceCutsAndMissingViews) {
    Series a({1, 3, Kind::camera, {1}, Clock(1, 1000000000, 5)},
             std::array{Sample{1, 5}, Sample{2, 11, 0, false}, Sample{3, 17}, Sample{4, 11, 1}});
    EXPECT_EQ(match(a, {0, 16, 6}).record->sample.id, 1u);
    EXPECT_EQ(match(a, {0, 16, 6, Pick::next}).record->sample.id, 3u);
    EXPECT_EQ(match(a, {0, 22, 0, Pick::previous}).record->sample.id, 3u);
    EXPECT_FALSE(match(a, {0, 9, 10, Pick::previous}).distance_ns);
    EXPECT_EQ(window(a, 0, 10, 22).size(), 1u);
    EXPECT_EQ(window(a, 0, 22, 22).size(), 0u);
    EXPECT_THROW((void)window(a, 0, 30, 20), std::invalid_argument);
    Rig rig({a, Series({1, 4, Kind::depth, {2}}, {})});
    std::array<Query, 2> queries{{{0, 16, 5}, {1, 16, 0}}};
    std::array<Match, 4> out;
    rig.sync(queries, out);
    EXPECT_FALSE(out[0].record);
    EXPECT_EQ(out[0].distance_ns, 6u);
    EXPECT_FALSE(out[1].distance_ns);
    EXPECT_EQ(out[2].record->sample.id, 4u);
    EXPECT_EQ(out[3].sensor, 4u);
    EXPECT_FALSE(out[3].record);
    EXPECT_THROW(rig.sync(queries, std::span(out).first(2)), std::invalid_argument);
    std::stop_source stop;
    stop.request_stop();
    EXPECT_THROW(rig.sync(queries, out, stop.get_token()), std::runtime_error);
}

TEST(Sync, IrregularStreamAgainstEnumeration) {
    std::vector<Sample> samples;
    samples.reserve(200);
    for (Id i = 0; i < 200; ++i) {
        samples.push_back({i, static_cast<Time>(i * i), i % 3, i % 7 != 0});
    }
    Series s({4, 6, Kind::lidar, {3}}, samples);
    for (Time t = -10; t < 41000; t += 37) {
        for (Id segment = 0; segment < 3; ++segment) {
            const Sample *best = nullptr;
            for (const auto &row : samples) {
                if (row.available && row.segment == segment &&
                    (!best || std::abs(t - row.tick) < std::abs(t - best->tick))) {
                    best = &row;
                }
            }
            auto result = match(s, {segment, t, 50000});
            ASSERT_TRUE(result.record);
            EXPECT_EQ(result.record->sample.id, best->id);
        }
    }
}

TEST(Sync, RigIdentity) {
    Series a({1, 1, Kind::camera, {4}}, {}), b({2, 3, Kind::camera, {4}}, {});
    EXPECT_THROW(Rig({a, a}), std::invalid_argument);
    EXPECT_THROW(Rig({a, b}), std::invalid_argument);
}

} // namespace didpix::scene

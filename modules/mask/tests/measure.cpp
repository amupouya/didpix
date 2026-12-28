#include <didpix/mask/measure.hpp>
#include <gtest/gtest.h>

namespace {

using namespace didpix::mask;

TEST(Measure, EmptyAndWideCounts) {
    const Shape s{UINT32_MAX, 3};
    const Runs r(s, {{0, 0, 0, UINT32_MAX}, {0, 2, 0, UINT32_MAX}});
    EXPECT_EQ(count(r), 2ULL * UINT32_MAX);
    const auto stats = measure(r);
    EXPECT_EQ(stats.bounds, full(s));
    EXPECT_EQ(stats.centroid, (Center{2147483647.5, 1.5, .5}));
    EXPECT_EQ(measure(Runs(s)), Metrics{});
    EXPECT_EQ(measure(Tiles({0, 0, 0}, {1, 1, 1})), Metrics{});
    EXPECT_EQ(measure(dense({}, {0, 8})), Metrics{});
}

TEST(Measure, AbsoluteWindowCoordinatesAcrossTiles) {
    const Shape s{7, 6, 3};
    const Runs r(s, {{0, 0, 0, 3}, {1, 2, 2, 7}, {2, 4, 0, 4}, {2, 5, 0, 2}});
    auto t = partition(r, {3, 2, 2}, {40, 40});
    std::uint8_t bytes[126];
    decode(r, writable(bytes, s));
    auto d = dense(bytes, s);
    const Window w{{2, 2, 1}, {6, 5, 3}};
    const Metrics expected{6, Window{{2, 2, 1}, {6, 5, 3}}, Center{22. / 6, 19. / 6, 11. / 6}};
    EXPECT_EQ(measure(d, w), expected);
    EXPECT_EQ(measure(r, w), expected);
    EXPECT_EQ(measure(t, w), expected);
    EXPECT_EQ(count(t), 14u);
    EXPECT_EQ(count(d), 14u);
    EXPECT_EQ(count(r), 14u);
    EXPECT_EQ(measure(t, Window{{0, 3, 1}, {7, 4, 3}}), Metrics{});
}

TEST(Measure, PaddedReverseAndBadData) {
    std::uint8_t bytes[]{0, 0, 1, 8, 1, 1, 0};
    Dense d(std::span{bytes}, {1, 2, 3}, {0, 4, -1}, 2);
    EXPECT_EQ(count(d), 3u);
    EXPECT_EQ(measure(d).centroid, (Center{1.5, 7. / 6, .5}));
    EXPECT_THROW((void)count(dense(bytes, {7, 1})), std::invalid_argument);
    Moments m;
    EXPECT_THROW(m.add({0, 0, 2, 2}), std::invalid_argument);
}

} // namespace

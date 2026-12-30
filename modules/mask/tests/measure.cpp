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

TEST(Measure, EveryBinaryWordAtAnOffsetWithEveryTailLength) {
    for (unsigned bits = 0; bits < 256; ++bits) {
        for (unsigned tail = 0; tail < 8; ++tail) {
            std::uint8_t bytes[19]{};
            unsigned n = 0, sum = 0, first = 19, end = 0;
            const auto limit = 11 + tail;
            bytes[2] = bytes[limit] = 255;
            for (unsigned x = 3; x < limit; ++x) {
                bytes[x] = (bits >> ((x - 3) % 8)) & 1;
                if (bytes[x]) {
                    ++n;
                    sum += x;
                    first = std::min(first, x);
                    end = x + 1;
                }
            }
            Metrics expected;
            if (n) {
                expected = {n, rect(first, 0, end, 1), Center{(sum + .5 * n) / n, .5, .5}};
            }
            EXPECT_EQ(measure(dense(bytes, {19, 1}), rect(3, 0, limit, 1)), expected)
                << bits << " with " << tail << " tail bytes";
        }
    }
}

TEST(Measure, PaddedPlanesAndNonbinaryBytes) {
    std::uint8_t bytes[64]{};
    bytes[1] = bytes[9] = bytes[54] = 1;
    bytes[15] = 255;
    Dense d(std::span{bytes}, {2, 2, 11}, {32, 16, 1}, 0);
    EXPECT_EQ(measure(d),
              (Metrics{3, Window{{1, 0, 0}, {10, 2, 2}}, Center{17.5 / 3, 2.5 / 3, 2.5 / 3}}));
    for (unsigned i = 0; i < 11; ++i) {
        bytes[16 + i] = 2;
        EXPECT_THROW((void)measure(d), std::invalid_argument);
        bytes[16 + i] = 0;
    }
    std::stop_source cancelled;
    cancelled.request_stop();
    EXPECT_THROW((void)measure(d, cancelled.get_token()), std::runtime_error);
    EXPECT_THROW((void)measure(d, rect(0, 0, 12, 1)), std::out_of_range);
}

} // namespace

#include <didpix/pipe/sample.hpp>
#include <gtest/gtest.h>
#include <algorithm>
#include <array>
#include <cmath>
#include <numeric>
#include <system_error>

namespace didpix::pipe {

TEST(Sample, VersionOneReferenceWordsAndMapping) {
    // Generated independently from the specified 15-word std::seed_seq.
    constexpr std::array expected{4824080108868568798ULL, 10704625043844097406ULL,
                                  8040720691115565744ULL, 14591804041270102705ULL,
                                  5444986927815302517ULL};
    Sampler random({});
    for (auto word : expected) {
        EXPECT_EQ(random.word(), word);
    }
    EXPECT_EQ(Sampler({}).integer(0, UINT64_MAX), expected[0]);
    EXPECT_EQ(Sampler({}).integer(10, 19), 18u);
    EXPECT_EQ(Sampler({}).unit(), static_cast<double>(expected[0] >> 11) * 0x1p-53);
    EXPECT_EQ(Sampler({}).crop(19, 19, 10, 10, 1).window, (Window{8, 6, 10, 10}));
}

TEST(Sample, ScopeIsIndependentOfBatchPartitionAndOrder) {
    auto collect = [](size_t batch) {
        std::vector<uint64_t> values(39);
        for (size_t start = 0; start < values.size(); start += batch) {
            for (size_t i = start; i < std::min(start + batch, values.size()); ++i) {
                values[i] = Sampler({5, 20, i / 3, 9, 7, 6, true}).word();
            }
        }
        return values;
    };
    const auto values = collect(1);
    EXPECT_EQ(values, collect(8));
    EXPECT_EQ(values, collect(39));
    for (size_t i = values.size(); i-- > 0;) {
        EXPECT_EQ(values[i], Sampler({5, 20, i / 3, 9, 7, 6, true}).word());
    }
    EXPECT_EQ(values[0], values[2]);
    EXPECT_NE(values[0], values[3]);
    EXPECT_NE(values[0], Sampler({5, 20, 0, 9, 7, 6, false}).word());
    EXPECT_NE(values[0], Sampler({5, 20, 0, 9, 7, 6 + (1ULL << 32), true}).word());
}

TEST(Sample, FiniteEndpointsAndCorrelatedDraws) {
    Sampler random({});
    EXPECT_FALSE(random.gate(0));
    EXPECT_TRUE(random.gate(1));
    EXPECT_EQ(random.real(4, 4), 4);
    EXPECT_EQ(random.integer(0, 0), 0u);
    EXPECT_EQ(interpolate(.25, -2, 2), -1);
    EXPECT_EQ(interpolate(.25, 100, 200), 125);
    EXPECT_EQ(interpolate(.99, 1, std::nextafter(1., 2.)), 1);
    EXPECT_THROW((void)random.gate(NAN), std::invalid_argument);
    EXPECT_THROW((void)random.gate(-.1), std::invalid_argument);
    EXPECT_THROW((void)random.real(-INFINITY, 0), std::invalid_argument);
    EXPECT_THROW((void)random.integer(1, 0), std::invalid_argument);
    EXPECT_THROW((void)interpolate(1, 0, 10), std::invalid_argument);
}

TEST(Sample, RelativeWeightsAndImpossibleSelections) {
    Sampler random({});
    const auto max = std::numeric_limits<double>::max();
    EXPECT_EQ(random.choose(std::array{0., max, max, 0.}), 1u);
    EXPECT_EQ(random.choose(std::array{0., 2., 0.}), 1u);
    EXPECT_THROW((void)random.choose({}), std::invalid_argument);
    EXPECT_THROW((void)random.choose(std::array{0., 0.}), std::invalid_argument);
    EXPECT_THROW((void)random.choose(std::array{1., -1.}), std::invalid_argument);
    EXPECT_THROW((void)random.choose(std::array{1., double(NAN)}), std::invalid_argument);
}

TEST(Sample, SparseAndDenseSubsetsMatchManualSwaps) {
    // Swap positions 0 and 8, then 1 and 1 + word[1] modulo 9.
    const auto second = 1 + 10704625043844097406ULL % 9;
    const auto selected = Sampler({}).subset(10, 2);
    EXPECT_EQ(selected, (std::vector<size_t>{8, second == 8 ? 0 : second}));
    auto all = Sampler({}).subset(1000, 1000);
    EXPECT_TRUE(std::ranges::equal(Sampler({}).subset(1000, 120), std::span(all).first(120)));
    std::ranges::sort(all);
    for (size_t i = 0; i < all.size(); ++i) {
        ASSERT_EQ(all[i], i);
    }
    EXPECT_TRUE(Sampler({}).subset(0, 0).empty());
    EXPECT_THROW((void)Sampler({}).subset(3, 4), std::invalid_argument);
    EXPECT_THROW((void)Sampler({}, {.population = 2}).subset(3, 1), std::length_error);
}

TEST(Sample, ExhaustionNeverSilentlyChangesTheWindow) {
    std::stop_source stop;
    Sampler random({}, {.attempts = 3, .stop = stop.get_token()});
    auto reject = [](Window) { return false; };
    auto failed = random.crop(8, 9, 4, 3, 3, reject);
    EXPECT_FALSE(failed.window);
    EXPECT_FALSE(failed.fallback);
    EXPECT_EQ(failed.attempts, 3u);
    const Window full{0, 0, 8, 9};
    auto fallback = random.crop(8, 9, 4, 3, 2, reject, full);
    EXPECT_EQ(fallback.window, full);
    EXPECT_TRUE(fallback.fallback);
    EXPECT_THROW((void)random.crop(8, 9, 4, 3, 4), std::length_error);
    EXPECT_THROW((void)random.crop(8, 9, 0, 1, 1), std::invalid_argument);
    EXPECT_THROW((void)random.crop(8, 9, 1, 1, 1, reject, Window{UINT32_MAX, 0, 1, 1}),
                 std::invalid_argument);
    stop.request_stop();
    EXPECT_THROW((void)random.word(), std::system_error);
}

} // namespace didpix::pipe

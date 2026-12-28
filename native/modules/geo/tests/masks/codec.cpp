#include <didpix/geo/masks.hpp>
#include <gtest/gtest.h>

#include <array>
#include <limits>
#include <stdexcept>

namespace {
using namespace didpix::geo;
using Pixels = std::vector<std::uint8_t>;

TEST(Codec, KnownCountsCrossRowsWithoutRestarting) {
    const Pixels data{1, 1, 0, 0, 0, 1, 0, 1, 1, 1, 1, 0};
    const Counts runs{0, 2, 3, 1, 1, 4, 1};
    EXPECT_EQ(encode({{4, 3}, data}), runs);
    Pixels out(14, 77);
    decode({{4, 3}, runs}, std::span(out).subspan(1, 12));
    EXPECT_EQ(out, (Pixels{77, 1, 1, 0, 0, 0, 1, 0, 1, 1, 1, 1, 0, 77}));
}

TEST(Codec, FullEmptyAndAlternatingHaveBoundedCounts) {
    EXPECT_EQ(encode({{3, 2}, Pixels(6, 1)}, 2), (Counts{0, 6}));
    EXPECT_EQ(encode({{3, 2}, Pixels(6, 0)}, 1), (Counts{6}));
    EXPECT_TRUE(encode({{0, 3}, {}}, 0).empty());
    EXPECT_NO_THROW(decode({{4, 0}, {}}, {}));
    const Pixels alternating{1, 0, 1, 0, 1, 0};
    EXPECT_EQ(encode({{3, 2}, alternating}, 7), (Counts{0, 1, 1, 1, 1, 1, 1}));
    EXPECT_THROW((void)encode({{3, 2}, alternating}, 6), std::length_error);
    EXPECT_THROW((void)encode({{3, 2}, Pixels(6, 2)}), std::invalid_argument);
}

TEST(Codec, InvalidStreamOrCapacityNeverWrites) {
    Pixels output(6, 91);
    for (const auto &bad :
         {Counts{2, 3}, Counts{3, 4}, Counts{1, 1, 0, 4}, Counts{1, UINT64_MAX, 6}}) {
        EXPECT_THROW(decode({{3, 2}, bad}, output), std::invalid_argument);
        EXPECT_THROW(decode({{3, 2}, bad}, {0, 0, 1, 1}, std::span(output).first(1)),
                     std::invalid_argument);
    }
    EXPECT_THROW(decode({{3, 2}, Counts{6}}, std::span(output).first(5)), std::invalid_argument);
    EXPECT_THROW(decode({{3, 2}, Counts{6}}, {UINT32_MAX, 0, 2, 1}, output), std::invalid_argument);
    EXPECT_THROW(decode({{3, 2}, Counts{6}}, {0, 1, 3, 2}, output), std::invalid_argument);
    EXPECT_THROW(decode({{3, 2}, Counts{6}}, {1, 1, 2, 1}, output), std::invalid_argument);
    EXPECT_EQ(output, Pixels(6, 91));
}

TEST(Codec, EveryWindowMatchesHandDrawnRows) {
    const Counts counts{0, 2, 3, 1, 1, 4, 1};
    const Pixels expected{1, 1, 0, 0, 0, 1, 0, 1, 1, 1, 1, 0};
    for (unsigned y = 0; y <= 3; ++y)
        for (unsigned x = 0; x <= 4; ++x)
            for (unsigned h = 0; h <= 3 - y; ++h)
                for (unsigned w = 0; w <= 4 - x; ++w) {
                    Pixels out(w * h);
                    decode({{4, 3}, counts}, {x, y, w, h}, out);
                    for (unsigned i = 0; i < h; ++i)
                        for (unsigned j = 0; j < w; ++j)
                            EXPECT_EQ(out[i * w + j], expected[(y + i) * 4 + x + j]);
                }
}

TEST(Codec, TinyViewportAtEndOfMaximumGrid) {
    constexpr auto m = UINT32_MAX;
    constexpr auto n = std::uint64_t{m} * m;
    const Counts counts{n - m - 1, 2, m - 2, 1};
    Pixels out(6);
    decode({{m, m}, counts}, {m - 3, m - 2, 3, 2}, out);
    EXPECT_EQ(out, (Pixels{0, 0, 1, 0, 0, 1}));
    EXPECT_THROW(decode({{m, m}, counts}, out), std::invalid_argument);
    EXPECT_NO_THROW(decode({{m, m}, counts}, {m, m, 0, 0}, {}));
}
} // namespace

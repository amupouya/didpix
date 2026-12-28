#include <didpix/raster/contours.hpp>
#include <gtest/gtest.h>
#include <algorithm>
#include <array>
#include <limits>
#include <random>

namespace {

using namespace didpix;
using raster::ContourBudget;
using raster::contours;

TEST(Contours, SparseFullWidthAndDistantRowsUseOnlyCorners) {
    constexpr auto m = std::numeric_limits<std::uint32_t>::max();
    mask::Runs r({m, m}, {{0, 0, 0, m}, {0, 1, 0, m}, {0, m - 1, m - 1, m}});
    auto p = contours(r, mask::full(r.shape()), {3, 8});
    ASSERT_EQ(p.size(), 2u);
    EXPECT_EQ(p[0].shell.size(), 4u);
    EXPECT_EQ(geo::signed_area(p[0].shell), 2. * m);
    EXPECT_EQ(geo::signed_area(p[1].shell), 1.);
    EXPECT_EQ(geo::measure(p).perimeter, 2. * m + 8);
}

TEST(Contours, NestedIslandHolesAndTileSeams) {
    const mask::Shape grid{9, 9, 3};
    std::vector<mask::Run> spans;
    for (unsigned y = 1; y <= 7; ++y) {
        if (y == 1 || y == 7) {
            spans.push_back({2, y, 1, 8});
        } else {
            spans.push_back({2, y, 1, 2});
            if (y == 4) {
                spans.push_back({2, y, 4, 5});
            }
            spans.push_back({2, y, 7, 8});
        }
    }
    const mask::Runs r(grid, spans);
    const auto t = mask::partition(r, {3, 2, 2}, {40, 60});
    const mask::Window w{{1, 1, 2}, {8, 8, 3}};
    const ContourBudget b{13, 12, 30};
    auto p = contours(t, w, b);
    EXPECT_EQ(p, contours(r, w, b));
    ASSERT_EQ(p.size(), 2u);
    ASSERT_EQ(p.front().holes.size(), 1u);
    EXPECT_EQ(geo::signed_area(p.front().shell), 49.);
    EXPECT_EQ(geo::signed_area(p.front().holes[0]), -25.);
    EXPECT_EQ(geo::signed_area(p.back().shell), 1.);
    EXPECT_EQ(geo::area(p), 25.);
    EXPECT_TRUE(geo::contains(p, {4.5, 4.5}));
    EXPECT_FALSE(geo::contains(p, {3.5, 4.5}));
    auto clipped = contours(t, {{3, 1, 2}, {8, 8, 3}}, b);
    ASSERT_EQ(clipped.size(), 2u);
    EXPECT_TRUE(clipped[0].holes.empty());
    EXPECT_EQ(geo::area(clipped), 16.);
    EXPECT_THROW((void)contours(t, w, {13, 12, 1}), std::length_error);
    EXPECT_THROW((void)contours(t, w, {12, 12, 30}), std::length_error);
    EXPECT_THROW((void)contours(t, w, {13, 11, 30}), std::length_error);
}

TEST(Contours, DiagonalContactsDependOnForegroundConnectivity) {
    const std::uint8_t separate[]{1, 0, 0, 1};
    auto p = contours(mask::dense(separate, {2, 2}), mask::rect(0, 0, 2, 2), {2, 8});
    ASSERT_EQ(p.size(), 2u);
    EXPECT_EQ(geo::area(p), 2.);
    const std::uint8_t pinned[]{0, 1, 1, 1, 0, 1, 1, 1, 1};
    p = contours(mask::dense(pinned, {3, 3}), mask::rect(0, 0, 3, 3), {4, 10});
    ASSERT_EQ(p.size(), 1u);
    ASSERT_EQ(p[0].holes.size(), 1u);
    EXPECT_EQ(geo::area(p), 7.);
}

TEST(Contours, DenseSignedStridesOnlyInspectRequestedPixels) {
    const std::array<std::uint8_t, 8> bytes{9, 0, 1, 9, 9, 0, 1, 9};
    mask::Dense input(std::span{bytes}, {1, 2, 4}, {8, 4, -1}, 3);
    auto p = contours(input, mask::rect(1, 0, 3, 2), {2, 4});
    EXPECT_EQ(geo::area(p), 2.);
    EXPECT_TRUE(geo::contains(p, {1.5, 1.5}));
    EXPECT_THROW((void)contours(input, mask::rect(0, 0, 4, 2), {8, 32}), std::invalid_argument);
    EXPECT_TRUE(contours(input, mask::rect(0, 0, 0, 2), {0, 0}).empty());
}

TEST(Contours, RejectVolumeInvalidWindowsAndCancellation) {
    const mask::Runs input({2, 3, 2});
    EXPECT_THROW((void)contours(input, mask::full(input.shape()), {}), std::invalid_argument);
    EXPECT_THROW((void)contours(input, mask::rect(1, 0, 0, 1), {}), std::invalid_argument);
    EXPECT_THROW((void)contours(input, mask::rect(0, 0, 3, 1), {}), std::out_of_range);
    std::stop_source stop;
    stop.request_stop();
    EXPECT_THROW((void)contours(input, mask::rect(0, 0, 1, 1), {}, stop.get_token()),
                 std::runtime_error);
}

// Independent oracle: count occupied cells and exposed unit sides. A geometry
// engine checks topology and classifies every center without using raster.fill.
void verify(const std::vector<std::uint8_t> &pixels, unsigned n) {
    const auto inside = [&](unsigned x, unsigned y) { return x < n && y < n && pixels[y * n + x]; };
    unsigned area = 0, perimeter = 0;
    std::vector<geo::Point2> centers;
    for (unsigned y = 0; y < n; ++y) {
        for (unsigned x = 0; x < n; ++x) {
            centers.push_back({x + .5, y + .5});
            if (!inside(x, y)) {
                continue;
            }
            ++area;
            perimeter +=
                4 - inside(x - 1, y) - inside(x + 1, y) - inside(x, y - 1) - inside(x, y + 1);
        }
    }
    auto p = contours(mask::dense(pixels, {n, n}), mask::rect(0, 0, n, n), {n * n, 4 * n * n});
    auto m = geo::measure(p);
    ASSERT_EQ(m.area, area);
    ASSERT_EQ(m.perimeter, perimeter);
    std::vector<geo::Location> locations(pixels.size());
    geo::locate(p, centers, locations);
    for (std::size_t i = 0; i < pixels.size(); ++i) {
        ASSERT_EQ(locations[i], pixels[i] ? geo::Location::inside : geo::Location::outside);
    }
}

TEST(Contours, AllThreeByThreePatternsAndSeededGrids) {
    std::vector<std::uint8_t> p(9);
    for (unsigned bits = 0; bits < 512; ++bits) {
        SCOPED_TRACE(bits);
        for (unsigned i = 0; i < 9; ++i) {
            p[i] = (bits >> i) & 1;
        }
        ASSERT_NO_FATAL_FAILURE(verify(p, 3));
    }
    std::mt19937 gen(9234);
    p.resize(17 * 17);
    for (unsigned k = 1; k < 40; ++k) {
        SCOPED_TRACE(k);
        for (auto &v : p) {
            v = gen() % 40 < k;
        }
        ASSERT_NO_FATAL_FAILURE(verify(p, 17));
    }
}

TEST(Contours, CheckerboardHonorsLimitsBeforeUnboundedOutput) {
    const mask::Shape shape{4096, 4096};
    std::vector<std::uint8_t> bytes(mask::cells(shape));
    for (unsigned i = 0; i < bytes.size(); ++i) {
        bytes[i] = (i ^ (i / 4096)) & 1;
    }
    auto input = mask::dense(bytes, shape);
    EXPECT_THROW((void)contours(input, mask::full(shape), {4096, 16384}), std::length_error);
    auto crop = contours(input, mask::rect(17, 19, 81, 83), {2048, 8192});
    ASSERT_EQ(crop.size(), 2048u);
    for (const auto &part : crop) {
        EXPECT_EQ(part.shell.size(), 4u);
    }
}

} // namespace

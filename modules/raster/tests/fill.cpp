#include <didpix/raster/fill.hpp>
#include <gtest/gtest.h>
#include <algorithm>
#include <cmath>
#include <limits>
#include <random>

namespace {

using namespace didpix;
using raster::Fill;

geo::Ring rect(double l, double t, double r, double b) {
    return {{l, t}, {r, t}, {r, b}, {l, b}};
}

TEST(Fill, HalfOpenTiesHolesAndReversedWinding) {
    geo::Polys p{{rect(.5, .5, 6.5, 4.5), {rect(1.5, 1.5, 3.5, 2.5)}}};
    const mask::Shape grid{8, 5};
    const mask::Runs expected(
        grid, {{0, 0, 0, 6}, {0, 1, 0, 1}, {0, 1, 3, 6}, {0, 2, 0, 6}, {0, 3, 0, 6}});
    EXPECT_EQ(Fill(p, grid, 8).runs(mask::full(grid), 5), expected);
    std::reverse(p[0].shell.begin(), p[0].shell.end());
    p[0].shell.push_back(p[0].shell.front());
    EXPECT_EQ(Fill(p, grid, 9).runs(mask::full(grid), 5), expected);
}

TEST(Fill, DiagonalTiesAndAdjacentFloatingValues) {
    const mask::Shape s{4, 4};
    const auto w = mask::full(s);
    geo::Polys p{{{{0, 0}, {4, 4}, {0, 4}}, {}}};
    EXPECT_EQ(Fill(p, s, 3).runs(w, 3),
              (mask::Runs(s, {{0, 1, 0, 1}, {0, 2, 0, 2}, {0, 3, 0, 3}})));
    p[0].shell[1].x = std::nextafter(4., 5.);
    EXPECT_EQ(Fill(p, s, 3).runs(w, 4),
              (mask::Runs(s, {{0, 0, 0, 1}, {0, 1, 0, 2}, {0, 2, 0, 3}, {0, 3, 0, 4}})));
    p[0].shell = rect(-20, -2, std::nextafter(.5, 1.), .51);
    EXPECT_EQ(Fill(p, s, 4).runs(w, 1), (mask::Runs(s, {{0, 0, 0, 1}})));
}

TEST(Fill, PreparedWindowsRetainGlobalIndicesAndIndependentOverlap) {
    const mask::Shape s{9, 7, 3};
    geo::Polys p{{rect(-1, -1, 4, 5), {}}, {rect(6, 1, 8, 7), {}}};
    Fill fill(p, s, 8);
    p.clear();
    const mask::Window queries[]{{{2, 3, 2}, {7, 4, 3}},
                                 {{3, 3, 0}, {6, 5, 1}},
                                 {{3, 3, 0}, {6, 5, 1}},
                                 {{0, 2, 2}, {0, 4, 3}}};
    auto result = fill.windows(queries, 6);
    ASSERT_EQ(result.size(), 4u);
    EXPECT_EQ(result[0], (mask::Runs(s, {{2, 3, 2, 4}, {2, 3, 6, 7}})));
    EXPECT_EQ(result[1], (mask::Runs(s, {{0, 3, 3, 4}, {0, 4, 3, 4}})));
    EXPECT_EQ(result[2], result[1]);
    EXPECT_EQ(result[3], mask::Runs(s));
    EXPECT_THROW((void)fill.windows(queries, 5), std::length_error);
}

TEST(Fill, SparseExtremesAndNarrowGap) {
    constexpr auto m = std::numeric_limits<std::uint32_t>::max();
    const mask::Shape s{m, m};
    geo::Polys p{
        {rect(-1, -1, 1.1, 1), {}}, {rect(1.3, 0, 2, 1), {}}, {rect(m - 2, m - 2, m, m), {}}};
    EXPECT_EQ(Fill(p, s, 12).runs(mask::full(s), 3),
              (mask::Runs(s, {{0, 0, 0, 2}, {0, m - 2, m - 2, m}, {0, m - 1, m - 2, m}})));
    EXPECT_EQ(Fill({}, s, 0).runs(mask::full(s), 0), mask::Runs(s));
    geo::Polys walls{{rect(0, 0, 1, m), {}}, {rect(m - 2, 0, m, m), {}}};
    EXPECT_EQ(Fill(walls, s, 8).runs(mask::rect(1, 0, m - 2, m), 0), mask::Runs(s));
    walls[0].shell[2].x = 2;
    walls[1].shell[3].x = m - 3;
    EXPECT_EQ(Fill(walls, s, 8).runs(mask::rect(2, 0, m - 3, m), 0), mask::Runs(s));
}

TEST(Fill, ExactSignsRecoverCentersLostInInterpolation) {
    // At this scale interpolating along x=y rounds all four crossings
    // to zero. The first covered center must still lie on the diagonal.
    constexpr double far = 0x1p60;
    const mask::Shape grid{4, 4};
    geo::Polys p{{{{-far, -far}, {far, far}, {far, -far}}, {}}};
    EXPECT_EQ(Fill(p, grid, 3).runs(mask::full(grid), 4),
              (mask::Runs(grid, {{0, 0, 0, 4}, {0, 1, 1, 4}, {0, 2, 2, 4}, {0, 3, 3, 4}})));
}

TEST(Fill, RejectInvalidGeometryWindowsBudgetsAndCancellation) {
    const mask::Shape s{5, 5, 2};
    geo::Polys p{{rect(0, 0, 3, 4), {}}};
    EXPECT_THROW((void)Fill(p, s, 3), std::length_error);
    Fill fill(p, s, 4);
    EXPECT_THROW((void)fill.runs(mask::full(s), 99), std::invalid_argument);
    EXPECT_THROW((void)fill.runs(mask::rect(0, 0, 6, 2), 1), std::out_of_range);
    EXPECT_THROW((void)fill.runs(mask::rect(2, 0, 1, 2), 1), std::invalid_argument);
    std::stop_source cancel;
    cancel.request_stop();
    EXPECT_THROW((void)fill.runs(mask::rect(0, 0, 1, 1), 1, cancel.get_token()),
                 std::runtime_error);
    EXPECT_THROW((void)Fill(p, s, 4, cancel.get_token()), std::runtime_error);
    std::swap(p[0].shell[1], p[0].shell[2]);
    EXPECT_THROW((void)Fill(p, s, 4), std::invalid_argument);
    p[0].shell[0].x = NAN;
    EXPECT_THROW((void)Fill(p, s, 4), std::invalid_argument);
}

TEST(Fill, CompareClippedBatchesToIndependentPointQueries) {
    std::mt19937 gen(741);
    std::uniform_real_distribution<double> jitter(-.2, .2);
    const mask::Shape grid{48, 37};
    std::vector<geo::Point2> points;
    for (unsigned y = 0; y < grid.height; ++y) {
        for (unsigned x = 0; x < grid.width; ++x) {
            points.push_back({x + .5, y + .5});
        }
    }
    std::vector<geo::Location> locations(points.size());
    for (int i = 0; i < 16; ++i) {
        geo::Ring shell;
        for (int k = 0; k < 40; ++k) {
            double a = 6.283185307179586 * k / 40;
            double radius = (k % 2 ? 26 : 9) + jitter(gen);
            shell.push_back({22 + radius * std::cos(a), 18 + radius * std::sin(a)});
        }
        geo::Polys p{{shell, {rect(20, 15, 24, 20)}}};
        geo::locate(p, points, locations);
        Fill fill(p, grid, 44);
        for (unsigned y = 0; y < grid.height; y += 6) {
            const auto end = std::min(y + 6, grid.height);
            auto out = fill.runs(mask::rect(2, y, 41, end), 256);
            for (auto row = y; row < end; ++row) {
                for (unsigned x = 2; x < 41; ++x) {
                    auto where = locations[row * grid.width + x];
                    ASSERT_NE(where, geo::Location::boundary);
                    ASSERT_EQ(out.occupied({x, row}), where == geo::Location::inside);
                }
            }
        }
    }
}

} // namespace

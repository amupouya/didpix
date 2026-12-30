#include <didpix/mask/tiles.hpp>
#include <gtest/gtest.h>

namespace {

using namespace didpix::mask;

TEST(Tiles, ClipsOwnershipAtEveryEdge) {
    const Runs source({7, 5, 3}, {{0, 0, 1, 7}, {2, 4, 0, 7}});
    const auto t = partition(source, {3, 3, 2}, {6, 6});
    ASSERT_EQ(t.size(), 6u);
    EXPECT_EQ(t.bounds({2, 1, 1}), (Window{{6, 3, 2}, {7, 5, 3}}));
    ASSERT_NE(t.find({2, 1, 1}), nullptr);
    EXPECT_EQ(*t.find({2, 1, 1}), (Runs({1, 2, 1}, {{0, 1, 0, 1}})));
    for (unsigned z = 0; z < 3; ++z) {
        for (unsigned y = 0; y < 5; ++y) {
            for (unsigned x = 0; x < 7; ++x) {
                EXPECT_EQ(t.occupied({x, y, z}), (z == 0 && y == 0 && x > 0) || (z == 2 && y == 4));
            }
        }
    }
    EXPECT_THROW((void)partition(source, {3, 3, 2}, {6, 5}), std::length_error);
    EXPECT_THROW((void)partition(source, {3, 3, 2}, {5, 6}), std::length_error);
}

TEST(Tiles, AtomicReplacementAndRemoval) {
    const Tile a{{0, 0}, Runs({2, 2}, {{0, 1, 1, 2}})};
    const Tile clear{{0, 0}, Runs({2, 2})};
    Tiles grid({3, 2}, {2, 2}, {a});
    EXPECT_THROW(grid.replace({clear, a}), std::invalid_argument);
    EXPECT_THROW(grid.replace({clear, {{1, 0}, Runs({2, 2})}}), std::invalid_argument);
    EXPECT_THROW(grid.replace({clear, {{2, 0}, Runs({1, 2})}}), std::out_of_range);
    std::stop_source cancel;
    cancel.request_stop();
    EXPECT_THROW(grid.replace({clear}, cancel.get_token()), std::runtime_error);
    EXPECT_TRUE(grid.occupied({1, 1}));
    grid.replace({clear});
    EXPECT_EQ(grid.size(), 0u);
    EXPECT_FALSE(grid.occupied({1, 1}));
    EXPECT_THROW((void)Tiles({3, 2}, {0, 1}), std::invalid_argument);
}

TEST(Tiles, SparseLookupNearUnsignedLimit) {
    const Shape s{UINT32_MAX, UINT32_MAX};
    const auto g =
        partition(Runs(s, {{0, UINT32_MAX - 1, UINT32_MAX - 4, UINT32_MAX}}), {256, 256}, {1, 1});
    unsigned visited = 0;
    g.visit(rect(0, 0, 100, 100), [&](Cell, const Runs &) { ++visited; });
    EXPECT_EQ(visited, 0u);
    g.visit(full(s), [&](Cell, const Runs &) { ++visited; });
    EXPECT_EQ(visited, 1u);
    EXPECT_TRUE(g.occupied({UINT32_MAX - 1, UINT32_MAX - 1}));
    EXPECT_THROW((void)g.bounds({UINT32_MAX, 1}), std::out_of_range);
}

TEST(Tiles, RangeVisitsSkipMissingRowsAndPlanes) {
    std::vector<Tile> values;
    for (unsigned z = 0; z < 5; ++z) {
        for (unsigned y = 0; y < 7; ++y) {
            for (unsigned x = 0; x < 11; ++x) {
                if ((x + y + z) % 3 == 0) {
                    values.push_back({{x, y, z}, Runs({1, 1}, {{0, 0, 0, 1}})});
                }
            }
        }
    }
    Tiles g({11, 7, 5}, {1, 1, 1}, std::move(values));
    std::vector<Cell> seen, want;
    g.visit({{3, 2, 1}, {8, 6, 4}}, [&](Cell key, const Runs &) { seen.push_back(key); });
    for (unsigned z = 1; z < 4; ++z) {
        for (unsigned y = 2; y < 6; ++y) {
            for (unsigned x = 3; x < 8; ++x) {
                if ((x + y + z) % 3 == 0) {
                    want.push_back({x, y, z});
                }
            }
        }
    }
    EXPECT_EQ(seen, want);
}

TEST(Tiles, RevisitedColumnsAndSlicesPreserveEveryFragment) {
    constexpr Shape shape{1031, 7, 5};
    std::vector<didpix::mask::Run> rows;
    for (unsigned z = 0; z < shape.depth; ++z) {
        for (unsigned y = 0; y < shape.height; ++y) {
            rows.push_back({z, y, 1, 3});
            rows.push_back({z, y, 4 + z, 1031 - y});
        }
    }
    const Runs source(shape, std::move(rows));
    const auto out = partition(source, {3, 3, 3}, {3000, 13000});
    for (unsigned z = 0; z < shape.depth; ++z) {
        for (unsigned y = 0; y < shape.height; ++y) {
            for (unsigned x = 0; x < shape.width; ++x) {
                EXPECT_EQ(out.occupied({x, y, z}),
                          (x >= 1 && x < 3) || (x >= 4 + z && x < 1031 - y));
            }
        }
    }
    std::stop_source stop;
    stop.request_stop();
    EXPECT_THROW((void)partition(source, {3, 3, 3}, {3000, 13000}, stop.get_token()),
                 std::runtime_error);
}

} // namespace

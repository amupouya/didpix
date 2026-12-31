#include "fixture.hpp"
#include <didpix/apps/autolabel/tiles.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::autolabel {
TEST(Tiles, CompleteOrderStableSuppressionAndUnresolvedContacts) {
    auto t = test::ticket();
    Tiles tiles(t, 10, 8, {6, 8, 2});
    auto row = [](size_t tile, size_t id, geo::XYXY box) {
        return predict::Region{{3, 2}, tile, id, {7, .75, 0}, box};
    };
    tiles.add(2, {row(2, 0, {4, 0, 6, 2}), row(2, 1, {5, 3, 7, 5}), row(2, 2, {8, 0, 10, 2})});
    EXPECT_THROW(tiles.add(2, {}), std::invalid_argument);
    EXPECT_THROW((void)std::move(tiles).finish(test::live(t)), std::domain_error);
    tiles.add(1, {row(1, 0, {4, 0, 6, 2}), row(1, 1, {3, 3, 5, 5}), row(1, 2, {0, 0, 2, 2})});
    auto result = std::move(tiles).finish(test::live(t));
    EXPECT_EQ(result.selected.selection.kept.size(), 5u);
    EXPECT_EQ(result.selected.selection.suppressed.at(0).removed, 3u);
    ASSERT_EQ(result.unresolved.size(), 1u);
    EXPECT_EQ(result.unresolved.front(), (std::pair<size_t, size_t>{1, 4}));
}

TEST(Tiles, Anchored8KAndEmptyLastWindow) {
    auto t = test::ticket();
    Tiles tiles(t, 8192, 4320, {1024, 1024, 128, 128});
    auto &windows = tiles.windows();
    EXPECT_EQ(windows[windows.size() - 1], (predict::Window{7168, 3296, 1024, 1024}));
    for (size_t i = 1; i <= windows.size(); ++i) {
        tiles.add(i, {});
    }
    EXPECT_TRUE(std::move(tiles).finish(test::live(t)).rows.empty());
}
} // namespace didpix::apps::autolabel

namespace didpix::apps::autolabel {
TEST(Tiles, CorrespondenceRequiredEvenForAdjacentMasks) {
    auto t = test::ticket();
    t.profile = std::make_shared<const Profile>(test::spec(Task::masks), *test::schema());
    auto make = [&](uint32_t x) {
        ann::Region region{mask::Runs({4, 1}, {{0, 0, x, x + 2}})};
        predict::Observation o{x,
                               x + 10,
                               {x, 0},
                               ann::Subject::instance,
                               {{7, .75, 0}},
                               {{3}, mask::Shape{4, 1}},
                               {{x, {x, 0}, 0, {3}, std::move(region)}}};
        return Evidence(t,
                        std::make_shared<const predict::Payload>(
                            t.pin.context, t.pin.context, t.profile->classes(), std::move(o)),
                        {0, {x + 1}});
    };
    auto a = make(0), b = make(2);
    EXPECT_THROW((void)stitch(a, b, 0, 1), std::invalid_argument);
    auto out = stitch(a, b, 17, 1);
    EXPECT_EQ(out.cells, mask::Runs({4, 1}, {{0, 0, 0, 4}}));
}
} // namespace didpix::apps::autolabel

namespace didpix::apps::autolabel {
TEST(Tiles, PolygonStorageIsBoundedAndFailedTileCanBeRetried) {
    auto t = test::ticket();
    auto s = test::spec();
    s.limits.output = sizeof(predict::Region) + sizeof(geo::Polygon);
    t.profile = std::make_shared<const Profile>(s, *test::schema());
    Tiles tiles(t, 4, 4, {4, 4});
    predict::Region r{{3, 2},
                      1,
                      0,
                      {7, .75, 0},
                      {0, 0, 4, 4},
                      {{{{0, 0}, {4, 0}, {4, 4}, {0, 4}}, {{{1, 1}, {1, 2}, {2, 2}, {2, 1}}}}}};
    EXPECT_THROW(tiles.add(1, {r}), std::length_error);
    tiles.add(1, {});
    EXPECT_TRUE(std::move(tiles).finish(test::live(t)).rows.empty());
}
} // namespace didpix::apps::autolabel

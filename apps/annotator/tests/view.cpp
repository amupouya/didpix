#include <didpix/apps/annotator/view.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::annotator {

TEST(View, CursorAtFourHundredPercentAndScrolledDrag) {
    auto v = View().zoom_at({10, 20}, 4);
    EXPECT_EQ(v.source({14, 22}), (geo::Point2{11, 20.5}));
    EXPECT_EQ(v.radius(8), 2);
    auto drag = Drag::begin(v, {14, 22});
    auto delta = drag.delta(v.pan({0, -40}), {18, -10});
    EXPECT_EQ(delta.x, 1);
    EXPECT_EQ(delta.y, 2);
}

TEST(View, CenterFitAndInvalidZoom) {
    auto v = View::fit({10, 10}, {20, 30}, {100, 100});
    EXPECT_EQ(v.screen({10, 10}), (geo::Point2{25, 0}));
    EXPECT_THROW((void)View(0), std::invalid_argument);
    EXPECT_THROW((void)v.radius(-1), std::invalid_argument);
}

} // namespace didpix::apps::annotator

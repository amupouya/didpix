#include <didpix/ann/visibility.hpp>
#include <gtest/gtest.h>
#include <stdexcept>

namespace didpix::ann {

TEST(Visibility, FourViewsOneObjectAndPinnedManualEvidence) {
    const ObjectKey object{1, 5};
    const Evidence seen{scene::Sight::visible, 9};
    const ViewKey focus{object, 2, 3, 7, 0};
    const Views v({{{object, 2, 1, 7, 0}, 0, {}, seen},
                   {{object, 2, 2, 7, 0}, 4, {}, seen},
                   {focus, 6, Override{Visibility::occluded, 22, 5}, seen},
                   {{object, 2, 4, 7, 0}, {}}});
    for (auto &row : v.rows()) {
        EXPECT_EQ(row.key.object, object);
    }
    EXPECT_EQ(resolve(v.rows()[0], 9).source, VisibilitySource::projection);
    EXPECT_EQ(resolve(v.rows()[1], 10).state, Visibility::unknown);
    EXPECT_TRUE(resolve(v.rows()[3], 9).missing);
    auto gap = v.refresh(focus, {}, {});
    EXPECT_TRUE(resolve(gap, 9).missing);
    const auto changed = v.refresh(focus, 6, Evidence{scene::Sight::behind, 10});
    EXPECT_EQ(resolve(changed, 10).state, Visibility::occluded);
    EXPECT_EQ(changed.authored->author, 22u);
    EXPECT_TRUE(resolve(*v.find(focus), 10).stale);
    EXPECT_EQ(v.find(focus)->projection->calibration, 9u);
}

TEST(Visibility, LandmarkScopeAndUnknownEvidence) {
    Observation a{{{1, 1}, 2, 3, 4, 5, 0}, 7, {}, Evidence{scene::Sight::horizon, 0}};
    EXPECT_EQ(resolve(a, 0).state, Visibility::unknown);
    EXPECT_THROW((void)Views({a, a}), std::invalid_argument);
    Observation b = a;
    b.key.landmark.reset();
    const Views v({a, b});
    EXPECT_NE(v.find(a.key), v.find(b.key));
    EXPECT_THROW((void)v.refresh(a.key, {}, a.projection), std::invalid_argument);
}

} // namespace didpix::ann

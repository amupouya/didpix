#include <didpix/apps/evaluator/detect.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::evaluator {

TEST(Detect, CountEmptyImagesAndIgnoredCrowds) {
    data::Ref a{{1, 4}, 1}, b{{2, 4}, 1};
    Roster roster({}, eval::Split::test, {{a, 1, 1}, {b, 1, 1}});
    Object one{a, 1, 4, geo::XYXY{0, 0, 2, 2}}, two{a, 2, 4, geo::XYXY{4, 0, 5, 1}};
    Object half{a, 7, 4, geo::XYXY{0, 0, 1, 2}};
    Evidence e(roster, {{}, {4}}, {{}, {a, b}, {{one, .9}, {two, .7}}},
               {{}, {a, b}, {{half}, {two, eval::Use::crowd}}});
    Detection d(e);
    EXPECT_EQ(d.matches().samples, 2u);
    EXPECT_EQ(d.matches().counts, (eval::Counts{1, 0, 0}));
    EXPECT_EQ(d.matches().events.at(1).status, eval::Status::ignored);
    EXPECT_EQ(d.mean_overlap().value, .5);
    EXPECT_EQ(d.rates().iou.value, 1);
    EXPECT_EQ(d.source(0).ref, a);
    EXPECT_THROW((void)Detection(e, {.output = 1}), std::length_error);
}

TEST(Detect, DisjointHeightsKeepTheirFootprint) {
    data::Ref a{{1, 1}, 2};
    Roster r({}, eval::Split::test, {{a, 1, 7}});
    eval::Solid low{{1}, {{0, 0, 0}, {2, 2, 2}}}, high = low;
    high.box.center.z = 3;
    auto run = [&](Geometry kind) {
        Protocol p{{}, {4}, kind, {}, geo::Frame{1}};
        return Detection(
            Evidence(r, p, {{}, {a}, {{{a, 1, 4, low}, 1}}}, {{}, {a}, {{{a, 3, 4, high}}}}));
    };
    auto volume = run(Geometry::volume), top = run(Geometry::bird_eye);
    EXPECT_EQ(volume.matches().counts, (eval::Counts{0, 1, 1}));
    EXPECT_EQ(volume.mean_overlap().reason, eval::Missing::no_matches);
    EXPECT_EQ(top.matches().counts.tp, 1u);
}

TEST(Detect, RotatedPolygonAndSparseInstanceOverlap) {
    data::Ref a{{1, 1}, 2};
    auto check = [&](Geometry g, Region region) {
        Object o{a, 1, 2, std::move(region)};
        Detection d(Evidence(Roster({}, eval::Split::test, {{a, 1, 1}}), {{}, {2}, g},
                             {{}, {a}, {{o, 1}}}, {{}, {a}, {{o}}}));
        EXPECT_EQ(d.mean_overlap().value, 1);
    };
    check(Geometry::rotated, geo::OBB{0, 0, 2, 4, 0});
    check(Geometry::polygon, geo::Polys{{{{0, 0}, {2, 0}, {2, 2}, {0, 2}}, {}}});
    check(Geometry::mask, mask::Runs({2, 2}, {{0, 0, 0, 1}}));
    check(Geometry::voxels, mask::Runs({2, 2, 3}, {{1, 0, 0, 2}}));
}

} // namespace didpix::apps::evaluator

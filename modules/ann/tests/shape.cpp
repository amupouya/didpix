#include <didpix/ann/shape.hpp>
#include <gtest/gtest.h>
#include <array>
#include <stdexcept>

namespace didpix::ann {

TEST(Shape, BoundedHitIndexPreservesHolesAndInstanceOverlap) {
    geo::Polys poly{{{{0, 0}, {10, 0}, {10, 10}, {0, 10}}, {{{3, 3}, {7, 3}, {7, 7}, {3, 7}}}}};
    const Space s{1};
    const std::vector<Attachment> a{{1, {0, 1}, 2, s, poly},
                                    {2, {0, 1}, 2, s, geo::XYXY{0, 0, 8, 8}},
                                    {3, {1, 0}, 0, s, Region{mask::Runs({10, 10}, {{0, 5, 4, 6}})}},
                                    {4, {1, 0}, 0, s, Line{{0, 0}, {10, 10}}}};
    validate_layer(a, 0);
    for (const auto &item : a) {
        EXPECT_TRUE(validate(item, {s, mask::Shape{10, 10}}));
    }
    ShapeIndex index(a);
    EXPECT_EQ(index.hit({5, 5}, 0, 4, 4), (std::vector<std::size_t>{1, 2, 3}));
    EXPECT_EQ(index.hit({1, 2}, 0, 4, 4), (std::vector<std::size_t>{0, 1}));
    EXPECT_THROW((void)index.hit({5, 5}, 0, 1, 4), std::length_error);
    EXPECT_THROW((void)index.hit({5, 5}, 0, 4, 2), std::length_error);
    EXPECT_FALSE(validate(a[0], {s, mask::Shape{9, 9}}));
}

TEST(Shape, PanopticRequiresSeparateSegmentsAndCells) {
    const Region r{mask::Runs({4, 1}, {{0, 0, 0, 2}}), MaskKind::panoptic, 1};
    Attachment items[]{{1, {1, 0}, 0, {1}, r}, {2, {2, 0}, 0, {1}, r}};
    EXPECT_THROW(validate_layer(items, 2), std::invalid_argument);
    auto &b = std::get<Region>(items[1].geometry);
    b.segment = 2;
    EXPECT_THROW(validate_layer(items, 2), std::invalid_argument);
    b.cells = mask::Runs({4, 1}, {{0, 0, 2, 4}});
    validate_layer(items, 2);
    EXPECT_THROW(validate_layer(items, 1), std::length_error);
}

TEST(Shape, OriginalElementIdentityAndExplicitLoss) {
    const Space s{3, SpaceKind::physical, scene::Source{1, 2, 3}, 4, geo::Frame{5, .001}};
    const Elements ids(*s.view, Element::face, std::vector<std::uint64_t>{4, UINT64_MAX, 9});
    Attachment a{7, {1, 3}, 8, s, Selection{Element::face, {4, UINT64_MAX}}};
    EXPECT_TRUE(validate(a, {s, {}, nullptr, &ids}));
    EXPECT_EQ(lost(std::get<Selection>(a.geometry).ids, std::array<std::uint64_t, 1>{4}, 1),
              (std::vector<std::uint64_t>{UINT64_MAX}));
    std::get<Selection>(a.geometry).kind = Element::point;
    EXPECT_THROW((void)validate(a, {s, {}, nullptr, &ids}), std::invalid_argument);
    a.geometry = geo::Cuboid{{1, 2, 3}, {2, 3, 4}};
    EXPECT_TRUE(validate(a, {s}));
    a.geometry = Region{mask::Runs({1, 2, 3}), MaskKind::volume};
    EXPECT_TRUE(validate(a, {s, mask::Shape{1, 2, 3}}));
}

TEST(Shape, RequiredLandmarkAndCalibrationAreChecked) {
    const Skeleton points({{9, "tip", {}, true}, {1, "base"}});
    Attachment a{
        1, {1, 0}, 0, {8, SpaceKind::centers, scene::Source{7, 1, 2}, 10}, Joints2{{1, {.25, 2}}}};
    const ShapeSource input{a.space, mask::Shape{10, 10}, &points};
    EXPECT_THROW((void)validate(a, input), std::invalid_argument);
    std::get<Joints2>(a.geometry).push_back({9, {0., 0.}});
    EXPECT_TRUE(validate(a, input));
    a.space.calibration = 11;
    EXPECT_THROW((void)validate(a, input), std::invalid_argument);
}

} // namespace didpix::ann

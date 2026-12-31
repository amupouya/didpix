#include "fixture.hpp"
#include <didpix/apps/autolabel/spatial.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::autolabel {
namespace {
Ticket spatial(Task task) {
    auto t = test::ticket();
    t.profile = std::make_shared<const Profile>(test::spec(task), *test::schema());
    t.pin.source.sensor = scene::Source{1, 2, 3};
    return t;
}

TEST(Spatial, ReorderedPointIdsAndConflicts) {
    auto t = spatial(Task::elements);
    ann::Elements domain({1, 2, 3}, ann::Element::point, std::vector<uint64_t>{4, 70, 21});
    predict::Label rows[] = {{70, {7, .5, 0}}, {4, {9, .6, 1}}, {21, {7, .9, 0}}};
    auto groups = group(t, domain, ann::Element::point, rows);
    EXPECT_EQ(groups.at(7).selection.ids, (std::vector<uint64_t>{70, 21}));
    EXPECT_DOUBLE_EQ(groups.at(7).scores.back().value, .9);
    rows[2].id = 4;
    EXPECT_THROW((void)group(t, domain, ann::Element::point, rows), std::invalid_argument);
}

TEST(Spatial, InvalidDepthUnknownVoxelsAndAuthoredVisibility) {
    auto t = spatial(Task::masks);
    uint16_t values[] = {300, 0, 500};
    scene::Depth d{{1, 2, 3},
                   {std::as_bytes(std::span(values)), tensor::DType::u16, tensor::Layout({1, 3})},
                   scene::Metric{.001}};
    mask::Runs r({3, 1}, {{0, 0, 0, 3}});
    auto support = depth(t, d, r);
    EXPECT_EQ(support.valid, 2u);
    EXPECT_EQ(support.unknown, 1u);
    ann::Observation view{
        {{1, 0}, 1, 2, 0, 10}, {}, ann::Override{ann::Visibility::occluded, 1, 1}};
    std::optional<scene::Id> absent;
    auto display = linked(t, {&view, 1}, {&absent, 1}).at(0);
    EXPECT_TRUE(display.missing);
    EXPECT_EQ(display.state, ann::Visibility::occluded);
    scene::Volume v({1, 2, 3}, {4}, geo::Grid3({3, 1, 1}, {10, 20, 30}, {2, 4, 6}), {},
                    scene::Occupancy{mask::Runs({3, 1}, {{0, 0, 1, 3}}), mask::Runs({3, 1})});
    auto a = volume(spatial(Task::voxels), v, r);
    EXPECT_EQ(a.support.unknown, 1u);
    EXPECT_EQ(a.grid.center({1, 0, 0}), (geo::Point3{13, 22, 33}));
}
} // namespace
} // namespace didpix::apps::autolabel

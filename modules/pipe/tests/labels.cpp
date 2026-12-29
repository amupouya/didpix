#include <didpix/pipe/labels.hpp>
#include <gtest/gtest.h>
#include <algorithm>

namespace didpix::pipe {

namespace {

ann::Attachment shape(ann::Geometry geometry, uint64_t id = 1) {
    return {id, {id, 3}, 4, {7}, std::move(geometry)};
}

std::vector<uint64_t> dropped(const std::vector<Verdict> &verdicts) {
    std::vector<uint64_t> result;
    for (const auto &item : verdicts) {
        if (item.decision.action == ann::Action::drop) {
            result.push_back(item.witness.object.id);
        }
    }
    return result;
}

} // namespace

TEST(Labels, TwelveObjectsReuseVisibilityAcrossPolicies) {
    constexpr std::array left{2., 4., 6., 8., 10., 12., 14., 16., 24., 26., 28., 30.};
    std::vector<ann::Attachment> shapes;
    for (size_t i = 0; i < left.size(); ++i) {
        shapes.push_back(shape(geo::XYXY{left[i], 10. * i, left[i] + 10, 10. * i + 10}, i + 1));
    }
    std::vector<Label> input;
    const Anchor anchor{4, {0, 17}, true};
    for (const auto &item : shapes) {
        input.push_back({{5, 3}, item, 2, anchor});
    }
    const auto output = labels(input, crop_map({100, 120}, {30, 120}, 0, 0));
    ASSERT_EQ(output.size(), 12u);
    constexpr std::array fractions{1., 1., 1., 1., 1., 1., 1., 1., .6, .4, .2, 0.};
    for (size_t i = 0; i < output.size(); ++i) {
        EXPECT_EQ(output[i].evidence.visibility, fractions[i]);
        EXPECT_EQ(output[i].evidence.size, 100 * fractions[i]);
    }
    EXPECT_FALSE(output.back().geometry);
    EXPECT_EQ(output.back().evidence.witness.anchor, anchor);
    EXPECT_EQ(std::get<geo::XYXY>(shapes.back().geometry).x2, 40);
    const ann::Schema schema(1, {{2, "car"}});
    const ann::Policy strict(7, schema, {{2, ann::Action::drop, .7}});
    const ann::Policy relaxed(8, schema, {{2, ann::Action::drop, .4}});
    EXPECT_EQ(dropped(evaluate(output, 1, strict)), (std::vector<uint64_t>{9, 10, 11, 12}));
    const auto updated = evaluate(output, 1, relaxed);
    EXPECT_EQ(dropped(updated), (std::vector<uint64_t>{11, 12}));
    EXPECT_EQ(updated[9].policy, 8u);
    EXPECT_EQ(updated[10].decision.reason, ann::Reason::visibility);
    EXPECT_THROW((void)evaluate(output, 0, strict), std::invalid_argument);
}

TEST(Labels, DegenerateInputHasNoVisibilityEvidence) {
    auto empty = shape(geo::XYXY{4, 5, 4, 8});
    std::array input{Label{{}, empty, 2}};
    const auto crop = crop_map({10, 10}, {5, 5}, 0, 0);
    auto result = labels(input, crop);
    EXPECT_FALSE(result[0].evidence.visibility);
    const ann::Schema schema(1, {{2, "car"}});
    const ann::Policy policy(1, schema, {{2, ann::Action::drop, .5}});
    EXPECT_EQ(evaluate(result, 1, policy)[0].decision.action, ann::Action::review);
    EXPECT_THROW((void)labels(input, crop, nullptr, {.shapes = 0}), std::length_error);
    std::stop_source stop;
    stop.request_stop();
    EXPECT_THROW((void)labels(input, crop, nullptr, {.stop = stop.get_token()}), std::system_error);
}

TEST(Labels, PolygonHolesRotatedCornersAndDisconnectedLines) {
    auto polygon = shape(
        geo::Polys{{{{0, 0}, {10, 0}, {10, 10}, {0, 10}}, {{{2, 2}, {2, 4}, {4, 4}, {4, 2}}}}});
    auto oriented = shape(geo::OBB{3, 4, 2, 2, .3});
    auto path = shape(ann::Line{{2, 1}, {9, 1}, {9, 7}, {2, 7}});
    std::array input{Label{{}, polygon, 2}, Label{{}, oriented, 2}, Label{{}, path, 2}};
    auto result = labels(input, crop_map({10, 10}, {6, 10}, 0, 0));
    EXPECT_EQ(result[0].evidence.size, 56);
    EXPECT_DOUBLE_EQ(*result[0].evidence.visibility, 56. / 96.);
    EXPECT_EQ(std::get<geo::Polys>(*result[0].geometry).front().holes.size(), 1u);
    EXPECT_TRUE(std::holds_alternative<geo::Polys>(*result[1].geometry));
    EXPECT_EQ(result[1].evidence.visibility, 1.);
    ASSERT_EQ(result[2].fragments.size(), 1u);
    EXPECT_EQ(result[2].fragments.front().front(), (geo::Point2{6, 7}));
    EXPECT_THROW((void)labels(input, crop_map({10, 10}, {6, 10}, 0, 0), nullptr, {.vertices = 7}),
                 std::length_error);
}

TEST(Labels, MirroredJointIDsUseSkeletonPairs) {
    ann::Skeleton skeleton({{1, "left", 2}, {2, "right", 1}});
    auto joints = shape(ann::Joints2{{1, {1, 2}}, {2, {12, 3}}});
    const geo::Extent2 size{10, 10};
    auto rows = labels(std::array{Label{{}, joints, 1}}, {size, size, geo::flip(size, true, false)},
                       &skeleton);
    const auto &visible = std::get<ann::Joints2>(*rows[0].geometry);
    ASSERT_EQ(visible.size(), 1u);
    EXPECT_EQ(visible[0].id, 2u);
    EXPECT_EQ(visible[0].point, (geo::Point2{9, 2}));
    EXPECT_EQ(rows[0].outside, (std::vector<ann::LandmarkId>{1}));
}

TEST(Labels, CropAndReflectPreserveMaskIdentity) {
    auto mask = shape(ann::Region{mask::Runs({4, 2}, {{0, 0, 1, 4}}), ann::MaskKind::panoptic, 44});
    const Label label{{1, 4}, mask, 1};
    auto result = label_mask(label, crop_map({4, 2}, {2, 2}, 1, 0));
    EXPECT_EQ(result.evidence.visibility, 2. / 3.);
    const auto &region = std::get<ann::Region>(*result.geometry);
    EXPECT_EQ(region.segment, 44u);
    EXPECT_TRUE(region.cells.occupied({0, 0, 0}));
    auto flip = label_mask(label, {{4, 2}, {4, 2}, geo::flip({4, 2}, true, false)});
    const auto &cells = std::get<ann::Region>(*flip.geometry).cells;
    EXPECT_TRUE(cells.occupied({0, 0, 0}));
    EXPECT_FALSE(cells.occupied({3, 0, 0}));
}

} // namespace didpix::pipe

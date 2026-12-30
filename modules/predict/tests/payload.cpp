#include <didpix/predict/payload.hpp>
#include <gtest/gtest.h>
#include <array>

namespace didpix::predict {
namespace {
constexpr ann::EditLimits limits{{1, 16, 16, 128, 8}, 100, 100, 1 << 20};
const ann::Context context{42, 3, 5, 1, 6, 7, 8, 9};
const auto schema = std::make_shared<const ann::Schema>(
    1, std::vector<ann::Class>{{7, "cat"}, {9, "dog"}}, ann::Cardinality{1, 2});
const Classes classes(*schema, {{7}, {9}}, Activation::probability);
const ann::Space planar{3};
const ann::Space physical{3, ann::SpaceKind::physical, scene::Source{1, 2, 3}, 4,
                          geo::Frame{5, .001}};

Observation observation(ann::Geometry geometry, ann::ShapeSource source) {
    return {11,
            12,
            {4, 0},
            ann::Subject::instance,
            {{7, .75, 0}},
            source,
            {{8, {4, 0}, 0, source.space, std::move(geometry)}}};
}

// The explicit human gesture is outside predict. Do not copy model state into the document
// until a human chooses the exact payload or supplies a correction.
ann::Batch accept(const Payload &p, std::optional<ann::Record> correction = {}) {
    auto result = correction ? std::move(*correction) : p.record();
    result.object.layer = ann::Layer::annotation;
    result.object.origin = ann::Origin::human;
    const auto &c = p.proposal()->candidate();
    const auto id = result.object.key.id;
    const auto action = correction ? ann::Disposition::edited : ann::Disposition::accepted;
    return {2,
            "human decision",
            {{id, {}, std::move(result)}},
            {{c.id, c.context, {action, 1, 3, "confirmed"}, id, p.proposal()}}};
}

void check_record(const Payload &p, auto check) {
    ann::Document doc(schema, 2, limits);
    ASSERT_EQ(p.record().object.layer, ann::Layer::suggestion);
    EXPECT_THROW((void)doc.preview({2, "automatic", {{4, {}, p.record()}}}), std::invalid_argument);
    auto edit = doc.preview(accept(p));
    EXPECT_FALSE(doc.find(4));
    doc.publish(edit, 2);
    ASSERT_NE(doc.find(4), nullptr);
    check(*doc.find(4));
    EXPECT_EQ(doc.proposal(11).history().front().result, doc.find(4)->object.key);
    doc.publish(edit, 3, ann::Direction::undo);
    EXPECT_FALSE(doc.find(4));
    EXPECT_THROW((void)doc.proposal(11), std::out_of_range);
    doc.publish(edit, 4, ann::Direction::redo);
    check(*doc.find(4));
    EXPECT_EQ(p.proposal()->state(), ann::Disposition::suggested);
}

TEST(Payload, ExactRegionIncludesHolesAndRejectsSubstitution) {
    const geo::Polys outline{
        {{{0, 0}, {8, 0}, {8, 8}, {0, 8}}, {{{2, 2}, {2, 3}, {3, 3}, {3, 2}}}}};
    Region region{{1, 2}, 0, 3, {7, .75, 0}, {0, 0, 8, 8}, outline};
    const FrameRef frame{1, 2, 4, 50};
    auto items =
        suggest_regions(context, context, classes, frame, {&region, 1}, std::array<size_t, 1>{0},
                        std::array{RegionId{0, 11, 12}}, ann::Rejections({}));
    auto &item = items.items.at(0);
    auto bind = [&](uint64_t id) {
        return Payload(item, context, frame, id, {4, 0}, 8, {planar, mask::Shape{8, 8}});
    };
    check_record(bind(12), [&](const auto &r) {
        EXPECT_EQ(std::get<geo::Polys>(r.shapes.at(0).get().geometry), outline);
    });
    EXPECT_THROW((void)bind(13), std::invalid_argument);
    region.outline[0].holes.clear();
    item.region = std::make_shared<const Region>(region);
    EXPECT_THROW((void)bind(12), std::invalid_argument);
    item.region.reset();
    EXPECT_THROW((void)bind(12), std::domain_error);
}

TEST(Payload, CorrectingAnOrientedBoxPreservesTheOriginalAndNegativeCoverage) {
    geo::OBB box{5, 5, 4, 2, .75};
    Payload p(context, context, classes, observation(box, {planar}));
    check_record(p, [&](const auto &r) {
        EXPECT_EQ(std::get<geo::OBB>(r.shapes.at(0).get().geometry), box);
    });
    ann::Document doc(schema, 2, limits, {}, {}, {{{42, {7}}, ann::Examination::negative}});
    EXPECT_THROW((void)doc.preview(accept(p)), std::invalid_argument);
    EXPECT_EQ(doc.head(), 2u);
    auto corrected = p.record();
    corrected.object.labels = {{9}};
    doc.publish(doc.preview(accept(p, corrected)), 2);
    EXPECT_EQ(doc.proposal(11).state(), ann::Disposition::edited);
    EXPECT_EQ(doc.find(4)->object.labels.front().id, 9u);
    EXPECT_EQ(p.record().object.labels.front().id, 7u);
    EXPECT_EQ(p.proposal()->candidate().confidence, .75);
}

TEST(Payload, MaskSemanticsAreNotInterchangeable) {
    std::vector<ann::Proposal> rejected;
    for (auto kind : {ann::MaskKind::semantic, ann::MaskKind::instance, ann::MaskKind::panoptic,
                      ann::MaskKind::depth, ann::MaskKind::volume}) {
        const mask::Shape size{4, 2, kind == ann::MaskKind::volume ? 2u : 1u};
        ann::Space space = size.depth == 2 ? physical : planar;
        if (kind == ann::MaskKind::depth) {
            space.view = scene::Source{1, 2, 3};
        }
        ann::Region mask{mask::Runs(size, {{size.depth - 1, 1, 1, 3}}), kind};
        if (kind == ann::MaskKind::panoptic) {
            mask.segment = 99;
        }
        Payload p(context, context, classes, observation(mask, {space, size}));
        EXPECT_FALSE(ann::Rejections(rejected).suppress(p.proposal()->candidate()));
        rejected.push_back(
            p.proposal()->decide(context, {ann::Disposition::rejected, 1, 4, "wrong"}));
        check_record(p, [&](const auto &r) {
            const auto &actual = std::get<ann::Region>(r.shapes.at(0).get().geometry);
            EXPECT_EQ(actual.cells, mask.cells);
            EXPECT_EQ(actual.kind, kind);
            EXPECT_EQ(actual.segment, mask.segment);
        });
    }
}

TEST(Payload, OriginalPointAndMeshIdsAndCalibratedCuboidsSurvive) {
    for (auto kind : {ann::Element::point, ann::Element::vertex, ann::Element::face}) {
        const ann::Elements source(*physical.view, kind, std::vector<uint64_t>{4, 81, 999});
        ann::Selection selection{kind, {4, 999}};
        Payload p(context, context, classes,
                  observation(selection, {physical, {}, nullptr, &source}));
        check_record(p, [&](const auto &r) {
            const auto &s = std::get<ann::Selection>(r.shapes.at(0).get().geometry);
            EXPECT_EQ(s.ids, selection.ids);
            EXPECT_EQ(s.kind, kind);
        });
    }
    const geo::Cuboid box{{1, 2, 3}, {4, 5, 6}, geo::axis_angle({0, 0, 1}, .75)};
    Payload p(context, context, classes, observation(box, {physical}));
    check_record(p, [&](const auto &r) {
        const auto &shape = r.shapes.at(0).get();
        EXPECT_EQ(shape.space, physical);
        const auto &b = std::get<geo::Cuboid>(shape.geometry);
        EXPECT_EQ(b.rotation.quaternion(), box.rotation.quaternion());
        EXPECT_EQ(b.center, box.center);
        EXPECT_EQ(b.size, box.size);
    });
}

TEST(Payload, ClassificationSkeletonAndTrackDoNotInventGeometry) {
    Observation o{11, 12, {4, 0}, ann::Subject::sample, {{7, .75, 0}, {9, .5, 1}}, {planar}};
    check_record(Payload(context, context, classes, o), [](const auto &r) {
        EXPECT_EQ(r.object.labels.at(1).confidence, .5);
        EXPECT_TRUE(r.shapes.empty());
    });
    ann::Skeleton skeleton({{91, "nose"}});
    auto two = o;
    two.subject = ann::Subject::instance;
    two.source = {planar, {}, &skeleton};
    std::vector<Landmark<geo::Point2>> points{{91, geo::Point2{2, 1}, .875}};
    two.pose = PoseEvidence{8, points};
    Payload result(context, context, classes, two);
    ASSERT_NE(result.pose(), nullptr);
    EXPECT_EQ(std::get<0>(result.pose()->points).at(0).confidence, .875);
    EXPECT_EQ(result.scores()[1].channel, 1u);
    check_record(result, [](const auto &r) {
        EXPECT_EQ(std::get<ann::Joints2>(r.shapes.at(0).get().geometry).front().id, 91u);
    });
    std::get<0>(two.pose->points).front().point.reset();
    EXPECT_THROW(Payload(context, context, classes, two), std::domain_error);
    auto three = two;
    three.source = {physical, {}, &skeleton};
    three.pose =
        PoseEvidence{8, std::vector<Landmark<geo::Point3>>{{91, geo::Point3{4, 2, 1}, .75}}};
    check_record(Payload(context, context, classes, three), [](const auto &r) {
        EXPECT_EQ(std::get<ann::Joints3>(r.shapes.at(0).get().geometry).front().point.z, 1);
    });
    auto key = std::make_shared<const ann::Attachment>(
        ann::Attachment{8, {4, 0}, 0, planar, geo::XYXY{0, 0, 1, 1}});
    o.subject = ann::Subject::instance;
    o.track = std::make_shared<const ann::Track>(
        10, 4,
        std::vector<ann::Keyframe>{{{2, 17}, 100, key, ann::Visibility::occluded, false, true}});
    check_record(Payload(context, context, classes, o), [&](const auto &r) {
        ASSERT_TRUE(r.track);
        EXPECT_EQ(r.track->keys().front().tick, 100);
        EXPECT_EQ(r.track->keys().front().visibility, ann::Visibility::occluded);
        EXPECT_EQ(r.track->keys().front().shape, key);
    });
}

TEST(Payload, ExtendingAnExistingTrackRetainsTheLockedHumanAnchor) {
    auto original = std::make_shared<const ann::Attachment>(
        ann::Attachment{8, {4, 0}, 0, planar, geo::XYXY{0, 0, 1, 1}});
    ann::Keyframe anchor{{2, 17}, 100, original, ann::Visibility::visible, true, false};
    std::vector<ann::Keyframe> keys{anchor};
    ann::Record before{ann::Object{{4, 0}, 42, 1, {{7}}}};
    before.track = std::make_shared<const ann::Track>(10, 4, keys);
    ann::Document doc(schema, 2, limits, {before});
    auto live = context;
    live.target = before.object.key;
    keys.push_back({{2, 24},
                    142,
                    std::make_shared<const ann::Attachment>(
                        ann::Attachment{9, {4, 1}, 0, planar, geo::XYXY{2, 0, 3, 1}}),
                    ann::Visibility::visible,
                    false,
                    true});
    Observation extension{11, 12, {4, 1}, ann::Subject::instance, {{7, .75, 0}}, {planar}};
    extension.track = std::make_shared<const ann::Track>(10, 4, keys);
    auto request = accept(Payload(live, live, classes, extension));
    request.changes.front().expected = 0;
    auto edit = doc.preview(request);
    keys[0].locked = false;
    request.changes.front().replacement->track = std::make_shared<const ann::Track>(10, 4, keys);
    EXPECT_THROW((void)doc.preview(request), std::invalid_argument);
    doc.publish(edit, 2);
    ASSERT_EQ(doc.find(4)->track->keys().size(), 2u);
    EXPECT_EQ(doc.find(4)->track->keys().front().shape, original);
    EXPECT_EQ(doc.find(4)->track->keys().back().tick, 142);
    doc.publish(edit, 3, ann::Direction::undo);
    EXPECT_EQ(doc.find(4)->track, before.track);
    doc.publish(edit, 4, ann::Direction::redo);
    EXPECT_TRUE(doc.find(4)->track->keys().front().locked);
}

TEST(Payload, OverlappingPanopticCellsFailBeforePublication) {
    const mask::Shape size{4, 1};
    const mask::Runs pixels(size, {{0, 0, 1, 3}});
    auto input = observation(ann::Region{pixels, ann::MaskKind::panoptic, 1}, {planar, size});
    input.shapes.push_back({9, {4, 0}, 0, planar, ann::Region{pixels, ann::MaskKind::panoptic, 2}});
    EXPECT_THROW(Payload(context, context, classes, input), std::invalid_argument);
}

TEST(Payload, RefusesStaleMissingAndUnboundedInputs) {
    auto o = observation(geo::XYXY{0, 0, 1, 1}, {planar});
    auto stale = context;
    ++stale.generation;
    EXPECT_THROW(Payload(context, stale, classes, o), std::invalid_argument);
    EXPECT_THROW(Payload(context, context, classes, o, 10), std::length_error);
    o.shapes[0].space.resource++;
    EXPECT_THROW(Payload(context, context, classes, o), std::invalid_argument);
    o.shapes.clear();
    EXPECT_THROW(Payload(context, context, classes, o), std::invalid_argument);
}
} // namespace
} // namespace didpix::predict

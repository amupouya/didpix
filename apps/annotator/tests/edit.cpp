#include <didpix/apps/annotator/edit.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::annotator {

namespace {

ann::Revisions history() {
    auto s =
        std::make_shared<const ann::Schema>(1, std::vector<ann::Class>{{1, "dog"}, {2, "cat"}});
    std::vector<ann::Record> rows;
    for (unsigned i = 1; i <= 5; ++i) {
        rows.push_back({{{i, 1}, 10 + i, 1, {{1}}}});
    }
    return ann::Revisions(ann::Document(s, 7, {{1, 8, 8, 128, 1}, 20, 20, 1 << 20}, rows), 1 << 20);
}

} // namespace

TEST(Edit, OneUndoForThreeImagesAndIndependentDeletion) {
    auto h = history();
    auto &d = h.document();
    Target selected[]{{11, {1, 1}}, {13, {3, 1}}, {15, {5, 1}}};
    ann::Label cat{2};
    auto edit = preview(d, {relabel(d, 7, selected, {&cat, 1}, 3)});
    EXPECT_EQ(edit->changes().size(), 3u);
    EXPECT_EQ(d.head(), 7u);
    h.apply(edit);
    for (unsigned i = 1; i <= 5; ++i) {
        EXPECT_EQ(d.find(i)->object.labels[0].id, i % 2 ? 2u : 1u);
    }
    h.undo(8);
    EXPECT_EQ(d.find(3)->object.labels[0].id, 1u);
    h.apply(preview(d, {remove(d, 9, selected, 3)}));
    EXPECT_FALSE(d.find(3));
    EXPECT_TRUE(d.find(4));
    h.undo(10);
    EXPECT_TRUE(d.find(3));
    selected[2].sample = 91;
    EXPECT_THROW((void)remove(d, 11, selected, 3), ann::Conflict);
}

TEST(Edit, DuplicateHasIndependentSourceBoundGeometry) {
    auto h = history();
    auto &d = h.document();
    ann::ShapeSource source{{4}, mask::Shape{20, 20}};
    auto change = attach(d, {11, {1, 1}}, 8, geo::XYXY{1, 1, 3, 4}, source);
    h.apply(preview(d, {{7, "draw", {change}}}));
    CopyShape target{9, source};
    auto copy = duplicate(d, {11, {1, 2}}, 6, {&target, 1});
    h.apply(preview(d, {{8, "duplicate", {copy}}}));
    EXPECT_EQ(d.find(6)->object.source, (ann::ObjectKey{1, 2}));
    EXPECT_EQ(d.find(6)->shapes[0].get().id, 9u);
    EXPECT_EQ(d.find(1)->shapes[0].get().id, 8u);
    EXPECT_THROW((void)attach(d, {11, {1, 2}}, 8, geo::XYXY{1, 1, 21, 4}, source),
                 std::invalid_argument);
}

TEST(Edit, SpatialRegionsAndJointsUseTheirOwnSource) {
    auto h = history();
    auto &d = h.document();
    ann::Space space{9, ann::SpaceKind::physical, scene::Source{2, 3, 4}, 6, geo::Frame{1}};
    ann::Region voxels{mask::Runs({4, 4, 4}, {{2, 1, 0, 3}}), ann::MaskKind::volume};
    ann::Region depth{mask::Runs({4, 4}, {{0, 3, 1, 4}}), ann::MaskKind::depth};
    ann::Space image{4, ann::SpaceKind::edges, scene::Source{2, 5, 4}, 7};
    ann::Batch b{7,
                 "linked scene",
                 {attach(d, {11, {1, 1}}, 1, voxels, {space, mask::Shape{4, 4, 4}}),
                  attach(d, {12, {2, 1}}, 2, depth, {image, mask::Shape{4, 4}}),
                  attach(d, {13, {3, 1}}, 3, ann::Joints3{{1, {0, 1, 2}}}, {space})}};
    h.apply(preview(d, {b}));
    EXPECT_TRUE(
        std::get<ann::Region>(d.find(1)->shapes[0].get().geometry).cells.occupied({2, 1, 2}));
    h.undo(8);
    EXPECT_TRUE(d.find(2)->shapes.empty());
}

TEST(Edit, PolicyEvidenceCannotAuthorizeADifferentClass) {
    auto h = history();
    auto &d = h.document();
    ann::Decision approval{1, 1, ann::Action::keep, ann::Reason::passed};
    Target selection{11, {1, 1}, {}, approval};
    ann::Label new_class{2};
    auto batch = relabel(d, 7, {&selection, 1}, {&new_class, 1}, 1);
    EXPECT_THROW((void)preview(d, {batch}), std::invalid_argument);
    EXPECT_EQ(d.head(), 7u);
}

TEST(Edit, OneStrokeCanBeRecoveredAndUndoneAcrossASlice) {
    auto schema = std::make_shared<const ann::Schema>(1, std::vector<ann::Class>{{1, "cat"}});
    ann::Record row{{{7, 0}, 42, 1, {{1}}}};
    std::map<ann::ObjectId, mask::Tiles> masks;
    masks.emplace(7, mask::Tiles({256, 16, 5}, {128, 16, 1}));
    ann::Revisions h(ann::Document(schema, 3, {{1, 8, 8, 128, 1}, 10, 10, 1 << 20}, {row}, {}, {},
                                   std::move(masks)),
                     1 << 20);
    row.object.key.version = 1;
    Gesture g{
        {3, "paint", {{7, 0, row}}},
        Paint{7, {{126, 1, 1}, {129, 1, 4}}, {0, mask::Brush::sphere}, mask::Ink::paint, {4, 4}}};
    h.apply(preview(h.document(), g));
    EXPECT_TRUE(h.document().mask(7).occupied({128, 1, 3}));
    h.undo(4);
    EXPECT_EQ(h.document().mask(7).size(), 0u);
}

} // namespace didpix::apps::annotator

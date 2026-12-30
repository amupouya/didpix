#include <didpix/fmt/yolo.hpp>
#include <gtest/gtest.h>
#include <algorithm>

namespace didpix::fmt::yolo {

namespace {

io::Reader source(std::string_view s) {
    return io::Reader(std::as_bytes(std::span(s)));
}

constexpr std::string_view suffixes[]{".jpg", ".png"};
constexpr PairRule rule{"images", "labels", suffixes, ".txt"};
const ExportKey key{profile(Task::detect).key, {1, 2}, {2, 3}, {3, 4}, {4, 5}, {5, 6},
                    "source precision"};
const Subject subject{{{1, 7}, 3}, {7, 8}, ann::ObjectKey{9, 3}, Entity::object};

} // namespace

TEST(Yolo, ManifestAndOrderedVocabulary) {
    auto m = read(source("path: .\ntrain: [images/a, images/b]\nval: valid.txt\nnames: {1: "
                         "'car''s', 0: خودرویی}\nflip_idx: [1,0]\nkpt_shape: [2,3]"));
    ASSERT_EQ(m.count, 2u);
    EXPECT_EQ(m.names[0], "خودرویی");
    EXPECT_EQ(m.names[1], "car's");
    EXPECT_EQ(m.train.size(), 2u);
    EXPECT_EQ(grammar(m, Task::pose), (yolo_txt::Grammar{yolo_txt::Task::pose, 2, 3}));
    EXPECT_EQ(read(source(write(m))), m);
    EXPECT_EQ(read(source("nc: 8")).names.size(), 0u);
    EXPECT_EQ(classes(source("a\r\nb")), (std::vector<std::string>{"a", "b"}));
    EXPECT_EQ(classes(m.names), "خودرویی\ncar's\n");
    EXPECT_THROW((void)classes(source("a\n\nb")), std::invalid_argument);
}

TEST(Yolo, ManifestRejectionsAndBounds) {
    for (auto s : {"names: [a, b]\nnc: 1", "names: {1: b}", "nc: 1\nnc: 1", "nc: 1\ntrain: ../x",
                   "nc: 2\nval: https://example.com", "nc: 1\ndownload: echo",
                   "names: &a [x]\ntrain: *a", "names: [!cmd hi]", "nc: 1\nflip_idx: [0]",
                   "nc: 1\nkpt_shape: [2,2]\nflip_idx: [0,0]", "nc: 2\n---\nnc: 1", "names: ["}) {
        EXPECT_THROW((void)read(source(s)), Invalid) << s;
    }
    EXPECT_THROW((void)read(source("nc: 6"), {.entries = 5}), std::length_error);
    EXPECT_THROW((void)read(source("names: [long_name]"), {.scalar = 5}), std::length_error);
    EXPECT_THROW((void)write(Manifest{.count = 1}, {.bytes = 1}), std::length_error);
    std::stop_source stop;
    stop.request_stop();
    EXPECT_THROW((void)read(source("nc: 4"), {.stop = stop.get_token()}), std::system_error);
}

TEST(Yolo, LayoutListsAndDirectories) {
    Layout layout({{{1, 1}, "images/a/c.jpg", 1},
                   {{2, 1}, "images/b/c.jpg", 1},
                   {{3, 1}, "labels/b/c.txt", 0}});
    auto m = read(source("names: [cat, dog]\ntrain: images/a\nval: val.txt"));
    auto refs = paths(source("./images/a/c.jpg\nimages/b/c.jpg\nmissing.jpg\n"));
    EXPECT_EQ(paths(refs), "./images/a/c.jpg\nimages/b/c.jpg\nmissing.jpg\n");
    List lists[] = {{"val.txt", refs}};
    auto result = prepare(layout, m, Task::detect, rule, lists);
    ASSERT_EQ(result.members.size(), 3u);
    ASSERT_EQ(result.pairs.size(), 2u);
    EXPECT_EQ(result.pairs[1].label, 2u);
    EXPECT_EQ(result.pairs[0].kind, Association::Kind::missing);
    ASSERT_EQ(result.conflicts.size(), 1u);
    EXPECT_EQ(result.conflicts[0].kind, Conflict::overlap);
    EXPECT_EQ(result.unresolved, (std::vector<std::string>{"missing.jpg"}));
    Layout c({{{1, 0}, "train/dog/x/a.png", 10}, {{2, 0}, "val/fox/b.jpg", 5}});
    auto cat = prepare(c, m, Task::classify, rule);
    EXPECT_TRUE(cat.pairs.empty());
    ASSERT_EQ(cat.members.size(), 1u);
    EXPECT_EQ(cat.members[0].category, 1u);
    EXPECT_EQ(directory(Split::train, 1, m, "x/a.png"), "train/dog/x/a.png");
    EXPECT_EQ(cat.unresolved.size(), 1u);
}

TEST(Yolo, ExplicitTaskAndExactCorners) {
    Profiles profiles(
        {profile(Task::detect), profile(Task::segment), profile(Task::obb), profile(Task::pose)});
    auto facts = probe("0 0 0 1 0 1 1 0 1", {1, 1});
    EXPECT_EQ(profiles.match(facts, true).state, Resolution::ambiguous);
    auto b = yolo_txt::read(source("0 0 0 1 0 1 1 0 1\n0 0 0 1 0 .75 1 0 1\n8 0 0 1 0 1 1 0 1"),
                            {yolo_txt::Task::obb});
    auto out = yolo::bind(b, Classes({91}), {100, 80});
    ASSERT_TRUE(out.rows[0].rectangle);
    EXPECT_EQ(out.rows[0].rectangle->w, 100);
    EXPECT_EQ(out.rows[1].issue, Issue::nonrectangle);
    EXPECT_EQ(out.points[6], (geo::Point2{75, 80}));
    EXPECT_EQ(out.rows[2].issue, Issue::category);
}

TEST(Yolo, StableCorrespondenceAndSparseClassRoundTrip) {
    ann::Geometry box = geo::XYXY{40, 20, 60, 60};
    Object rows[] = {{subject, 91, box}};
    Classes order({7, 91});
    auto pending = prepare(key, {}, rows, order, {100, 80});
    EXPECT_FALSE(pending.check().ready());
    ASSERT_EQ(pending.findings().size(), 1u);
    EXPECT_EQ(pending.findings().front().field.path, "object.id");
    auto k = key;
    k.sidecars.push_back({9, 2});
    rows[0].identity_map = k.sidecars.front();
    auto out = prepare(k, {}, rows, order, {100, 80});
    EXPECT_TRUE(out.check().ready());
    std::string text;
    auto sink = [&](auto v) { text.append(reinterpret_cast<const char *>(v.data()), v.size()); };
    auto stale = k;
    stale.mapping = {4, 99};
    EXPECT_THROW((void)out.write(stale, sink), std::invalid_argument);
    EXPECT_TRUE(text.empty());
    auto n = out.write(k, sink);
    EXPECT_EQ(text, "1 0.5 0.5 0.2 0.5\n");
    EXPECT_EQ(n, text.size());
    auto back = yolo::bind(yolo_txt::read(source(text)), order, {100, 80});
    EXPECT_EQ(back.rows.at(0).category, 91u);
    EXPECT_EQ(back.boxes.at(0), std::get<geo::XYXY>(box));
}

TEST(Yolo, NormalizedEdgesStayInsideWithoutClippingInvalidSources) {
    auto k = key;
    k.sidecars.push_back({1, 7});
    const Classes order({7});
    // 0.4 rounds above twice the clearance of the rounded center 0.8.
    ann::Geometry geometry = geo::XYXY{60, 30, 100, 50};
    Object row{subject, 7, geometry};
    row.identity_map = k.sidecars.front();
    auto out = prepare(k, {}, {&row, 1}, order, {100, 50});
    ASSERT_TRUE(out.check().ready());
    std::string text;
    (void)out.write(k, [&](auto bytes) {
        text.append(reinterpret_cast<const char *>(bytes.data()), bytes.size());
    });
    const auto batch = yolo_txt::read(source(text));
    ASSERT_EQ(batch.boxes.size(), 1u);
    const auto b = batch.boxes.front();
    EXPECT_DOUBLE_EQ(b.cx, .8);
    EXPECT_DOUBLE_EQ(b.cy, .8);
    EXPECT_LE(b.w, 2 * (1 - b.cx));
    EXPECT_LE(b.h, 2 * (1 - b.cy));
    EXPECT_NEAR((b.cx - b.w / 2) * 100, 60, 1e-12);
    EXPECT_NEAR((b.cy - b.h / 2) * 50, 30, 1e-12);

    geometry = geo::XYXY{60, 30, 100.001, 50};
    Object outside{subject, 7, geometry};
    outside.identity_map = k.sidecars.front();
    EXPECT_FALSE(prepare(k, {}, {&outside, 1}, order, {100, 50}).check().ready());
}

TEST(Yolo, NoImplicitBoundsOrCrowdLoss) {
    auto another = subject;
    another.object->id = 10;
    ann::Geometry mask = ann::Region{mask::Runs({100, 80}, {{0, 1, 1, 4}})};
    Object rows[] = {{subject, 1, mask}, {another, 1, mask}};
    rows[0].crowd = true;
    auto k = key;
    k.sidecars.push_back({1, 7});
    for (auto &row : rows) {
        row.identity_map = k.sidecars.front();
    }
    Classes order({1});
    auto pending = prepare(k, {}, rows, order, {100, 80});
    auto p = pending.check();
    EXPECT_EQ(p.report().totals.samples, 1u);
    EXPECT_EQ(p.report().totals.objects, 2u);
    EXPECT_EQ(p.report().totals.blockers, 2u);
    EXPECT_EQ(p.report().totals.decisions, 1u);
    size_t calls = 0;
    auto sink = [&](auto) { ++calls; };
    EXPECT_THROW((void)pending.write(k, sink), std::logic_error);
    for (auto &row : rows) {
        row.box = geo::XYXY{1, 1, 4, 2};
    }
    auto proposed = prepare(k, {}, rows, order, {100, 80});
    EXPECT_THROW((void)proposed.write(k, sink), std::logic_error);
    EXPECT_EQ(calls, 0u);
    std::vector<Finding> decisions;
    for (auto &f : proposed.findings()) {
        if (f.severity() == Severity::decision) {
            decisions.push_back(f);
        }
    }
    EXPECT_EQ(decisions.size(), 3u);
    EXPECT_GT(proposed.write(k, sink, decisions), 0u);
    EXPECT_EQ(calls, 1u);
    mask = ann::Region{mask::Runs({100, 80})};
    EXPECT_FALSE(prepare(k, {}, rows, order, {100, 80}).check().ready());
}

TEST(Yolo, PosePolygonAndOrientedOutputs) {
    auto who = subject;
    who.object.reset();
    ann::Geometry g = ann::Joints2{{1, {0, 0}}, {2, {50, 60}}};
    double vis[] = {0, 2};
    Object item{who, 11, g, geo::XYXY{40, 20, 60, 60}, vis};
    auto write_one = [&](Task t) {
        auto k = key;
        k.target = profile(t).key;
        auto spec = grammar(Manifest{.count = 1, .pose = Pose{2, 3}}, t);
        auto out = prepare(k, spec, {&item, 1}, Classes({11}), {100, 80});
        std::string text;
        (void)out.write(
            k, [&](auto v) { text.append(reinterpret_cast<const char *>(v.data()), v.size()); });
        return text;
    };
    EXPECT_EQ(write_one(Task::pose), "0 0.5 0.5 0.2 0.5 0 0 0 0.5 0.75 2\n");
    item.third = {};
    item.box.reset();
    g = geo::OBB{50, 40, 50, 40, 0};
    EXPECT_EQ(write_one(Task::obb), "0 0.25 0.25 0.75 0.25 0.75 0.75 0.25 0.75\n");
    g = geo::Polys{{{{0, 0}, {100, 0}, {100, 80}}, {}}};
    EXPECT_EQ(write_one(Task::segment), "0 0 0 1 0 1 1\n");
    std::get<geo::Polys>(g)[0].holes.push_back({{5, 2}, {10, 2}, {10, 4}});
    EXPECT_THROW((void)write_one(Task::segment), std::logic_error);
}

TEST(Yolo, BatchProjectionRetainsOutliersAndInvalidTopology) {
    auto p = yolo::bind(yolo_txt::read(source("0 0 0 1 1 1 0 0 1"), {yolo_txt::Task::segment}),
                        Classes({91}), {100, 80});
    EXPECT_EQ(p.rows.at(0).issue, Issue::topology);
    std::string s;
    for (int i = 0; i < 2049; ++i) {
        s += "0 .95 .5 .4 .2\n";
    }
    auto out = yolo::bind(yolo_txt::read(source(s)), Classes({91}), {100, 80});
    EXPECT_EQ(out.rows.size(), 2049u);
    EXPECT_EQ(out.boxes.back(), (geo::XYXY{75, 32, 115, 48}));
    EXPECT_EQ(out.rows.back().issue, Issue::invalid);
}

TEST(Yolo, ExplicitSpatialLossesAndUnresolvedClasses) {
    ann::Geometry g = geo::XYXY{5, 5, 10, 10};
    Finding fields[] = {
        {{subject, "calibration"}, Change::unsupported, "No coordinate frame"},
        {{subject, "depth"}, Change::omitted, "No depth", 1.5, Presence::absent, "m"}};
    Object rows[] = {{subject, 17, g}};
    rows[0].losses = fields;
    auto out = prepare(key, {}, rows, Classes({7}), {100, 80});
    auto report = out.check();
    EXPECT_FALSE(report.ready());
    EXPECT_EQ(report.report().totals.blockers, 2u);
    EXPECT_EQ(report.report().totals.decisions, 2u);
    EXPECT_THROW((void)prepare(key, {}, rows, Classes({7}), {100, 80}, {.bytes = 8}),
                 std::length_error);
}

TEST(Yolo, ImportedPoseDistinguishesOriginFromMissingAndRetainsIdentity) {
    auto b = yolo_txt::read(source("0 .5 .5 .5 .5 0 0 0 0 0 2"), {yolo_txt::Task::pose, 2, 3});
    ann::Skeleton skeleton({{12, "left"}, {91, "right"}});
    Document doc{44, 5, {9}, 8, &skeleton};
    Destination ids[] = {{{3, 1}, 21, 22}};
    Classes order({55});
    auto imported = attach(b, order, {100, 80}, doc, ids);
    EXPECT_EQ(imported.objects.at(0).labels.at(0).id, 55u);
    EXPECT_EQ(imported.shapes.at(0).object, ids[0].object);
    auto &joints = std::get<ann::Joints2>(imported.shapes.at(1).geometry);
    ASSERT_EQ(joints.size(), 1u);
    EXPECT_EQ(joints[0].id, 91u);
    EXPECT_EQ(joints[0].point, (geo::Point2{0, 0}));
    ids[0].joints = 21;
    EXPECT_THROW((void)attach(b, order, {100, 80}, doc, ids), std::invalid_argument);
    auto c = classify({Split::val, 1, 0}, order, 123, 3, {4, 2});
    EXPECT_EQ(c.subject, ann::Subject::sample);
    EXPECT_EQ(c.sample, 123u);
}

} // namespace didpix::fmt::yolo

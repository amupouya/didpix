#include <didpix/fmt/coco.hpp>
#include <gtest/gtest.h>
#include <algorithm>

namespace didpix::fmt::coco {

namespace {

constexpr ResourceKey revision{2, 4};

ExportKey key(Task task) {
    return {profile(task).key, {1, 2}, {2, 3}, {3, 4}, {4, 5}, {5, 6}, "source precision"};
}

io::Reader source(std::string_view s) {
    return io::Reader(std::as_bytes(std::span(s)));
}

const Layout images({{{0, 3}, "img/ر.png", 32}});
const Layout labels({{{1, 4}, "mask.png", 24}});

std::string emit(const Export &e, Task task) {
    std::string text;
    auto count = e.write(key(task), [&](auto chunk) {
        text.append(reinterpret_cast<const char *>(chunk.data()), chunk.size());
    });
    EXPECT_EQ(count, text.size());
    return text;
}

Dataset dataset(Task t) {
    Dataset d{t};
    d.images.push_back({0, "img/ر.png", {3, 2}, 1, {{"description", R"("original")"}}});
    d.licenses.push_back({1, "author", "https://example.org"});
    d.categories.push_back({91, "plate"});
    d.metadata = {{"info", R"({"year":2017})"}};
    return d;
}

const mask::Runs mask3({3, 2}, {{0, 0, 0, 1}, {0, 0, 2, 3}, {0, 1, 0, 2}});

Annotation instance() {
    Annotation a{0, 91, 9007199254740993ULL, geo::XYWH{0, 0, 1, 1}, 4};
    a.crowd = true;
    a.segmentation = pack(mask3);
    a.extra = {{"attributes", R"({"name":"ر","ok":true})"}, {"empty", "null"}};
    return a;
}

} // namespace

TEST(CocoWrite, AuthoredAreaRleAndIndependentShapeBindings) {
    auto d = dataset(Task::instances);
    d.annotations.push_back(instance());
    auto e = check(std::move(d), {&images}, key(Task::instances));
    auto text = emit(e, Task::instances);
    EXPECT_NE(text.find(R"("id":9007199254740993)"), text.npos);
    EXPECT_NE(text.find(R"("counts":"02100")"), text.npos);
    EXPECT_NE(text.find(R"("size":[2,3])"), text.npos);
    EXPECT_NE(text.find(R"("empty":null)"), text.npos);
    auto r = source(text);
    Index idx(r, revision, Task::instances);
    ASSERT_EQ(idx.select(0).size(), 1u);
    auto a = std::get<Annotation>(read(idx, r, revision, idx.select(0)[0]));
    EXPECT_EQ(a.extra, instance().extra);
    ann::ShapeId regions[] = {21};
    Destination dest{0, 91, 18, {7, 9}, 2, 3, {4}, 8, 20, {}, regions};
    auto item = attach(a, Task::instances, dest);
    EXPECT_TRUE(item.object.crowd);
    EXPECT_EQ(item.object.labels.at(0).id, 18u);
    EXPECT_EQ(std::get<geo::XYXY>(item.shapes.at(0).geometry), (geo::XYXY{0, 0, 1, 1}));
    EXPECT_EQ(std::get<ann::Region>(item.shapes.at(1).geometry).cells, mask3);
    dest.box = 21;
    EXPECT_THROW((void)attach(a, Task::instances, dest), std::invalid_argument);
}

TEST(CocoWrite, LossRevisionSinkAndHostileExtensionGuards) {
    auto d = dataset(Task::instances);
    d.annotations.push_back(instance());
    auto k = key(d.task);
    auto stale = k;
    stale.mapping = {8, 7};
    auto out = check(d, {&images}, k, {}, {}, {.chunk = 7});
    uint64_t accepted = 42;
    size_t calls = 0;
    auto sink = [&](auto chunk) {
        EXPECT_LE(chunk.size(), 7u);
        if (++calls == 3) {
            throw std::runtime_error("destination");
        }
    };
    EXPECT_THROW((void)out.write(stale, sink, &accepted), std::invalid_argument);
    EXPECT_EQ(accepted, 0u);
    EXPECT_EQ(calls, 0u);
    EXPECT_THROW((void)out.write(k, sink, &accepted), std::runtime_error);
    EXPECT_EQ(accepted, 14u);
    Finding pending{{{{{1, 1}, 2}, {8, 1}}, "camera"}, Change::omitted, "No camera"};
    auto blocked = check(d, {&images}, k, {&pending, 1});
    EXPECT_THROW((void)blocked.write(k, sink), std::logic_error);
    EXPECT_EQ(calls, 3u);
    EXPECT_THROW((void)check(d, {}, k), Invalid);
    EXPECT_THROW((void)check(d, {&images}, k, {}, {}, {.bytes = 70}), std::length_error);
    d.annotations.front().extra = {{"bbox", "null"}};
    EXPECT_THROW((void)check(d, {&images}, k), Invalid);
    d.annotations.front().extra = {{"other", R"(1,"forged":true)"}};
    EXPECT_THROW((void)check(d, {&images}, k), Invalid);
    d.annotations.front().extra = {{"other", R"({"a":1,"a":2})"}};
    EXPECT_THROW((void)check(d, {&images}, k), Invalid);
}

TEST(CocoWrite, PoseOrderSkeletonAndIndependentPolygonParts) {
    auto d = dataset(Task::keypoints);
    auto &c = d.categories[0];
    c.landmarks = {"left", "right"};
    c.skeleton = {{1, 2}};
    auto a = instance();
    a.points = {{{0, 0}, 0}, {{0, 0}, 2}};
    a.visible = 1;
    a.segmentation = Parts{{{0, 0}, {1, 0}, {1, 1}}, {{1, 1}, {3, 1}, {3, 2}}};
    d.annotations.push_back(a);
    auto text = emit(check(d, {&images}, key(d.task)), d.task);
    EXPECT_NE(text.find(R"("skeleton":[[1,2]])"), text.npos);
    auto r = source(text);
    Index idx(r, revision, d.task);
    auto record = std::get<Annotation>(read(idx, r, revision, idx.select(0)[0]));
    ann::ShapeId shapes[] = {17, 18};
    ann::Skeleton sk({{19, "left"}, {22, "right"}});
    auto item = attach(record, d.task, {0, 91, 7, {1, 1}, 1, 1, {4}, 2, 9, 10, shapes, &sk});
    ASSERT_EQ(item.shapes.size(), 4u);
    auto &points = std::get<ann::Joints2>(item.shapes.back().geometry);
    ASSERT_EQ(points.size(), 1u);
    EXPECT_EQ(points[0].id, 22u);
    EXPECT_EQ(points[0].point, (geo::Point2{0, 0}));
    d.annotations[0].visible = 2;
    EXPECT_THROW((void)check(d, {&images}, key(d.task)), Invalid);
}

TEST(CocoWrite, PanopticRequiresCompleteMaskEvidence) {
    auto d = dataset(Task::panoptic);
    d.panoptic.push_back({0, "mask.png", {{197121, 91, 4, {0, 0, 3, 2}, false}}});
    Sidecar side{0, {&mask3, 1}};
    Resources resources{&images, &labels, {&side, 1}};
    auto k = key(d.task);
    EXPECT_THROW((void)check(d, {&images, &labels}, k), Invalid);
    auto text = emit(check(d, resources, k), d.task);
    EXPECT_NE(text.find(R"("id":197121)"), text.npos);
    auto r = source(text);
    Index idx(r, revision, d.task);
    auto p = std::get<Panoptic>(read(idx, r, revision, idx.select(0)[0]));
    ann::ShapeId ids[] = {2};
    auto out = attach(0, p.segments[0], mask3, {0, 91, 91, {3, 1}, 2, 1, {1}, 0, 1, {}, ids});
    EXPECT_EQ(std::get<ann::Region>(out.shapes.at(1).geometry).segment, 197121u);
    d.panoptic[0].segments[0].area = 5;
    EXPECT_THROW((void)check(d, resources, k), Invalid);
}

TEST(CocoWrite, AllResultDialectsUseExternalCatalog) {
    Catalog catalog{{4, 3}, {{0, {3, 2}}}, {{91, 2}}};
    for (auto task : {Task::boxes, Task::masks, Task::poses}) {
        Dataset d{task};
        Annotation a{0, 91};
        a.score = 0.25;
        if (task == Task::boxes) {
            a.box = geo::XYWH{0, 0, 3, 2};
        }
        if (task == Task::masks) {
            a.segmentation = pack(mask3, false);
        }
        if (task == Task::poses) {
            a.points = {{{0, 0}, 0.1}, {{2, 1}, 0.8}};
        }
        d.annotations.push_back(a);
        auto text = emit(check(d, {.catalog = &catalog}, key(task)), task);
        EXPECT_TRUE(text.starts_with("[{"));
        EXPECT_NE(text.find(R"("score":0.25)"), text.npos);
        auto r = source(text);
        Index idx(r, revision, task, &catalog);
        auto b = std::get<Annotation>(read(idx, r, revision, 0));
        EXPECT_FALSE(b.id);
        EXPECT_EQ(b.category, 91u);
        if (task == Task::masks) {
            EXPECT_EQ(unpack(std::get<Rle>(b.segmentation)), mask3);
        }
    }
}

} // namespace didpix::fmt::coco

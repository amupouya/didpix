#include <didpix/fmt/coco.hpp>
#include <didpix/fmt/yolo.hpp>
#include <gtest/gtest.h>

namespace didpix::fmt {

namespace {

io::Reader source(std::string_view s) {
    return io::Reader(std::as_bytes(std::span(s)));
}

std::vector<Fact> pixels(Subject context, geo::XYXY box) {
    return {{{context, "x1"}, box.x1, "px", true},
            {{context, "x2"}, box.x2, "px", true},
            {{context, "y1"}, box.y1, "px", true},
            {{context, "y2"}, box.y2, "px", true}};
}

} // namespace

TEST(Conversion, SparseIdentityAndDriftInImagePixels) {
    constexpr auto raw = R"({"annotations":[{"id":85,"image_id":13,"category_id":91,)"
                         R"("bbox":[40,20,20,40]}],"images":[{"id":13,"file_name":"nested/a.png",)"
                         R"("width":100,"height":80}],"categories":[{"id":91,"name":"plate"}]})";
    auto reader = source(raw);
    ResourceKey revision{10, 7};
    coco::Index index(reader, revision, coco::Task::instances);
    auto a =
        std::get<coco::Annotation>(coco::read(index, reader, revision, index.select(13).front()));
    auto size = index.image(13).shape;
    geo::Size2 extent{double(size.width), double(size.height)};
    auto obj = coco::attach(a, coco::Task::instances, {13, 91, 91, {*a.id, 7}, 13, 1, {13}, 7, 9});
    auto &box = obj.shapes.at(0).geometry;
    Subject who{{{1, 13}, 7}, {10, 7}, obj.object.key, Entity::object};
    yolo::Object rows[] = {{who, obj.object.labels.at(0).id, box}};
    ExportKey k{yolo::profile(yolo::Task::detect).key,
                {10, 7},
                {2, 1},
                {3, 1},
                {4, 1},
                {5, 1},
                "normalized"};
    Classes classes({11, 91});
    EXPECT_FALSE(yolo::prepare(k, {}, rows, classes, extent).check().ready());
    k.sidecars.push_back({6, 1});
    rows[0].identity_map = k.sidecars.front();
    auto out = yolo::prepare(k, {}, rows, classes, extent);
    std::string text;
    (void)out.write(k, [&](auto bytes) {
        text.append(reinterpret_cast<const char *>(bytes.data()), bytes.size());
    });
    EXPECT_EQ(text, "1 0.5 0.5 0.2 0.5\n");
    auto restored = yolo::bind(yolo_txt::read(source(text)), classes, extent);
    EXPECT_EQ(restored.rows.at(0).category, 91u);
    auto before = pixels(who, std::get<geo::XYXY>(box));
    auto after = pixels(who, restored.boxes.at(0));
    auto comparison = compare(before, after);
    EXPECT_EQ(comparison.matched, 4u);
    EXPECT_EQ(comparison.changed, 0u);
    EXPECT_EQ(comparison.missing, 0u);
    EXPECT_EQ(comparison.extra, 0u);
    EXPECT_EQ(comparison.incomparable, 0u);
    EXPECT_TRUE(comparison.drift.empty());
    auto shifted = restored.boxes.at(0);
    shifted.x2 += 0.125;
    auto delta = compare(before, pixels(who, shifted));
    ASSERT_EQ(delta.drift.size(), 1u);
    EXPECT_EQ(delta.drift[0].maximum, 0.125);
    EXPECT_EQ(delta.drift[0].units, "px");
}

} // namespace didpix::fmt

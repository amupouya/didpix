#include <didpix/fmt/labelme.hpp>
#include <gtest/gtest.h>
#include <algorithm>

namespace didpix::fmt::labelme {

namespace {

io::Reader source(std::string_view text) {
    return io::Reader(std::as_bytes(std::span(text)));
}

const ExportKey key{profile().key, {1, 2}, {2, 3}, {3, 4}, {4, 5}, {5, 6}, "source coordinates"};
constexpr auto sample = R"({"version":"5.8.1","imagePath":"img/a.png","imageData":null,)"
                        R"("imageWidth":40,"imageHeight":20,"shapes":[{"label":"چرخ","group_id":0,)"
                        R"("description":"الف","flags":{"hard":true},"shape_type":"rectangle",)"
                        R"("points":[[12,9],[-1,2]],"custom":{"n":1}},{"label":"چرخ","group_id":1,)"
                        R"("shape_type":"circle","points":[[10,12],[13,16]]}],)"
                        R"("flags":{"night":false},"note":null})";
const Image img{"img/a.png", {40, 20}};
const Scope scope{"labelme", 1, 2, Entity::category};
const Ids ids({{scope, std::string("چرخ"), 91}});
const Destination dest{{{{1, 2}, 1}, {1, 1}, ann::ObjectKey{9, 3}, Entity::object}, 15, {7}, 8};

std::string emit(const Export &e) {
    std::string text;
    auto n = e.write(
        key, [&](auto v) { text.append(reinterpret_cast<const char *>(v.data()), v.size()); });
    EXPECT_EQ(n, text.size());
    return text;
}

} // namespace

TEST(LabelMe, KnownDocumentGroupsAndCircleEvidence) {
    auto d = read(source(sample));
    EXPECT_EQ(d.image.index(), 1u);
    EXPECT_EQ(d.flags.at(0).second, false);
    ASSERT_EQ(d.shapes.size(), 2u);
    EXPECT_EQ(d.shapes[0].flags[0].first, "hard");
    EXPECT_EQ(std::get<std::string>(d.shapes[0].description), "الف");
    EXPECT_EQ(groups(d.shapes), (std::vector<size_t>{0, 1}));
    auto rectangle = attach(d.shapes[0], d.extent, ids, scope, dest);
    ASSERT_TRUE(rectangle.attachment);
    EXPECT_EQ(std::get<geo::XYXY>(rectangle.attachment->geometry), (geo::XYXY{-1, 2, 12, 9}));
    auto circle = attach(d.shapes[1], d.extent, ids, scope, dest);
    EXPECT_FALSE(circle.attachment);
    EXPECT_EQ(circle.finding->change, Change::unsupported);
    auto text = emit(check(d, {img}, key));
    EXPECT_NE(text.find(R"("group_id":0)"), text.npos);
    EXPECT_NE(text.find(R"("imageData":null)"), text.npos);
    EXPECT_NE(text.find(R"("custom":{"n":1})"), text.npos);
    auto replay = read(source(text));
    EXPECT_EQ(replay.shapes[1].points, (std::vector<geo::Point2>{{10, 12}, {13, 16}}));
    EXPECT_EQ(replay.extra, d.extra);
}

TEST(LabelMe, DefaultPolygonAndTypedGroupsShareOnePointBudget) {
    constexpr auto input = R"({
        "version":"5.8.1", "imagePath":"a.png", "imageWidth":40, "imageHeight":20,
        "shapes":[
            {"label":"car", "points":[[0,0],[4,0],[4,3]], "description":null},
            {"label":"car", "points":[[0,0],[4,0],[4,3]], "group_id":null},
            {"label":"car", "points":[[0,0],[4,0],[4,3]], "group_id":7},
            {"label":"car", "points":[[0,0],[4,0],[4,3]], "group_id":"7"},
            {"label":"car", "points":[[0,0],[4,0],[4,3]], "group_id":7}
        ]
    })";
    const auto document = read(source(input), {.points = 15});
    const auto &shapes = document.shapes;
    ASSERT_EQ(shapes.size(), 5u);
    EXPECT_EQ(shapes[0].kind, Kind::polygon);
    EXPECT_TRUE(std::holds_alternative<std::nullptr_t>(shapes[0].description));
    EXPECT_TRUE(std::holds_alternative<std::monostate>(shapes[0].group));
    EXPECT_TRUE(std::holds_alternative<std::nullptr_t>(shapes[1].group));
    EXPECT_EQ(groups(shapes), (std::vector<size_t>{0, 1, 2, 3, 2}));
    EXPECT_THROW((void)read(source(input), {.points = 14}), std::length_error);
}

TEST(LabelMe, AbsentNullAndConflictingImages) {
    auto d = read(source(R"({"version":"5.8.1","imagePath":"img/a.png","imageHeight":20,)"
                         R"("imageWidth":40,"shapes":[]})"));
    EXPECT_EQ(d.image.index(), 0u);
    EXPECT_EQ(emit(check(d, {img}, key)).find("imageData"), std::string::npos);
    EXPECT_THROW(verify(d, {}), Invalid);
    EXPECT_THROW(verify(d, {Image{"b.png", img.extent}}), Invalid);
    EXPECT_THROW(verify(d, {Image{img.path, {20, 40}}}), Invalid);
    auto embedded = read(source(R"({"version":"5.8.1","imagePath":"img/a.png","imageHeight":20,)"
                                R"("imageWidth":40,"imageData":"AAEC/w==","shapes":[]})"));
    EXPECT_EQ(std::get<Bytes>(embedded.image),
              (Bytes{std::byte{0}, std::byte{1}, std::byte{2}, std::byte{255}}));
    EXPECT_THROW(verify(embedded, {img}), Invalid);
    EXPECT_THROW(verify(embedded, {img, img.extent, false}), Invalid);
    EXPECT_THROW(verify(embedded, {img, img.extent}), Invalid);
    auto text = emit(check(embedded, {img, img.extent, true}, key));
    EXPECT_NE(text.find(R"("imageData":"AAEC/w==")"), text.npos);
    EXPECT_THROW((void)read(source(text), {.binary = 3}), std::length_error);
    auto b = std::get<Bytes>(embedded.image);
    b.resize(100001, std::byte{255});
    embedded.image = b;
    auto serialized = emit(check(embedded, {.embedded = img.extent}, key));
    EXPECT_EQ(std::get<Bytes>(read(source(serialized)).image), b);
    EXPECT_THROW((void)check(embedded, {.embedded = img.extent}, key, {}, {},
                             {.bytes = serialized.size() - 1}),
                 std::length_error);
}

TEST(LabelMe, MaskEndpointsAreInclusiveAndImageBytesAreOpaque) {
    auto doc = read(source(R"({"version":"5.8.1","imagePath":"img/a.png","imageHeight":20,)"
                           R"("imageWidth":40,"imageData":null,"shapes":[{"label":"چرخ",)"
                           R"("shape_type":"mask","points":[[12,5],[14,6]],"mask":"AQID"}]})"));
    auto &mask = doc.shapes.at(0);
    EXPECT_EQ(crop(mask, doc.extent), mask::rect(12, 5, 15, 7));
    EXPECT_EQ(std::get<Bytes>(mask.mask).size(), 3u);
    EXPECT_EQ(attach(mask, doc.extent, ids, scope, dest).finding->change, Change::unresolved);
    mask::Runs pixels({3, 2}, {{0, 0, 1, 3}, {0, 1, 0, 2}});
    auto target = dest;
    target.decoded = &pixels;
    auto bound = attach(mask, doc.extent, ids, scope, target);
    ASSERT_TRUE(bound.attachment);
    EXPECT_EQ(std::get<ann::Region>(bound.attachment->geometry).cells,
              mask::Runs({40, 20}, {{0, 5, 13, 15}, {0, 6, 12, 14}}));
    EXPECT_NE(emit(check(doc, {img}, key)).find(R"("mask":"AQID")"), std::string::npos);
    mask.points[0].x = 0.1;
    EXPECT_THROW((void)crop(mask, doc.extent), Invalid);
    mask.points[0].x = 12;
    mask.points[1].y = 20;
    EXPECT_THROW((void)crop(mask, doc.extent), Invalid);
}

TEST(LabelMe, NamedPointsLinesAndIndependentGroupKeys) {
    std::vector<Shape> s{{Kind::point, "چرخ", {{4, 7}}, int64_t(2)},
                         {Kind::line, "چرخ", {{0, 1}, {5, 7}}, int64_t(2)},
                         {Kind::linestrip, "چرخ", {{1, 1}, {5, 2}, {6, 5}}, std::string("2")},
                         {Kind::polygon, "چرخ", {{1, 1}, {8, 1}, {8, 4}}, nullptr},
                         {Kind::point, "other", {{1, 1}}, int64_t(2)},
                         {Kind::point, "چرخ", {{1, 1}}, nullptr}};
    EXPECT_EQ(groups(s), (std::vector<size_t>{0, 0, 1, 2, 3, 4}));
    EXPECT_EQ(attach(s[0], img.extent, ids, scope, dest).finding->change, Change::unresolved);
    auto target = dest;
    target.landmark = 8;
    auto point = attach(s[0], img.extent, ids, scope, target);
    EXPECT_EQ(std::get<ann::Joints2>(point.attachment->geometry).front().id, 8u);
    for (auto i : {1, 2}) {
        auto line = attach(s[i], img.extent, ids, scope, dest);
        EXPECT_EQ(std::get<ann::Line>(line.attachment->geometry), s[i].points);
    }
    auto poly = attach(s[3], img.extent, ids, scope, dest);
    EXPECT_EQ(std::get<geo::Polys>(poly.attachment->geometry)[0].shell, s[3].points);
    EXPECT_FALSE(attach(s[4], img.extent, ids, scope, target).label);
    Document d{img.path, img.extent, nullptr, {}, s};
    auto text = emit(check(d, {img}, key));
    EXPECT_NE(text.find(R"("group_id":"2")"), text.npos);
    EXPECT_NE(text.find(R"("shape_type":"linestrip")"), text.npos);
}

TEST(LabelMe, InvalidInputsLimitsAndCancellation) {
    EXPECT_EQ(probe(source(sample), {1, 1}).signal, Signal::structure);
    EXPECT_EQ(probe(source(sample), {1, 1}, {.bytes = 1}).signal, Signal::missing);
    EXPECT_EQ(probe(source(R"({"version":"4.0"})"), {1, 1}).signal, Signal::contradicts);
    for (auto l : {Limits{.shapes = 1}, Limits{.points = 2}, Limits{.depth = 2},
                   Limits{.values = 2}, Limits{.extensions = 1}}) {
        EXPECT_THROW((void)read(source(sample), l), std::length_error);
    }
    for (auto raw : {"AAE", "AA !", "AA==AA==", "AB==", "A===", "????"}) {
        std::string bad = sample;
        bad.replace(bad.find("null"), 4, std::string("\"") + raw + "\"");
        EXPECT_THROW((void)read(source(bad)), Invalid) << raw;
    }
    for (auto bad : {R"({"version":"5.8.1","version":"5.8.1"})",
                     R"({"version":"5.8.1","imagePath":"a.png","imageWidth":40,"imageHeight":20,)"
                     R"("shapes":[{"label":"bad","points":[[0,0]]}]})"}) {
        EXPECT_THROW((void)read(source(bad)), Invalid);
    }
    auto d = read(source(sample));
    d.extra = {{"malformed", "1,2"}};
    EXPECT_THROW((void)check(d, {img}, key), Invalid);
    d.extra = {{"imagePath", "null"}};
    EXPECT_THROW((void)check(d, {img}, key), Invalid);
    std::stop_source stop;
    auto out =
        check(read(source(sample)), {img}, key, {}, {}, {.chunk = 10, .stop = stop.get_token()});
    auto stale = key;
    stale.mapping = {9, 3};
    uint64_t accepted = 42;
    size_t calls = 0;
    auto sink = [&](auto) {
        ++calls;
        stop.request_stop();
    };
    EXPECT_THROW((void)out.write(stale, sink, &accepted), std::invalid_argument);
    EXPECT_EQ(calls, 0u);
    EXPECT_THROW((void)out.write(key, sink, &accepted), std::system_error);
    EXPECT_EQ(calls, 1u);
    EXPECT_EQ(accepted, 10u);
}

TEST(LabelMe, LargeGroupBatchDoesNotMergeAnonymousShapes) {
    Document d{img.path, img.extent, nullptr};
    for (size_t i = 0; i < 2048; ++i) {
        d.shapes.push_back({Kind::point, "چرخ", {{double(i), 1}}});
    }
    auto output = emit(check(d, {img}, key));
    auto reloaded = read(source(output));
    auto id = groups(reloaded.shapes);
    ASSERT_EQ(id.size(), 2048u);
    EXPECT_EQ(id.back(), 2047u);
}

} // namespace didpix::fmt::labelme

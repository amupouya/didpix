#include <didpix/fmt/voc.hpp>
#include <gtest/gtest.h>
#include <algorithm>

namespace didpix::fmt::voc {

namespace {

io::Reader source(std::string_view s) {
    return io::Reader(std::as_bytes(std::span(s)));
}

const ExportKey key{profile().key, {1, 2}, {2, 3}, {3, 4}, {4, 5}, {5, 6}, "source coordinates"};
constexpr auto sample = R"(<annotation><filename>a.jpg</filename><size><width>100</width>)"
                        R"(<height>80</height><depth>3</depth><unit>px</unit></size>)"
                        R"(<segmented>1</segmented><source><database>synthetic</database></source>)"
                        R"(<object><name>چرخ &amp; پیچ</name><truncated>0</truncated>)"
                        R"(<occluded>1</occluded><pose>Left</pose><difficult>1</difficult><bndbox>)"
                        R"(<xmin>1</xmin><ymin>1</ymin><xmax>1</xmax><ymax>1</ymax>)"
                        R"(<precision>1</precision></bndbox><attributes><attribute )"
                        R"(key="x">a&amp;b</attribute></attributes></object></annotation>)";
const Image image{"a.jpg", {100, 80}, 3};

} // namespace

TEST(Voc, PixelConventionsAndPrecision) {
    EXPECT_EQ(pixels({1, 1, 1, 1}), (geo::XYXY{0, 0, 1, 1}));
    EXPECT_EQ(pixels({1, 1, 100, 80}), (geo::XYXY{0, 0, 100, 80}));
    EXPECT_EQ(pixels({0, 0, 99, 79}, Convention::zero_inclusive), (geo::XYXY{0, 0, 100, 80}));
    EXPECT_EQ(pixels({-2, -1, 1, 1}, Convention::zero_half_open), (geo::XYXY{-2, -1, 1, 1}));
    EXPECT_THROW((void)pixels({1, 1, 0, 1}), Invalid);
    EXPECT_THROW((void)pixels({1, 1, INT64_MAX, 1}), Invalid);
    EXPECT_THROW((void)project({.5, 0, 1, 1}), Invalid);
    EXPECT_EQ(project({.25, 1.5, 5.25, 8}, Convention::one_inclusive, Rounding::outward).wire,
              (Box{1, 2, 6, 8}));
}

TEST(Voc, XmlFlagsExtensionsAndEscaping) {
    auto d = read(source(sample));
    EXPECT_EQ(d.file, "a.jpg");
    EXPECT_EQ(d.shape, (mask::Shape{100, 80}));
    EXPECT_EQ(d.channels, 3u);
    EXPECT_EQ(d.segmented, true);
    auto &o = d.objects.at(0);
    EXPECT_EQ(o.box, (geo::XYXY{0, 0, 1, 1}));
    EXPECT_EQ(o.pose, "Left");
    EXPECT_EQ(o.name, "چرخ & پیچ");
    EXPECT_EQ(o.occluded, true);
    EXPECT_EQ(o.difficult, true);
    EXPECT_EQ(o.truncated, false);
    EXPECT_EQ(o.extra.size(), 1u);
    EXPECT_EQ(d.extra.at(0), "<source><database>synthetic</database></source>");
    auto e = prepare(d, image, {}, key);
    std::string xml;
    auto written = e.write(
        key, [&](auto v) { xml.append(reinterpret_cast<const char *>(v.data()), v.size()); });
    EXPECT_EQ(written, xml.size());
    EXPECT_NE(xml.find("<xmin>1</xmin>"), xml.npos);
    EXPECT_NE(xml.find("<name>چرخ &amp; پیچ</name>"), xml.npos);
    auto replay = read(source(xml));
    EXPECT_EQ(replay.objects[0].extra, o.extra);
    EXPECT_EQ(replay.objects[0].box_extra, o.box_extra);
    EXPECT_EQ(replay.size_extra, d.size_extra);
    auto facts = probe(source(xml), {1, 1});
    ASSERT_EQ(facts.size(), 6u);
    EXPECT_TRUE(std::ranges::all_of(facts, [](auto &f) { return f.signal == Signal::structure; }));
}

TEST(Voc, RejectDtdDuplicatesAndUnsafeElements) {
    for (auto invalid :
         {R"(<!DOCTYPE annotation [<!ENTITY x SYSTEM "file:///tmp/never">]>)"
          R"(<annotation>&x;</annotation>)",
          R"(<annotation><filename>x.jpg</filename><filename>y.jpg</filename></annotation>)",
          R"(<annotation><filename>x.jpg</filename><size><width>0</width>)"
          R"(<height>1</height></size></annotation>)",
          R"(<annotation><filename>../outside</filename><size><width>1</width>)"
          R"(<height>1</height></size></annotation>)",
          R"(<annotation><object><name>a</name><occluded>2</occluded></object></annotation>)",
          "<annotation>", R"(<annotation><?cmd x?></annotation>)", "<xml/>"}) {
        EXPECT_THROW((void)read(source(invalid)), Invalid) << invalid;
    }
    EXPECT_THROW((void)read(source(sample), {}, {.extensions = 10}), std::length_error);
    EXPECT_THROW((void)read(source(sample), {}, {.depth = 3}), std::length_error);
    EXPECT_THROW((void)read(source(sample), {}, {.bytes = 11}), std::length_error);
    auto d = read(source(sample));
    EXPECT_THROW(verify(d, {"b.jpg", {100, 80}, 3}), Invalid);
    EXPECT_THROW(verify(d, {"a.jpg", {80, 100}, 3}), Invalid);
    EXPECT_THROW(verify(d, {"a.jpg", {100, 80}, 1}), Invalid);
    for (auto field :
         {"<filename>b.jpg</filename>", "<a/><b/>", "<a/></annotation>", "<!DOCTYPE a><a/>"}) {
        d.extra = {field};
        EXPECT_THROW((void)prepare(d, image, {}, key), Invalid) << field;
    }
}

TEST(Voc, ExplicitRoundingBeforeWritesAndStalePlans) {
    auto d = read(source(sample));
    d.objects[0].box = {0.25, 1.5, 5.25, 8};
    Subject ids[] = {{{{1, 2}, 1}, {1, 1}, ann::ObjectKey{9, 3}, Entity::object}};
    EXPECT_THROW((void)prepare(d, image, {}, key), Invalid);
    EXPECT_THROW((void)prepare(d, image, {}, key, {}, Rounding::nearest), std::invalid_argument);
    auto e = prepare(d, image, {}, key, ids, Rounding::outward, {}, {.chunk = 5});
    ASSERT_EQ(e.findings().size(), 3u);
    EXPECT_EQ(e.findings()[0].change, Change::quantized);
    EXPECT_EQ(std::get<double>(e.findings()[0].before), .25);
    std::string text;
    auto sink = [&](auto v) {
        ASSERT_LE(v.size(), 5u);
        text.append(reinterpret_cast<const char *>(v.data()), v.size());
    };
    EXPECT_THROW((void)e.write(key, sink), std::logic_error);
    auto stale = key;
    stale.mapping = {9, 9};
    EXPECT_THROW((void)e.write(stale, sink, e.findings()), std::invalid_argument);
    EXPECT_TRUE(text.empty());
    (void)e.write(key, sink, e.findings());
    EXPECT_EQ(read(source(text)).objects.at(0).box, (geo::XYXY{0, 1, 6, 8}));
}

TEST(Voc, ScopedClassAndAttachmentBindings) {
    auto d = read(source(sample));
    Scope scope{"pascal", 11, 2, Entity::category};
    Ids classes({{scope, d.objects[0].name, 42}});
    auto b = attach(d.objects[0], classes, scope, {18, 2}, 13, 3, 7, 9, {10});
    EXPECT_EQ(b.object.labels.at(0).id, 42u);
    EXPECT_EQ(b.object.key, b.shape.object);
    EXPECT_EQ(b.shape.id, 7u);
    EXPECT_EQ(std::get<geo::XYXY>(b.shape.geometry), (geo::XYXY{0, 0, 1, 1}));
    scope.document++;
    EXPECT_THROW((void)attach(d.objects[0], classes, scope, {18, 2}, 13, 3, 7, 9, {10}), Invalid);
    std::stop_source stop;
    stop.request_stop();
    EXPECT_THROW((void)read(source(sample), {}, {.stop = stop.get_token()}), std::system_error);
}

} // namespace didpix::fmt::voc

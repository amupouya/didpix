#include <didpix/fmt/cvat.hpp>
#include <gtest/gtest.h>

namespace didpix::fmt::cvat {

namespace {

io::Reader source(std::string_view text) {
    return io::Reader(std::as_bytes(std::span(text)));
}

const ExportKey key{profile(Mode::image).key, {1, 2}, {2, 3}, {3, 4}, {4, 5}, {5, 6},
                    "source coordinates"};
const std::string prefix = R"(<annotations><version>1.1</version><meta><task><id>8</id>)"
                           R"(<mode>annotation</mode><extra>v</extra></task></meta>)";
const std::string all =
    prefix + R"(<image id="0" name="a&amp;b.png" width="12" height="8" vendor="x">)"
             "\n"
             R"(<tag label="آسمان"><attribute name="weather">a &amp; b</attribute></tag>)"
             "\n"
             R"(<box label="person" xtl="-0.5" ytl="0" xbr="4" ybr="5" z_order="-1" )"
             R"(group_id="0" occluded="1" source="manual"/>)"
             "\n"
             R"(<polygon label="area" points="1,1;3,1;3,4;1,4"/>)"
             "\n"
             R"(<polyline label="road" points="1,2;4,6"/>)"
             "\n"
             R"(<points label="tip" points="2,4;5,2"/>)"
             "\n"
             R"(<skeleton label="hand"><points label="p1" points="1,4" outside="1"/>)"
             R"(<points label="p2" points="8,1"/></skeleton>)"
             "\n"
             R"(<mask label="region" left="4" top="3" width="3" height="2" )"
             R"(rle="0, 1, 1, 3, 1"/>)"
             "\n"
             R"(<ellipse label="thing" cx="4" cy="3" rx="6" ry="1"/></image></annotations>)";

} // namespace

TEST(CvatImage, KnownGeometryAndOffsets) {
    auto d = read(source(all), {.chunk = 7});
    EXPECT_EQ(d.header.task, 8u);
    auto &img = std::get<Image>(d.records.at(0));
    ASSERT_EQ(img.shapes.size(), 8u);
    auto &s = img.shapes;
    EXPECT_EQ(s[0].attributes.at(0).second, "a & b");
    EXPECT_EQ(img.name, "a&b.png");
    EXPECT_EQ(s[1].z, -1);
    EXPECT_EQ(s[1].group, 0u);
    EXPECT_EQ(std::get<geo::XYXY>(geometry(s[1], img.extent)), (geo::XYXY{-0.5, 0, 4, 5}));
    auto poly = geometry(s[2], img.extent);
    EXPECT_EQ(std::get<geo::Polys>(poly)[0].shell.size(), 4u);
    auto line = geometry(s[3], img.extent);
    EXPECT_EQ(std::get<ann::Line>(line).back(), (geo::Point2{4, 6}));
    const std::array<ann::LandmarkId, 2> labels{17, 26};
    for (size_t i : {4, 5}) {
        EXPECT_THROW((void)geometry(s[i], img.extent), Invalid);
        auto joints = geometry(s[i], img.extent, labels);
        EXPECT_EQ(std::get<ann::Joints2>(joints)[1].id, 26u);
    }
    auto region = geometry(s[6], img.extent);
    auto spans = std::get<ann::Region>(region).cells.spans();
    ASSERT_EQ(spans.size(), 3u);
    EXPECT_EQ(spans[0], (mask::Run{0, 3, 4, 5}));
    EXPECT_EQ(spans[1], (mask::Run{0, 3, 6, 7}));
    EXPECT_EQ(spans[2], (mask::Run{0, 4, 4, 6}));
    for (size_t i : {0, 7}) {
        EXPECT_THROW((void)geometry(s[i], img.extent), Invalid);
    }
}

TEST(CvatImage, CheckedStreamingAndExtensions) {
    auto p = check(read(source(all)), key, {}, {}, {.chunk = 13});
    std::string bytes;
    auto n = p.write(key, [&](auto v) {
        EXPECT_LE(v.size(), 13u);
        bytes.append(reinterpret_cast<const char *>(v.data()), v.size());
    });
    EXPECT_EQ(n, bytes.size());
    EXPECT_NE(bytes.find("vendor=\"x\""), bytes.npos);
    EXPECT_NE(bytes.find("a&amp;b.png"), bytes.npos);
    EXPECT_NE(bytes.find("<extra>v</extra>"), bytes.npos);
    EXPECT_EQ(scan(source(bytes)).shapes, 10u);
    uint64_t accepted = 9;
    auto stale = key;
    ++stale.source.revision;
    EXPECT_THROW((void)p.write(stale, [](auto) { FAIL(); }, &accepted), std::exception);
    EXPECT_EQ(accepted, 0u);
    EXPECT_THROW((void)p.write(
                     key,
                     [&](auto) {
                         if (accepted) {
                             throw std::runtime_error("full");
                         }
                     },
                     &accepted),
                 std::runtime_error);
    EXPECT_EQ(accepted, 13u);
    auto d = read(source(all));
    EXPECT_THROW((void)check(d, key, {}, {}, {.bytes = n - 1}), std::length_error);
    std::get<Image>(d.records[0]).extra.emplace_back("vendor bad", "bad");
    EXPECT_THROW((void)check(d, key), Invalid);
}

TEST(CvatImage, LimitsAndInvalidXml) {
    EXPECT_THROW((void)scan(source(all), {}, {.points = 5}), std::length_error);
    EXPECT_THROW((void)scan(source(all), {}, {.counts = 4}), std::length_error);
    EXPECT_THROW((void)scan(source(all), {}, {.metadata = 5}), std::length_error);
    EXPECT_THROW((void)scan(source(all), {}, {.depth = 2}), std::length_error);
    EXPECT_THROW((void)scan(source(all.substr(0, all.size() - 3))), Invalid);
    EXPECT_THROW((void)scan(source("<!DOCTYPE annotations SYSTEM 'file:///no'>" + all)), Invalid);
    EXPECT_THROW((void)scan(source(
                     prefix + R"(<image id="1" name="../a" width="1" height="1"/></annotations>)")),
                 Invalid);
    EXPECT_THROW(
        (void)scan(source(
            prefix + R"(<image id="1" name="a" width="1" height="1"><mask label="m" width="1" )"
                     R"(height="1" left="0" top="0" rle="0,2"/></image></annotations>)")),
        Invalid);
    auto version = all;
    version.replace(version.find("1.1"), 3, "2.0");
    EXPECT_EQ(probe(source(version), {2, 1})[0].signal, Signal::contradicts);
    EXPECT_EQ(probe(source(all), {2, 1})[0].signal, Signal::structure);
}

TEST(CvatImage, BoundedScanAndCancellation) {
    auto xml = prefix;
    for (int i = 0; i < 512; ++i) {
        xml += "<image id=\"" + std::to_string(i) + "\" name=\"sample\" width=\"1\" height=\"1\"/>";
    }
    xml += "</annotations>";
    size_t count = 0;
    auto r = scan(source(xml), [&](const Header &, Record &&row) {
        EXPECT_EQ(std::get<Image>(row).id, count++);
    });
    EXPECT_EQ(r.records, 512u);
    count = 0;
    std::stop_source stop;
    EXPECT_THROW((void)scan(source(xml),
                            [&](auto &, auto &&) {
                                if (++count == 31) {
                                    stop.request_stop();
                                }
                            },
                            {.stop = stop.get_token()}),
                 std::system_error);
    EXPECT_EQ(count, 31u);
}

} // namespace didpix::fmt::cvat

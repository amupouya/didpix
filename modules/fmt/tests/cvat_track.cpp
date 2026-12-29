#include <didpix/fmt/cvat.hpp>
#include <gtest/gtest.h>
#include <numbers>

namespace didpix::fmt::cvat {

namespace {

io::Reader source(std::string_view text) {
    return io::Reader(std::as_bytes(std::span(text)));
}

const std::string start =
    R"(<annotations><version>1.1</version><meta><task><id>11</id><mode>interpolation</mode>
<original_size><width>120</width><height>90</height></original_size>
<labels><label><name>car</name><attributes>
<attribute><name>color</name><mutable>False</mutable></attribute>
<attribute><name>speed</name><mutable>True</mutable></attribute>
</attributes></label></labels></task></meta>)";
const std::string sample =
    start + R"(<track id="0" label="car" source="manual" group_id="2">)"
            "\n"
            R"(<box frame="4" xtl="4" ytl="7" xbr="12" ybr="13" rotation="90" )"
            R"(outside="0" occluded="1" keyframe="1">)"
            "\n"
            R"(<attribute name="color">blue</attribute><attribute )"
            R"(name="speed">10</attribute></box>)"
            "\n"
            R"(<box frame="6" xtl="1" ytl="0" xbr="3" ybr="2" outside="1" occluded="0" )"
            R"(keyframe="0">)"
            "\n"
            R"(<attribute name="color">blue</attribute><attribute )"
            R"(name="speed">12</attribute></box>)"
            "\n"
            R"(</track></annotations>)";
const Scope a{"cvat", 1, 2, Entity::track, 17}, b{"cvat", 1, 2, Entity::track, 18};
const Ids identities({{a, Id{0}, 211}, {b, Id{0}, 212}});
const mask::Shape extent{120, 90};
const std::array<Frame, 2> frames{Frame{4, {70, 17, 100}, {2, 900}, 82, 30, 1, {7}},
                                  Frame{6, {70, 17, 105}, {2, 1900}, 161, 31, 2, {8}}};

} // namespace

TEST(CvatTrack, TwoSensorsSameWireIdAndIndependentTime) {
    auto d = read(source(sample));
    EXPECT_EQ(d.header.mode, Mode::video);
    EXPECT_EQ(d.header.original, extent);
    auto &t = std::get<Track>(d.records.at(0));
    EXPECT_EQ(lookup(t, 4).state, State::observation);
    EXPECT_EQ(lookup(t, 5).state, State::gap);
    EXPECT_FALSE(lookup(t, 5).index);
    EXPECT_EQ(lookup(t, 6).state, State::barrier);
    auto first = cvat::bind(t, identities, a, {91, 1}, extent, frames);
    EXPECT_EQ(first.id(), 211u);
    EXPECT_EQ(first.keys()[0].tick, 82);
    EXPECT_EQ(first.keys()[0].at.time, 900);
    EXPECT_EQ(first.keys()[0].visibility, ann::Visibility::occluded);
    EXPECT_EQ(first.keys()[1].visibility, ann::Visibility::outside);
    EXPECT_TRUE(first.keys()[1].generated);
    auto box = std::get<geo::OBB>(first.keys()[0].shape->geometry);
    EXPECT_EQ(box, (geo::OBB{8, 10, 8, 6, std::numbers::pi / 2}));
    auto other = frames;
    for (auto &f : other) {
        f.source.sensor = 18;
    }
    other[0].at.time = 940;
    auto second = cvat::bind(t, identities, b, {92, 1}, extent, other);
    EXPECT_EQ(second.id(), 212u);
    EXPECT_EQ(second.keys()[0].shape->space.view, other[0].source);
    EXPECT_THROW((void)cvat::bind(t, identities, a, {92, 1}, extent, other), Invalid);
    other[1].ordinal = 5;
    EXPECT_THROW((void)cvat::bind(t, identities, b, {92, 1}, extent, other), Invalid);
}

TEST(CvatTrack, FixedAttributesOrderAndExport) {
    auto input = sample;
    input.replace(input.rfind("blue"), 4, "red");
    EXPECT_THROW((void)read(source(input)), Invalid);
    input = sample;
    input.replace(input.find("frame=\"6\""), 9, "frame=\"4\"");
    EXPECT_THROW((void)read(source(input)), Invalid);
    const ExportKey key{profile(Mode::video).key, {1, 2}, {2, 3}, {3, 4}, {4, 5}, {5, 6},
                        "source coordinates"};
    auto e = check(read(source(sample)), key);
    std::string text;
    (void)e.write(key,
                  [&](auto v) { text.append(reinterpret_cast<const char *>(v.data()), v.size()); });
    EXPECT_NE(text.find("outside=\"1\""), text.npos);
    auto d = read(source(text));
    auto &t = std::get<Track>(d.records.at(0));
    EXPECT_EQ(t.group, 2u);
    EXPECT_EQ(t.keys[1].attributes.at(1).second, "12");
    EXPECT_EQ(t.keys[0].keyframe, true);
    EXPECT_EQ(t.keys[1].keyframe, false);
}

TEST(CvatTrack, SkeletonElementVisibilityAndOrdering) {
    auto text = start + R"(<track id="3" label="person">)"
                        "\n"
                        R"(<skeleton frame="4" keyframe="1"><points label="a" points="1,2" )"
                        R"(outside="0"/><points label="b" points="3,4" outside="1"/></skeleton>)"
                        "\n"
                        R"(<skeleton frame="6" keyframe="1"><points label="a" points="1,2" )"
                        R"(outside="1"/><points label="b" points="3,4" outside="1"/></skeleton>)"
                        "\n"
                        R"(</track></annotations>)";
    auto d = read(source(text));
    auto &t = std::get<Track>(d.records.at(0));
    EXPECT_EQ(lookup(t, 4).state, State::observation);
    EXPECT_EQ(lookup(t, 6).state, State::barrier);
    const std::array<ann::LandmarkId, 2> labels{12, 13};
    const Ids ids({{a, Id{3}, 16}});
    auto bound = cvat::bind(t, ids, a, {8, 1}, extent, frames, labels);
    EXPECT_EQ(bound.keys()[1].visibility, ann::Visibility::outside);
    std::swap(t.keys[1].elements[0], t.keys[1].elements[1]);
    EXPECT_THROW((void)cvat::bind(t, ids, a, {8, 1}, extent, frames, labels), Invalid);
}

} // namespace didpix::fmt::cvat

#include <didpix/fmt/voc.hpp>
#include <gtest/gtest.h>

namespace didpix::fmt::voc {

TEST(VocMask, KnownPaletteAndNoninvertibleRendering) {
    auto colors = palette();
    EXPECT_EQ(colors[0], (RGB{0, 0, 0}));
    EXPECT_EQ(colors[1], (RGB{128, 0, 0}));
    EXPECT_EQ(colors[2], (RGB{0, 128, 0}));
    EXPECT_EQ(colors[4], (RGB{0, 0, 128}));
    EXPECT_EQ(colors[255], (RGB{224, 224, 192}));
    RGB rgb[] = {{128, 0, 0}, {224, 224, 192}, {0, 0, 0}};
    EXPECT_EQ(indices(rgb, colors), (std::vector<uint8_t>{1, 255, 0}));
    colors[2] = colors[1];
    EXPECT_THROW((void)indices(rgb, colors), Invalid);
    EXPECT_THROW((void)indices(rgb, std::span(colors).first(2)), Invalid);
}

TEST(VocMask, IndependentInstanceIndicesAndIgnoreRegions) {
    std::vector<uint8_t> c = {0, 1, 1, 255, 2, 2, 0, 1};
    std::vector<uint8_t> o = {0, 5, 5, 255, 7, 7, 0, 6};
    auto classes = decode(Plane::classes, {4, 2}, c);
    auto objects = decode(Plane::objects, {4, 2}, o);
    EXPECT_EQ(objects.layers.at(0).index, 5u);
    EXPECT_EQ(classes.layers.at(0).cells, mask::Runs({4, 2}, {{0, 0, 1, 3}, {0, 1, 3, 4}}));
    EXPECT_EQ(classes.layers.back().index, 255u);
    EXPECT_EQ(encode(objects), o);
    auto result = associate(classes, objects, Classes({91, 31}, 1));
    ASSERT_EQ(result.size(), 3u);
    EXPECT_EQ(result[0].index, 5u);
    EXPECT_EQ(result[1].label, 91u);
    EXPECT_EQ(result[2].label, 31u);
    c[2] = 2;
    EXPECT_THROW((void)associate(decode(Plane::classes, {4, 2}, c), objects, Classes({91, 31}, 1)),
                 Invalid);
    EXPECT_THROW((void)decode(Plane::objects, {4, 2}, o, {.runs = 2}), std::length_error);
    objects.layers[1].cells = objects.layers[0].cells;
    EXPECT_THROW((void)encode(objects), Invalid);
}

TEST(VocMask, EmptyAndVoidOnlyInstances) {
    uint8_t c[] = {255, 0}, o[] = {1, 0};
    auto classes = decode(Plane::classes, {2, 1}, c);
    auto objects = decode(Plane::objects, {2, 1}, o);
    EXPECT_THROW((void)associate(classes, objects, Classes({8}, 1)), Invalid);
    EXPECT_THROW((void)decode(Plane::classes, {3, 1}, c), Invalid);
    Indexed background{Plane::classes, {100, 100}, {}};
    EXPECT_EQ(encode(background), std::vector<uint8_t>(10000, 0));
}

} // namespace didpix::fmt::voc

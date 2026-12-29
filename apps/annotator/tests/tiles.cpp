#include <didpix/apps/annotator/tiles.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::annotator {

TEST(Tiles, FourVisibleCornersReadOnce) {
    tensor::Tensor pixels(img::DType::u8, {32, 32}, 1024);
    img::View view(pixels.read(), img::Format::gray);
    auto bytes = media::encode_tiff({&view, 1}, 16);
    media::Tiff source{io::Reader(bytes)};
    size_t area = 0;
    auto draw = [&](media::Rect r, img::View piece) {
        area += r.width * r.height;
        EXPECT_EQ(piece.cols(), 1);
    };
    EXPECT_THROW((void)stream(source, 0, {15, 15, 2, 2}, 3, 4096, draw), std::length_error);
    EXPECT_EQ(area, 0u);
    EXPECT_EQ(stream(source, 0, {15, 15, 2, 2}, 4, 4096, draw), 4u);
    EXPECT_EQ(area, 4u);
}

TEST(Tiles, SecondTileFailureAndSeamSpanningUndo) {
    auto schema = std::make_shared<const ann::Schema>(1, std::vector<ann::Class>{{1, "cat"}});
    ann::Record row{{{7, 0}, 42, 1, {{1}}}};
    std::map<ann::ObjectId, mask::Tiles> masks;
    masks.emplace(7, mask::Tiles({256, 16}, {128, 16}));
    ann::Revisions h(ann::Document(schema, 3, {{1, 8, 8, 128, 1}, 10, 10, 1 << 20}, {row}, {}, {},
                                   std::move(masks)),
                     1 << 20);
    row.object.key.version = 1;
    ann::Batch b{3, "paint", {{7, 0, row}}};
    mask::Cell path[]{{125, 2}, {130, 2}};
    auto &d = h.document();
    EXPECT_THROW((void)paint(d, b, 7, path, {0}, mask::Ink::paint, {1, 2}), std::length_error);
    EXPECT_EQ(d.head(), 3u);
    EXPECT_EQ(d.mask(7).size(), 0u);
    h.apply(paint(d, b, 7, path, {0}, mask::Ink::paint, {2, 2}));
    auto contours = overlay(d.mask(7), mask::rect(120, 0, 140, 10), {2, 4}, 20);
    EXPECT_EQ(contours.size(), 1u);
    EXPECT_EQ(geo::area(contours), 6);
    h.undo(4);
    EXPECT_EQ(d.mask(7).size(), 0u);
    h.redo(5);
    EXPECT_TRUE(d.mask(7).occupied({128, 2}));
    row.object.key.version = 2;
    h.apply(paint(d, {6, "erase", {{7, 1, row}}}, 7, path, {0}, mask::Ink::erase, {2, 2}));
    EXPECT_EQ(d.mask(7).size(), 0u);
}

} // namespace didpix::apps::annotator

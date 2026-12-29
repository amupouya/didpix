#include <didpix/apps/explorer/preview.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::explorer {
namespace {
Page gallery() {
    data::Slot slots[]{
        {.role = 1, .state = data::Availability::available, .asset = data::Version{8, 2}},
        {.role = 2, .state = data::Availability::missing},
        {.role = 3,
         .modality = data::Modality::cloud,
         .state = data::Availability::available,
         .source = scene::Source{9, 3, 7}}};
    data::Document doc{{2, 1}, 1};
    data::Label label{{2, {7, 1}}, 5};
    data::Sample rows[]{
        {.ref = {{1, 4}, 1}, .slots = slots, .documents = {&doc, 1}, .labels = {&label, 1}},
        {.ref = {{1, 5}, 1}, .slots = slots}};
    return page(data::Snapshot({{1, 1}}, rows), {}, 1);
}

auto reader(const media::Bytes &bytes) {
    return media::OpenFrame::result_type(std::in_place, std::span<const std::byte>(bytes));
}

media::Image gray(unsigned width, unsigned height) {
    return {{width, height, img::Format::gray, img::DType::u8},
            {img::DType::u8, {height, width}, 4096}};
}
} // namespace

TEST(Preview, JPEGMetadataDrivesRotatedThumbnail) {
    auto input = gray(8, 4);
    std::ranges::fill(input.pixels.write().flat(), std::byte{91});
    auto jpg = media::encode_image(input.view(), {media::Format::jpeg, 100, false});
    // APP1 length includes two length bytes, the EXIF signature and one little-endian IFD.
    constexpr unsigned char exif[]{255, 225, 0, 34, 'E', 'x', 'i', 'f', 0,  0, 'I', 'I',
                                   42,  0,   8, 0,  0,   0,   1,   0,   18, 1, 3,   0,
                                   1,   0,   0, 0,  6,   0,   0,   0,   0,  0, 0,   0};
    auto segment = std::as_bytes(std::span(exif));
    jpg.insert(jpg.begin() + 2, segment.begin(), segment.end());
    auto result = preview(gallery(), 0, {1}, [&](const Source &) { return reader(jpg); });
    ASSERT_TRUE(result);
    ASSERT_EQ(result->metadata.orientation, 6u);
    EXPECT_EQ(result->pixels().cols(), 8);
    auto small = gray(2, 4), work = gray(4, 2);
    img::Writable dest{small.pixels.write(), img::Format::gray};
    EXPECT_THROW((void)render(*result, dest), std::invalid_argument);
    auto m = render(*result, dest, img::Writable{work.pixels.write(), img::Format::gray});
    EXPECT_DOUBLE_EQ(m.scale[0] / m.scale[8], 0.5);
    EXPECT_EQ(small.view().row(3)[0], std::byte{91});
}

TEST(Preview, DecodeOnlyVisibleAssetAndOrientOnce) {
    auto p = gallery();
    auto input = gray(3, 2);
    unsigned char n = 0;
    for (auto &b : input.pixels.write().flat()) {
        b = std::byte{++n};
    }
    auto encoded = media::encode_image(input.view());
    int calls = 0;
    Open open = [&](const Source &s) {
        ++calls;
        EXPECT_EQ(s.sample.id, 4u);
        EXPECT_EQ(s.slot.asset->revision, 2u);
        return reader(encoded);
    };
    EXPECT_FALSE(preview(p, 0, {2}, open));
    EXPECT_THROW((void)preview(p, 1, {1}, open), std::out_of_range);
    auto result = preview(p, 0, {1}, open);
    ASSERT_TRUE(result);
    EXPECT_EQ(calls, 1);
    EXPECT_EQ(result->metadata.format, media::Format::png);
    result->metadata.orientation = 6;
    auto output = gray(2, 3);
    for (int i = 0; i < 2; ++i) {
        auto map = render(*result, {output.pixels.write(), img::Format::gray});
        EXPECT_EQ(map.orientation[1] / map.orientation[8], -1.);
        EXPECT_EQ(output.view().row(0)[0], std::byte{4});
        EXPECT_EQ(output.view().row(2)[1], std::byte{3});
    }
    EXPECT_THROW((void)preview(p, 0, {1}, open, {.decoded = 5}), std::length_error);
}

TEST(Preview, TileReadsUseSourceCoordinatesAndBoundScratch) {
    auto input = gray(32, 32);
    input.pixels.write().flat()[17 * 32 + 18] = std::byte{42};
    auto view = input.view();
    auto bytes = media::encode_tiff({&view, 1}, 16);
    Open open = [&](const Source &) { return reader(bytes); };
    auto p = gallery();
    Request request{1, media::Rect{18, 17, 3, 2}, 0, 256};
    auto result = preview(p, 0, request, open, {.decoded = 65536});
    ASSERT_TRUE(result);
    EXPECT_EQ(result->blocks, 1u);
    EXPECT_EQ(result->image.info.size(), 6u);
    EXPECT_EQ(result->pixels().row(0)[0], std::byte{42});
    request.scratch = 255;
    EXPECT_THROW((void)preview(p, 0, request, open), std::length_error);
    ann::Attachment shapes[]{{1, {7, 1}, 1, {8}, ann::Line{{1, 1}, {5, 5}}},
                             {2, {7, 1}, 1, {8}, ann::Line{{16, 17}, {24, 19}}}};
    EXPECT_EQ(overlays(*result, shapes), (std::vector<std::size_t>{1}));
    using Cells = decltype(ann::Region::cells);
    ann::Attachment masks[]{{3, {7, 1}, 1, {8}, ann::Region{Cells{{32, 32}, {}}}},
                            {4, {7, 1}, 1, {8}, ann::Region{Cells{{32, 32}, {{0, 17, 18, 19}}}}}};
    EXPECT_EQ(overlays(*result, masks), (std::vector<std::size_t>{1}));
    shapes[1].space.resource = 20;
    EXPECT_THROW((void)overlays(*result, shapes), std::invalid_argument);
}

TEST(Preview, LinkedViewsPreserveMissingSensorsAndOriginalPoint) {
    auto p = gallery();
    auto l = linked(p, 0, data::Focus{2, {7, 1}}, scene::Ref{{9, 3, 7}, 905});
    ASSERT_EQ(l.views.size(), 3u);
    EXPECT_EQ(l.views[1].slot.state, data::Availability::missing);
    EXPECT_EQ(l.element->index, 905u);
    EXPECT_EQ(l.object->object.id, 7u);
    EXPECT_THROW((void)linked(p, 0, {}, scene::Ref{{9, 3, 8}, 1}), std::invalid_argument);
    EXPECT_THROW((void)linked(p, 0, data::Focus{2, {7, 2}}), std::invalid_argument);
}

} // namespace didpix::apps::explorer

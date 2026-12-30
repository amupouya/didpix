#include <didpix/apps/augmentor/labels.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::augmentor {

TEST(Labels, RetainLostSourcesAndDisconnectedFragmentsAcrossWarps) {
    std::array<std::byte, 100> b{};
    Original o{{{1, 7}, 3},
               img::View({b, img::DType::u8, tensor::Layout({10, 10})}, img::Format::gray)};
    Recipe recipe({},
                  {{5, {{Warp{pipe::Crop{0, 0}, 6, 10}}}}, {9, {{Warp{pipe::Pad{2, 0}, 10, 10}}}}});
    auto src = o.source();
    Workspace w;
    auto image = w.render(Replay(Sample(recipe, src, {2}), src), o);
    ann::Attachment path{1, {8, 1}, 2, {7}, ann::Line{{2, 1}, {9, 1}, {9, 7}, {2, 7}}};
    ann::Attachment box{2, {9, 1}, 2, {7}, geo::XYXY{7, 0, 9, 2}};
    pipe::Label input[]{{{7, 3}, path, 1}, {{7, 3}, box, 2}};
    auto evidence = labels(image, input);
    EXPECT_EQ(evidence.rows[0].fragments.size(), 1u);
    EXPECT_FALSE(evidence.rows[1].geometry);
    EXPECT_EQ(evidence.original[1].area, 4);
    ASSERT_EQ(evidence.events.size(), 3u);
    EXPECT_TRUE(evidence.events[1].lost);
    EXPECT_EQ(evidence.events[1].stage, 5u);
    EXPECT_THROW((void)labels(image, input, nullptr, {}, 2), std::length_error);
}

TEST(Labels, PreservePartialBoxAndRejectStaleInput) {
    std::array<std::byte, 10> b{};
    img::View v({b, img::DType::u8, tensor::Layout({1, 10})}, img::Format::gray);
    Image image{{{}, 10, 1, img::Format::gray},
                {},
                {},
                v.roi(0, 0, 6, 1),
                {{3, pipe::crop_map({10, 1}, {6, 1}, 0, 0), false}}};
    ann::Attachment box{2, {9, 1}, 2, {0}, geo::XYXY{4, 0, 8, 1}};
    pipe::Label l{{}, box, 2};
    auto e = labels(image, {&l, 1});
    EXPECT_EQ(e.events[0].visibility, .5);
    EXPECT_EQ(e.events[0].box, (geo::XYXY{4, 0, 6, 1}));
    ++l.origin.revision;
    EXPECT_THROW((void)labels(image, {&l, 1}), std::invalid_argument);
}

TEST(Labels, NoWarpMeasuresRotatedPolygonAndSparseMaskWithoutLosingIdentity) {
    std::array<std::byte, 16> bytes{};
    img::View pixels({bytes, img::DType::u8, tensor::Layout({4, 4})}, img::Format::gray);
    Image image{{{}, 4, 4, img::Format::gray}, {}, {}, pixels, {}};
    ann::Attachment obb{1, {1, 1}, 1, {0}, geo::OBB{2, 2, 2, 1, .5}};
    geo::Polys square{{{{0, 0}, {2, 0}, {2, 2}, {0, 2}}, {}}};
    ann::Attachment polygon{2, {2, 1}, 1, {0}, square};
    ann::Attachment mask{
        3, {3, 1}, 1, {0}, ann::Region{didpix::mask::Runs{{4, 4}, {{0, 0, 1, 3}, {0, 1, 1, 3}}}}};
    pipe::Label input[]{{{}, obb, 1}, {{}, polygon, 1}, {{}, mask, 1}};
    auto e = labels(image, input);
    EXPECT_TRUE(e.events.empty());
    ASSERT_EQ(e.original.size(), 3u);
    EXPECT_EQ(e.original[0].area, 2.);
    EXPECT_EQ(e.original[1].area, 4.);
    EXPECT_EQ(e.original[1].center, (geo::Point2{1, 1}));
    EXPECT_EQ(e.original[2].area, 4.);
    EXPECT_EQ(e.original[2].center, (geo::Point2{2, 1}));
    EXPECT_EQ(e.rows.at(2).evidence.witness.object.id, 3u);
    EXPECT_THROW((void)labels(image, input, nullptr, {.shapes = 2}), std::length_error);
}
} // namespace didpix::apps::augmentor

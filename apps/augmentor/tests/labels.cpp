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

} // namespace didpix::apps::augmentor

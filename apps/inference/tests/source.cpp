#include <didpix/apps/inference/source.hpp>
#include "fixture.hpp"
#include <gtest/gtest.h>

namespace didpix::apps::inference {

TEST(Source, FolderPreservesMissingRepeatedAndCorruptSlots) {
    auto png = media::encode_image(test::pixels());
    std::array keys{Key{3, 5, 0}, Key{4, 5, 0}, Key{6, 1, 0}};
    media::OpenFrame open = [&](size_t i) -> media::OpenFrame::result_type {
        if (i == 1) {
            return {};
        }
        return media::OpenFrame::result_type(std::in_place,
                                             std::span(png).first(i ? 10 : png.size()));
    };
    std::vector<media::FrameState> actual;
    images(keys, std::array<size_t, 4>{0, 1, 2, 0}, open, [&](const Frame &f) {
        actual.push_back(f.state);
        EXPECT_EQ(f.pixels.has_value(), f.state == media::FrameState::ready);
    });
    using S = media::FrameState;
    EXPECT_EQ(actual, (std::vector{S::ready, S::missing, S::corrupt, S::ready}));
    EXPECT_THROW(images(keys, std::array<size_t, 1>{3}, open, [](auto &) {}), std::out_of_range);
}

TEST(Source, RealVideoReportsRequestsPastTheEnd) {
    media::Image image{{16, 16, img::Format::rgb, img::DType::u8},
                       {img::DType::u8, {16, 16, 3}, 768}};
    auto data = media::encode_video(
        std::array{media::VideoSample{image.view(), 0}, media::VideoSample{image.view(), 43}});
    media::OpenFrame::result_type reader(std::in_place, data);
    media::Video decoder(*reader);
    std::vector<Key> keys;
    auto receive = [&](const Frame &f) { keys.push_back(f.key); };
    EXPECT_THROW(video(decoder, 7, 2, std::array<size_t, 2>{1, 0}, receive), std::invalid_argument);
    video(decoder, 7, 2, std::array<size_t, 3>{1, 1, 2}, receive);
    EXPECT_EQ(keys, (std::vector<Key>{{7, 2, 1, 43}, {7, 2, 1, 43}, {7, 2, 2}}));
}

} // namespace didpix::apps::inference

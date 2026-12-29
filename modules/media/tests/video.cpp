#include <didpix/media/video.hpp>
#include <gtest/gtest.h>

namespace didpix::media {

TEST(Video, VariableRateFramesDrainAndSeek) {
    tensor::Tensor pixels(tensor::DType::u8, {16, 32, 3}, 1536);
    pixels.write().flat()[0] = std::byte{211};
    img::View rgb(pixels.read(), img::Format::rgb);
    VideoSample frames[]{{rgb, 0}, {rgb, 30}, {rgb, 125}};
    auto bytes = encode_video(frames);
    Video v{io::Reader(bytes)};
    EXPECT_EQ(v.info().width, 32);
    EXPECT_EQ(v.info().codec, "ffv1");
    auto index = v.index();
    ASSERT_EQ(index.frames().size(), 3u);
    EXPECT_EQ(index.seek(30000000, Seek::exact)->ordinal, 1u);
    EXPECT_FALSE(v.next());
    auto f = v.seek(31);
    ASSERT_TRUE(f);
    EXPECT_EQ(f->stamp.pts, 125);
    EXPECT_EQ(f->view().bytes()[0], std::byte{211});
    EXPECT_FALSE(v.next());
}

TEST(Video, RejectDuplicatePtsAndShortOutput) {
    tensor::Tensor pixels(tensor::DType::u8, {16, 16, 3}, 768);
    img::View rgb(pixels.read(), img::Format::rgb);
    VideoSample frames[]{{rgb, 0}, {rgb, 0}};
    EXPECT_THROW((void)encode_video(frames), std::invalid_argument);
    frames[1].pts_ms = 40;
    EXPECT_THROW((void)encode_video(frames, {.encoded = 10}), std::length_error);
}

TEST(Video, LimitedRangeLumaUsesVideoBlackAndWhite) {
    // One independent YUV4MPEG frame with neutral chroma.
    std::string clip = "YUV4MPEG2 W32 H16 F25:1 Ip A1:1 C420jpeg XCOLORRANGE=LIMITED\nFRAME\n";
    clip.append(256, char(16));
    clip.append(256, char(235));
    clip.append(256, char(128));
    Video video{io::Reader(std::as_bytes(std::span(clip)))};
    auto frame = video.next();
    ASSERT_TRUE(frame);
    EXPECT_LE(int(frame->view().bytes().front()), 2);
    EXPECT_GE(int(frame->view().bytes().back()), 252);
    EXPECT_FALSE(video.next());
}

} // namespace didpix::media

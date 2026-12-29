#include <didpix/apps/cleaner/encode.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::cleaner {

TEST(Encode, FreshPayloadForEachCodec) {
    tensor::Tensor rgb(img::DType::u8, {3, 4, 3}, 36);
    img::View src(rgb.read(), img::Format::rgb);
    for (auto format : {media::Format::png, media::Format::jpeg, media::Format::webp}) {
        bool lossy = format == media::Format::jpeg;
        Output policy{{format, 95, !lossy}, lossy ? std::optional<double>(30) : std::nullopt};
        auto bytes = encode(src, policy);
        auto meta = media::metadata(io::Reader(bytes));
        EXPECT_EQ(meta.format, format);
        EXPECT_FALSE(meta.orientation);
        for (auto segment : meta.segments) {
            EXPECT_EQ(segment.tag, media::Tag::other);
        }
    }
}

TEST(Encode, LossMustBeExplicitAndFormatsCannotDropAlphaSilently) {
    EXPECT_THROW(validate({{media::Format::jpeg}}), std::invalid_argument);
    EXPECT_THROW(validate({{media::Format::webp, 75, false}}), std::invalid_argument);
    EXPECT_THROW(validate({{media::Format::tiff}}), media::Unsupported);
    tensor::Tensor rgba(img::DType::u8, {2, 2, 4}, 16);
    img::View src(rgba.read(), img::Format::rgba);
    EXPECT_THROW((void)encode(src, {{media::Format::jpeg, 90, false}, 32}), media::Unsupported);
    EXPECT_THROW((void)encode(src, {}, {.encoded = 10}), std::length_error);
}

} // namespace didpix::apps::cleaner

#include <didpix/apps/cleaner/verify.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::cleaner {

namespace {

media::Image blank() {
    return {{4, 4, img::Format::gray, img::DType::u8}, {img::DType::u8, {4, 4}, 16}};
}

} // namespace

TEST(Verify, InspectInteriorVerticesAndMaskRuns) {
    ann::Attachment line{1, {2, 3}, 4, {5}, ann::Line{{0, 0}, {1, 2}, {3, 3}}};
    ann::Attachment region{2, {2, 3}, 4, {5}, ann::Region{mask::Runs({4, 4}, {{0, 0, 1, 3}})}};
    pipe::Label labels[]{{{5, 6}, line, 7}, {{5, 6}, region, 7}};
    auto x = correct({5, 6}, blank(), labels);
    auto bytes = encode(x.image.view());
    Readback actual{x.origin, bytes, x.labels};
    EXPECT_TRUE(verify(x, {}, bytes, actual).passed());
    std::get<ann::Line>(*actual.labels[0].geometry)[1].x += .1;
    EXPECT_EQ(verify(x, {}, bytes, actual).row, 0u);
    actual.labels = x.labels;
    std::get<ann::Region>(*actual.labels[1].geometry).cells = mask::Runs({4, 4}, {{0, 0, 0, 2}});
    EXPECT_EQ(verify(x, {}, bytes, actual).row, 1u);
    actual.labels = x.labels;
    actual.labels[1].evidence.witness.category++;
    EXPECT_EQ(verify(x, {}, bytes, actual).issue, Issue::label);
    actual.labels.pop_back();
    EXPECT_EQ(verify(x, {}, bytes, actual).issue, Issue::count);
}

TEST(Verify, ReopenAndMeasureEvenWhenByteComparisonPasses) {
    auto x = correct({}, blank(), {});
    auto bytes = encode(x.image.view());
    Readback actual{x.origin, bytes, {}};
    actual.bytes.back() ^= std::byte{1};
    EXPECT_EQ(verify(x, {}, bytes, actual).issue, Issue::payload);
    actual.bytes = bytes;
    x.image.pixels.write().flat()[0] = std::byte{255};
    EXPECT_EQ(verify(x, {}, bytes, actual).issue, Issue::pixels);
    Output lossy{{media::Format::jpeg, 10, false}, 100};
    actual.bytes = encode(x.image.view(), lossy);
    EXPECT_EQ(verify(x, lossy, actual.bytes, actual).issue, Issue::pixels);
    lossy.min_db = 1;
    EXPECT_TRUE(verify(x, lossy, actual.bytes, actual).passed());
}

} // namespace didpix::apps::cleaner

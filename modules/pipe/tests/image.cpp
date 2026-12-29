#include <didpix/pipe/image.hpp>
#include <gtest/gtest.h>
#include <stdexcept>

namespace didpix::pipe {

namespace {

class Pixels : public testing::Test {
protected:
    std::array<unsigned char, 8> raw{1, 2, 3, 99, 4, 5, 6, 99};
    img::View input{
        {std::as_bytes(std::span(raw)), tensor::DType::u8, tensor::Layout({2, 3}, {4, 1})},
        img::Format::gray};
    tensor::Tensor storage{tensor::DType::u8, {5, 6}, 30};
    img::Writable canvas{storage.write(), img::Format::gray};
    img::Writable output = canvas.roi(0, 0, 3, 2);
    Sampling nearest{img::Sample::nearest};
};

} // namespace

TEST_F(Pixels, CropTouchesOnlyTheRequestedTile) {
    canvas.row(1)[2] = std::byte{55};
    auto result = transform(input, canvas.roi(0, 0, 2, 2), Crop{1, 0});
    EXPECT_EQ(canvas.row(0)[0], std::byte{2});
    EXPECT_EQ(canvas.row(1)[1], std::byte{6});
    EXPECT_EQ(canvas.row(1)[2], std::byte{55});
    EXPECT_EQ(result.source, (geo::XYXY{1, 0, 3, 2}));
    EXPECT_THROW((void)transform(input, output, Crop{-1, 0}), std::invalid_argument);
    EXPECT_THROW((void)transform(output.read(), output, Crop{0, 0}), std::invalid_argument);
}

TEST_F(Pixels, LabelPlanesAndValidityPreserveIDs) {
    EXPECT_THROW((void)transform(input, canvas, Resize{}, {}, Plane::categorical),
                 std::invalid_argument);
    auto result =
        transform(input, canvas, Letterbox{}, {img::Sample::nearest, img::Border::constant, {17}},
                  Plane::categorical);
    EXPECT_EQ(result.target, (geo::XYXY{0, 0, 6, 4}));
    EXPECT_EQ(canvas.row(3)[5], std::byte{6});
    EXPECT_EQ(canvas.row(4)[5], std::byte{17});
    auto pad = transform(input, canvas, Pad{1, 1}, nearest);
    EXPECT_EQ(pad.target, (geo::XYXY{1, 1, 4, 3}));
    EXPECT_EQ(canvas.row(1)[1], std::byte{1});
    EXPECT_THROW((void)transform(input, canvas, Pad{1, 1},
                                 {img::Sample::nearest, img::Border::constant, {2}},
                                 Plane::validity),
                 std::invalid_argument);
    (void)transform(input, canvas, Resize{}, nearest, Plane::categorical);
    EXPECT_EQ(canvas.row(4)[5], std::byte{6});
}

TEST_F(Pixels, DeclaredResamplingsAndOrientation) {
    (void)transform(input, output, Reflect{true, false});
    EXPECT_EQ(output.row(1)[0], std::byte{6});
    (void)transform(input, canvas.roi(0, 0, 2, 3), Orient{6});
    EXPECT_EQ(canvas.row(0)[0], std::byte{4});
    (void)transform(input, output, Project{geo::translate({1, 0})}, nearest);
    EXPECT_EQ(output.row(0)[0], std::byte{0});
    EXPECT_EQ(output.row(1)[1], std::byte{4});
    std::stop_source stop;
    stop.request_stop();
    EXPECT_THROW((void)transform(input, output, Resize{}, {}, Plane::color, stop.get_token()),
                 std::runtime_error);
}

TEST_F(Pixels, EffectiveThresholdAndNeighborhoods) {
    EXPECT_EQ(effect(input, output, Threshold{img::Threshold::fixed, 3}), 3);
    EXPECT_EQ(output.row(0)[2], std::byte{0});
    EXPECT_EQ(output.row(1)[0], std::byte{255});
    EXPECT_FALSE(effect(input, output, Morphology{img::Morph::dilate, 3, 3}));
    EXPECT_EQ(output.row(0)[0], std::byte{5});
    (void)effect(input, output, Tone{{img::curve(0, 1)}});
    EXPECT_EQ(output.row(1)[2], std::byte{255});
    (void)effect(input, output, Equalize{});
    EXPECT_EQ(output.row(0)[0], std::byte{0});
    EXPECT_EQ(output.row(1)[2], std::byte{255});
    raw.fill(77);
    for (const auto &op : std::array<Effect, 2>{Blur{3}, Sharpen{3}}) {
        (void)effect(input, output, op);
        EXPECT_EQ(output.row(0)[0], std::byte{77});
    }
    (void)effect(input, output, Canny{20, 40});
    EXPECT_EQ(output.row(0)[0], std::byte{0});
}

TEST_F(Pixels, DonorOrderAndOcclusionAreExplicit) {
    const std::array donors{Donor{{1, 1}, input.roi(0, 0, 2, 1), 1, 1},
                            Donor{{2, 1}, input.roi(2, 0, 1, 1), 1, 1}};
    output.row(0)[0] = std::byte{8};
    EXPECT_THROW((void)mosaic({}, input, output, donors, Overlap::reject), std::invalid_argument);
    EXPECT_EQ(output.row(0)[0], std::byte{8});
    auto placed = mosaic({}, input, output, donors, Overlap::last_wins);
    EXPECT_EQ(placed.back().origin, (Origin{2, 1}));
    EXPECT_EQ(output.row(1)[1], std::byte{3});
    EXPECT_EQ(output.row(1)[2], std::byte{2});
    auto mixed = mix({}, input, {1, 2}, input, output, .25);
    EXPECT_EQ(mixed[0].weight, .75);
    EXPECT_EQ(output.row(1)[2], std::byte{6});
    EXPECT_TRUE(occlude(input, output, mask::Runs({3, 2}, {{0, 0, 1, 3}}), {{32, 0, 0}}));
    EXPECT_EQ(output.row(0)[1], std::byte{32});
    EXPECT_EQ(output.row(1)[1], std::byte{5});
}

} // namespace didpix::pipe

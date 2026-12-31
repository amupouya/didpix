#include <didpix/apps/playground/run.hpp>
#include <gtest/gtest.h>

#include <cstring>

namespace didpix::apps::playground {

TEST(Run, InspectCropThresholdAndTerminalNormalization) {

    std::uint8_t raw[]{1, 10, 50, 5, 21, 30};
    img::View image({std::as_bytes(std::span(raw)), img::DType::u8, tensor::Layout({2, 3})},
                    img::Format::gray);
    Recipe recipe({1, 3}, {{1, Warp{pipe::Crop{1, 0}, 2, 2}},
                           {2, Effect{pipe::Threshold{img::Threshold::fixed, 20}}},
                           {3, pipe::Packing{img::Axes::chw, {{0, 2, -1}}}}});
    std::vector<data::Id> order;
    auto r = run(Plan(recipe, describe(image)), {{{1, 5}, 2}, image},
                 [&](const Record &step, const tensor::View &v) {
                     order.push_back(step.id);
                     if (step.id == 1) {
                         EXPECT_EQ(v.flat()[0], std::byte{10});
                     }
                 });
    EXPECT_EQ(order, (std::vector<data::Id>{1, 2, 3}));
    EXPECT_EQ(r.records()[1].cutoff, 20);
    ASSERT_TRUE(r.records()[0].placement);
    std::array<float, 4> values;
    std::memcpy(values.data(), r.view().flat().data(), sizeof(values));
    EXPECT_EQ(values, (std::array<float, 4>{-1, 509, 509, 509}));
    EXPECT_THROW((void)r.image(), std::logic_error);
    EXPECT_EQ(raw[2], 50);
}

TEST(Run, TerminalCropReleasesTheLargeSlotBeforeWriting) {
    constexpr size_t side = 256;
    std::vector<std::byte> bytes(side * side);
    for (size_t i = 0; i < bytes.size(); ++i) {
        bytes[i] = std::byte(i % 251);
    }
    img::View image({bytes, img::DType::u8, tensor::Layout({side, side})}, img::Format::gray);
    Recipe recipe({}, {{1, Warp{pipe::Crop{0, 0}, 256, 256}},
                       {2, Warp{pipe::Crop{8, 8}, 32, 32}},
                       {3, Warp{pipe::Crop{1, 2}, 4, 3}}});
    const Plan plan(recipe, describe(image), bytes.size() + 32 * 32);
    const std::byte *destination = nullptr;
    auto output = run(plan, {{}, image}, [&](const Record &record, const tensor::View &view) {
        if (record.id == 3) {
            EXPECT_EQ(view.storage().size(), 12u);
            destination = view.flat().data();
        }
    });
    EXPECT_EQ(output.view().flat().data(), destination);
    for (int y = 0; y < 3; ++y) {
        for (int x = 0; x < 4; ++x) {
            EXPECT_EQ(output.image().row(y)[x], bytes[(10 + y) * side + 9 + x]);
        }
    }
}

TEST(Run, IdentitySkipsRowPaddingAndHonorsCancellation) {
    std::array<std::byte, 6> b{std::byte{5}, std::byte{6}, std::byte{99}, std::byte{7},
                               std::byte{8}};
    img::View image({b, img::DType::u8, tensor::Layout({2, 2}, {3, 1})}, img::Format::gray);
    Plan p(Recipe({}), describe(image));
    auto r = run(p, {{}, image});
    EXPECT_EQ(r.image().bytes().size(), 4u);
    EXPECT_EQ(r.image().row(1)[0], std::byte{7});
    std::stop_source stop;
    stop.request_stop();
    EXPECT_THROW((void)run(p, {{}, image}, {}, stop.get_token()), data::Cancelled);
}

TEST(Run, PreservePaddingAndMapPerspectivePixelCenters) {
    std::uint8_t raw[]{3, 7, 9, 15};
    img::View image({std::as_bytes(std::span(raw)), img::DType::u8, tensor::Layout({2, 2})},
                    img::Format::gray);
    Recipe r(
        {},
        {{1, Warp{pipe::Letterbox{}, 4, 2, {img::Sample::nearest, img::Border::constant, {20}}}},
         {2, Warp{pipe::Project{geo::Map2({1, 0, 1, 0, 1, 0, 0, 0, 1})},
                  4,
                  2,
                  {img::Sample::nearest}}}});
    auto result = run(Plan(r, describe(image)), {{}, image});
    ASSERT_TRUE(result.records()[0].placement->target);
    EXPECT_EQ(result.records()[0].placement->target->x1, 1);
    auto row = result.image().row(1);
    EXPECT_EQ(row[0], std::byte{0});
    EXPECT_EQ(row[1], std::byte{20});
    EXPECT_EQ(row[2], std::byte{9});
    EXPECT_EQ(row[3], std::byte{15});
}

TEST(Run, ConstantColorAndZeroEdgesThroughPhotometricChain) {
    std::array<std::byte, 75> raw;
    raw.fill(std::byte{80});
    img::View image({raw, img::DType::u8, tensor::Layout({5, 5, 3})}, img::Format::bgr);
    Recipe r({}, {{1, Effect{pipe::Tone{{img::curve(.5)}}}},
                  {2, Effect{pipe::Saturation{0}}},
                  {3, Effect{pipe::Color{}, img::Format::gray}},
                  {4, Effect{pipe::Sharpen{3}}},
                  {5, Effect{pipe::Morphology{img::Morph::close, 3, 3}}},
                  {6, Effect{pipe::Canny{20, 100}}}});
    auto full =
        run(Plan(r, describe(image)), {{}, image}, [](const Record &step, const tensor::View &v) {
            for (auto x : v.flat()) {
                EXPECT_EQ(x, step.id == 6 ? std::byte{0} : std::byte{40});
            }
        });
    EXPECT_EQ(full.spec().format, img::Format::gray);
    EXPECT_EQ(full.records().size(), 6u);
}

} // namespace didpix::apps::playground

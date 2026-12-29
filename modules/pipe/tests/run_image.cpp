#include <didpix/pipe/run.hpp>
#include <gtest/gtest.h>
#include <algorithm>
#include <cstring>

namespace didpix::pipe {

TEST(RunImage, RecordedCropReusesPixelsAndSourceMeasurements) {
    const Type gray{Kind::image, "HW", "u8"};
    const Layout frame{{120, 100}, 1}, cropped{{120, 30}, 1};
    Graph graph({1,
                 {{0, "source", gray}},
                 {{1, {9, 1}, {{0, gray}}, {{0, gray}}}},
                 {{{{}, 0}, 1, 0}},
                 {{0, "crop", {1, 0}}}});
    Plan plan(std::move(graph), {frame}, {{1, {9, 1}, {cropped}}}, std::array<Id, 1>{0});
    Runner runner(std::move(plan), {{1,
                                     {9, 1},
                                     3,
                                     image_kernel(img::Format::gray, tensor::DType::u8, Crop{41, 0},
                                                  {}, Plane::color, 0)}});
    const RunKey key{1,
                     99,
                     5,
                     0,
                     false,
                     7,
                     "cpu",
                     0,
                     {{0, 5, 6, {120, 100}, gray}},
                     {{1, {9, 1}, 3, {{3, DrawKind::crop}}}}};
    const Recording recording(
        key, {{1, false, {{scope(key, 1, 3), CropChoice{Window{0, 0, 30, 120}, 1, false}}}}});
    std::vector<std::byte> bytes(12000);
    for (size_t i = 0; i < bytes.size(); ++i) {
        bytes[i] = std::byte(i % 251);
    }
    const std::array feeds{Feed{0, {5, 6}, frame, bytes}};
    auto result = runner.run(feeds, key, recording, ReplayMode::exact,
                             {.mode = TraceMode::all, .capture_bytes = 3600});
    auto &image = result.outputs.front();
    EXPECT_EQ(result.trace.captured(), 3600u);
    for (size_t y = 0; y < 120; ++y) {
        EXPECT_TRUE(std::ranges::equal(image.bytes().subspan(30 * y, 30),
                                       std::span(bytes).subspan(100 * y, 30)));
    }

    constexpr std::array left{2., 4., 6., 8., 10., 12., 14., 16., 24., 26., 28., 30.};
    std::vector<ann::Attachment> shapes;
    for (size_t i = 0; i < left.size(); ++i) {
        shapes.push_back(
            {i, {i + 1, 1}, 2, {5}, geo::XYXY{left[i], 10. * i, left[i] + 10, 10. * i + 10}});
    }
    std::vector<Label> inputs;
    for (const auto &shape : shapes) {
        inputs.push_back({{5, 6}, shape, 2});
    }
    const ann::Schema schema(1, {{2, "car"}});
    auto annotated =
        annotate(image, inputs, 1, ann::Policy(7, schema, {{2, ann::Action::drop, .7}}));
    const auto relaxed =
        evaluate(annotated.labels, 1, ann::Policy(8, schema, {{2, ann::Action::drop, .4}}));
    for (size_t i = 0; i < 12; ++i) {
        EXPECT_EQ(annotated.decisions[i].decision.action,
                  i >= 8 ? ann::Action::drop : ann::Action::keep);
        EXPECT_EQ(relaxed[i].decision.action, i >= 10 ? ann::Action::drop : ann::Action::keep);
    }
    EXPECT_TRUE(std::ranges::equal(image.bytes(), result.trace.entries()[0].bytes));
}

TEST(RunImage, TypedAdaptersPackAndQuantizeChannelRamp) {
    const Layout source{{1, 2, 3}, 1}, packed{{3, 1, 2}, 4}, codes{{3, 1, 2}, 1};
    std::array<uint8_t, 6> pixels{2, 4, 6, 8, 10, 12};
    std::array<float, 6> values{};
    std::array<uint8_t, 6> quantized{};
    std::array input{Read{0, source, std::as_bytes(std::span(pixels))}};
    std::array floats{Write{0, packed, std::as_writable_bytes(std::span(values))}};
    std::array output{Write{0, codes, std::as_writable_bytes(std::span(quantized))}};
    pack_kernel(img::Format::rgb, tensor::DType::u8, {img::Axes::chw, {{2, .5}, {1, .5}, {0, .5}}})(
        {input, floats, {}, {0, false, {}}, {}});
    EXPECT_EQ(values, (std::array<float, 6>{3, 6, 2, 5, 1, 4}));
    std::array normalized{Read{0, packed, std::as_bytes(std::span(values))}};
    convert_kernel(tensor::DType::f32, tensor::DType::u8,
                   Quantization{{1, 1, .5}, {}, 0})({normalized, output, {}, {0, false, {}}, {}});
    EXPECT_EQ(quantized, (std::array<uint8_t, 6>{3, 6, 2, 5, 2, 8}));
}

} // namespace didpix::pipe

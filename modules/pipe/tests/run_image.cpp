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

TEST(RunImage, PreviewHaloIncludesAnImpulseOutsideTheRequestedTile) {
    std::array<std::byte, 81> pixels{};
    pixels[4 * 9 + 2] = std::byte{255};
    const img::View source({pixels, tensor::DType::u8, tensor::Layout({9, 9})}, img::Format::gray);
    const Descriptor blur{1, {2, 1}, {{{9, 9}, 1}}, 0, 1};
    const auto region = preview(blur, 9, 9, {3, 3, 3, 3});
    const auto [x, y, w, h] = region.support;
    ASSERT_EQ(region.support, (Rect{2, 2, 5, 5}));
    tensor::Tensor full(tensor::DType::u8, {9, 9}, 81);
    tensor::Tensor tile(tensor::DType::u8, {h, w}, w * h);
    const img::Writable frame(full.write(), img::Format::gray);
    const img::Writable part(tile.write(), img::Format::gray);
    (void)effect(source, frame, Blur{3});
    (void)effect(source.roi(x, y, w, h), part, Blur{3});
    // The separable [1,2,1]/4 kernel contributes 2/16 across this boundary.
    EXPECT_EQ(part.row(2)[1], std::byte{32});
    for (int row = 0; row < 3; ++row) {
        EXPECT_TRUE(
            std::ranges::equal(frame.row(row + 3).subspan(3, 3), part.row(row + 1).subspan(1, 3)));
    }
}

TEST(RunImage, CapturesDistinguishDoubleNormalizationFromChannelReordering) {
    const Type raw{Kind::image, "HWC", "u8"}, scaled{Kind::image, "HWC", "f32"};
    const Layout input{{1, 2, 3}, 1}, output{{1, 2, 3}, 4};
    Graph graph(
        {4,
         {{0, "source", raw}},
         {{1, {7, 1}, {{0, raw}}, {{0, scaled}}}, {2, {7, 1}, {{0, scaled}}, {{0, scaled}}}},
         {{{{}, 0}, 1, 0}, {{1, 0}, 2, 0}},
         {{0, "tensor", {2, 0}}}});
    Plan plan(std::move(graph), {input}, {{1, {7, 1}, {output}}, {2, {7, 1}, {output}}},
              std::array<Id, 1>{0});
    const Packing half{img::Axes::hwc, {{0, .5}, {1, .5}, {2, .5}}};
    Runner runner(std::move(plan),
                  {{1, {7, 1}, 0, pack_kernel(img::Format::rgb, tensor::DType::u8, half)},
                   {2, {7, 1}, 1, pack_kernel(img::Format::rgb, tensor::DType::f32, half)}});
    const RunKey key{4,
                     0,
                     5,
                     0,
                     false,
                     1,
                     "cpu",
                     0,
                     {{0, 5, 2, input.shape, raw}},
                     {{1, {7, 1}, 0, {}}, {2, {7, 1}, 1, {}}}};
    const auto record = runner.resolve(key, {});
    // Equal channels alone cannot expose a swap. The second pixel can.
    const std::array<unsigned char, 6> pixels{8, 8, 8, 16, 32, 48};
    std::array feeds{Feed{0, {5, 2}, input, std::as_bytes(std::span(pixels))}};
    auto result = runner.run(
        feeds, key, record, ReplayMode::exact,
        {.mode = TraceMode::checkpoints, .capture_bytes = output.bytes(), .checkpoints = {1}});
    const auto entries = result.trace.entries();
    ASSERT_EQ(entries.size(), 2u);
    EXPECT_EQ(entries[1].capture, Capture::uncaptured);
    const std::array<float, 6> first{4, 4, 4, 8, 16, 24}, second{2, 2, 2, 4, 8, 12};
    EXPECT_TRUE(std::ranges::equal(entries[0].bytes, std::as_bytes(std::span(first))));
    EXPECT_TRUE(std::ranges::equal(result.outputs[0].bytes(), std::as_bytes(std::span(second))));
}

TEST(RunImage, OpaqueMaskExplainsTheFirstChangeWithoutCapturingPixels) {
    const Type gray{Kind::image, "HW", "u8"};
    const Layout frame{{1, 3}, 1};
    Graph graph({1,
                 {{0, "camera", gray}},
                 {{2, {7, 1}, {{0, gray}}, {{0, gray}}}},
                 {{{{}, 0}, 2, 0}},
                 {{0, "covered", {2, 0}}}});
    Plan plan(std::move(graph), {frame}, {{2, {7, 1}, {frame}}}, std::array<Id, 1>{0});

    // The single-pixel object and occluder have the same footprint.
    const Element object{{7, 2}, 10};
    const mask::Runs footprint({3, 1}, {{0, 0, 1, 2}});
    auto cover = [&](Call call) {
        auto &out = call.outputs.front();
        const tensor::Layout shape({1, 3});
        img::View input({call.inputs.front().bytes, tensor::DType::u8, shape}, img::Format::gray);
        img::Writable output({out.bytes, tensor::DType::u8, shape}, img::Format::gray);
        if (occlude(input, output, footprint, {{32, 0, 0}}, call.stop)) {
            out.changes.push_back({object, Change::occluded, 0, {}, "opaque overlay"});
        }
    };
    Runner runner(std::move(plan), {{2, {7, 1}, 8, cover}});
    const RunKey key{
        1, 0, 10, 0, false, 0, "cpu", 0, {{0, 7, 2, frame.shape, gray}}, {{2, {7, 1}, 8, {}}}};
    const auto record = runner.resolve(key, {});
    const std::array<unsigned char, 3> pixels{8, 17, 29};
    const std::array feeds{Feed{0, object.origin, frame, std::as_bytes(std::span(pixels))}};
    const auto result =
        runner.run(feeds, key, record, ReplayMode::exact, {.mode = TraceMode::decisions});
    EXPECT_EQ(result.outputs[0].bytes()[1], std::byte{32});
    EXPECT_EQ(result.trace.captured(), 0u);
    const auto first = result.trace.earliest(object);
    EXPECT_FALSE(first.incomplete);
    EXPECT_EQ(first.outputs, (std::vector<Wire>{{2, 0}}));
    const auto &change = result.trace.entries()[0].event.changes.at(0);
    EXPECT_EQ(change.change, Change::occluded);
    EXPECT_EQ(change.reason, "opaque overlay");
    EXPECT_EQ(change.visibility, 0);
}

} // namespace didpix::pipe

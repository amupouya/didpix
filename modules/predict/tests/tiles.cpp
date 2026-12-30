#include <didpix/predict/tiles.hpp>
#include <gtest/gtest.h>

namespace didpix::predict {

TEST(Tiles, AnchorsLastCropAndClampsOversizedDimensions) {
    Windows plan(11, 3, {5, 6, 1, 4});
    ASSERT_EQ(plan.size(), 3u);
    EXPECT_EQ(plan[0], (Window{0, 0, 5, 3}));
    EXPECT_EQ(plan[1], (Window{4, 0, 5, 3}));
    EXPECT_EQ(plan[2], (Window{6, 0, 5, 3}));
    EXPECT_THROW((void)plan[3], std::out_of_range);
    EXPECT_THROW(Windows(0, 3, {5, 6}), std::invalid_argument);
    EXPECT_THROW(Windows(3, 3, {5, 6, 5}), std::invalid_argument);
    EXPECT_THROW(Windows(11, 3, {5, 6, 1, 0, 2}), std::length_error);
}

TEST(Tiles, TiledDispatchKeepsOrderAndOnlySubmitsTheShortTail) {
    auto backend = model::onnx_cpu();
    if (!backend) {
        GTEST_SKIP();
    }
    const auto path = std::filesystem::path(__FILE__).parent_path() / "models/pixels.onnx";
    model::Artifact file{io::Reader{io::File{path}}};
    model::Graph graph(file);
    model::Session session(*backend, graph, file, {{"boxes", "detections"}});
    Recipe recipe{graph.digest(),
                  {"pixels", "image", "NHWC"},
                  {"boxes", "detections", "BNF"},
                  img::Format::rgb,
                  {2, 1},
                  {img::Axes::hwc, {{0}, {1}, {2}}},
                  {"boxes", "detections", {Format::xyxy, true}},
                  {{7}},
                  Activation::probability};
    Worker worker(session, recipe, ann::Schema(1, {{7, "cat"}}));
    const std::array<uint8_t, 6> bytes{0, 0, 2, 1, 1, 0};
    std::array<uint8_t, 18> strip{};
    for (size_t i = 0; i < 3; ++i) {
        std::copy(bytes.begin(), bytes.end(), strip.begin() + 6 * i);
    }
    img::View pixels{
        {std::as_bytes(std::span(strip)), tensor::DType::u8, tensor::Layout({1, 6, 3})},
        img::Format::rgb};
    size_t seen = 0;
    auto receive = [&](size_t total, std::span<const Request> jobs, Execution batch) {
        EXPECT_EQ(total, 3u);
        ASSERT_EQ(jobs.size(), seen ? 1u : 2u);
        ASSERT_EQ(batch.images.size(), jobs.size());
        for (const auto &prediction : batch.images) {
            ASSERT_EQ(prediction.regions.size(), 1u);
            EXPECT_EQ(prediction.regions[0].bounds.x1, 2 * seen);
            EXPECT_EQ(prediction.tile, seen + 1);
            ++seen;
        }
    };
    dispatch_tiles(worker, {1, 2}, pixels, {2, 1}, receive, {.items = 2});
    EXPECT_EQ(seen, 3u);
    EXPECT_EQ(session.history().inferences, 2u);
    std::stop_source stop;
    stop.request_stop();
    EXPECT_THROW(dispatch_tiles(worker, {1, 2}, pixels, {2, 1}, receive, {}, stop.get_token()),
                 std::runtime_error);
    EXPECT_EQ(session.history().inferences, 2u);
}
} // namespace didpix::predict

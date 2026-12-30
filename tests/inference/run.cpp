#include "detector.hpp"
#include <gtest/gtest.h>

namespace didpix::test {
namespace {

struct Workflow : testing::Test {
    Detector cpu{model::onnx_cpu().value()};
    // Two adjacent tiles. Only red contributes to the score.
    std::array<uint8_t, 24> pixels{0,   1, 3, 64,  2, 4, 192, 50, 60, 192, 50, 60,
                                   128, 5, 7, 192, 6, 8, 192, 50, 60, 192, 50, 60};
    img::View image{{std::as_bytes(std::span(pixels)), img::DType::u8, tensor::Layout({2, 4, 3})},
                    img::Format::rgb};
    app::Key key{42, 3, 8, 10};
    std::vector<app::Job> jobs = app::tiles(key, image, {2, 2});
};

TEST_F(Workflow, OneSessionKeepsEveryOfflineRequestIncludingTheTail) {
    std::vector<app::Job> frames(17, jobs.front());
    for (size_t i = 0; i < frames.size(); ++i) {
        frames[i].key.ordinal = i;
    }
    size_t seen = 0;
    auto receive = [&](app::Batch &&batch) {
        ASSERT_EQ(batch.keys.size(), batch.predictions.size());
        for (size_t i = 0; i < batch.keys.size(); ++i) {
            EXPECT_EQ(batch.keys[i].ordinal, seen);
            EXPECT_EQ(batch.predictions[i].id, ++seen);
            // Mean of 0, 64, 128 and 192 divided by 256.
            EXPECT_DOUBLE_EQ(batch.predictions[i].regions.at(0).score.value, .375);
        }
    };
    EXPECT_EQ(app::run(cpu.worker, frames, receive, {.items = 4}), 17u);
    EXPECT_EQ(seen, 17u);
    EXPECT_EQ(cpu.session.history().inferences, 5u);
    std::stop_source stop;
    auto cancel = [&](app::Batch &&) { stop.request_stop(); };
    EXPECT_EQ(app::run(cpu.worker, frames, cancel, {.items = 4}, stop.get_token()), 4u);
    EXPECT_EQ(cpu.session.history().inferences, 6u);
    EXPECT_THROW((void)app::run(cpu.worker, frames, {}, {}), std::invalid_argument);
}

TEST_F(Workflow, RetainedTileEvidenceMapsBackToTheOriginalPixels) {
    auto mosaic = app::tiled(cpu.worker, key, image, {2, 2}, {.confidence = .5}, {.items = 1});
    ASSERT_EQ(mosaic.batches.size(), 2u);
    app::Pin pin{key, {1, 2, 3, 1, 5, 6, 7, 8}, cpu.file.digest()};
    app::Evidence evidence(std::move(mosaic), pin);
    ASSERT_EQ(evidence.rows(0).size(), 2u);
    EXPECT_EQ(evidence.decision(0).below, (std::vector<size_t>{0}));
    EXPECT_EQ(evidence.decision(0).selection.kept, (std::vector<size_t>{1}));
    auto overlay = app::overlay(key, evidence.rows(0), evidence.decision(0).selection.kept);
    EXPECT_EQ(overlay.vertices.at(0), (app::Vertex{2, 0}));
    EXPECT_EQ(overlay.vertices.at(2), (app::Vertex{4, 2}));
    auto delivery =
        app::handoff(evidence, 0, pin, std::array{app::Payload{1, 15, 99}}, ann::Rejections({}));
    EXPECT_EQ(delivery.items.at(0).tile, 2u);
    EXPECT_DOUBLE_EQ(delivery.items.at(0).score.value, .75);
    EXPECT_EQ(delivery.items.at(0).proposal.state(), ann::Disposition::suggested);
}

TEST_F(Workflow, TiledTailUsesTheSameWindowsAndOneSession) {
    std::vector<uint8_t> rgb(11 * 7 * 3, 128);
    img::View frame{{std::as_bytes(std::span(rgb)), img::DType::u8, tensor::Layout({7, 11, 3})},
                    img::Format::rgb};
    const app::Grid grid{2, 2, 1, 1};
    const auto expected = app::tiles(key, frame, grid);
    const auto result = app::tiled(cpu.worker, key, frame, grid, {}, {.items = 13});
    ASSERT_EQ(result.windows.size(), 60u);
    ASSERT_EQ(result.regions.size(), 60u);
    EXPECT_EQ(result.batches.size(), 5u);
    EXPECT_EQ(cpu.session.history().inferences, 5u);
    for (size_t i = 0; i < 60; ++i) {
        EXPECT_EQ(result.windows[i], *expected[i].crop);
        EXPECT_EQ(result.regions[i].tile, i + 1);
        EXPECT_DOUBLE_EQ(result.regions[i].score.value, .5);
        const auto x = double(i % 10), y = double(i / 10);
        EXPECT_EQ(result.regions[i].bounds, (geo::XYXY{x, y, x + 2, y + 2}));
    }
    EXPECT_THROW((void)app::tiled(cpu.worker, key, frame, grid, {}, {.items = 0}),
                 std::invalid_argument);
}

TEST_F(Workflow, RejectsPartialMosaicsAndMismatchedCrops) {
    EXPECT_THROW((void)app::tiled(cpu.worker, key, image, {2, 2}, {}, {.capture = true}),
                 std::invalid_argument);
    EXPECT_THROW((void)app::tiled(cpu.worker, key, image, {2, 2}, {.nms = {.max_candidates = 1}}),
                 std::length_error);
    std::stop_source stop;
    stop.request_stop();
    EXPECT_THROW((void)app::tiled(cpu.worker, key, image, {2, 2}, {}, {}, stop.get_token()),
                 std::runtime_error);
    auto one = [&](app::Job job) {
        app::Batch result;
        job.tile = 1;
        auto n = app::run(cpu.worker, {&job, 1}, [&](app::Batch &&b) { result = std::move(b); });
        EXPECT_EQ(n, 1u);
        return result;
    };
    auto a = one(jobs[0]), b = one(jobs[1]);
    EXPECT_THROW((void)app::compare(a, b), std::invalid_argument);
}

TEST_F(Workflow, DetectsAnInputScaleChangeBeforeRawAndDecodedDifferences) {
    auto recipe = cpu.recipe;
    recipe.packing.channels.front().scale *= .5f;
    predict::Worker other(cpu.session, recipe, cpu.schema);
    auto pair = app::paired(other, cpu.worker, jobs, {}, {}, {}, {.capture = true});
    EXPECT_EQ(pair.comparison.first_observed, app::Boundary::input);
    ASSERT_TRUE(pair.comparison.raw);
    EXPECT_EQ(pair.comparison.raw->mismatches, 2u);
    EXPECT_EQ(pair.comparison.decoded_changes, (std::vector<size_t>{0, 1}));
    EXPECT_EQ(pair.comparison.selected_changes, pair.comparison.decoded_changes);
    EXPECT_THROW((void)app::paired(other, cpu.worker, jobs, {}, {}, {}, {.items = 1}),
                 std::length_error);
}

#ifdef DIDPIX_TEST_CUDA
TEST_F(Workflow, CudaMatchesCpuOnTheSameTwoImageBatch) {
    Detector gpu(model::onnx_cuda({.arena_bytes = 128u << 20}).value());
    auto pair = app::paired(gpu.worker, cpu.worker, jobs, {}, {}, {}, {.capture = true});
    ASSERT_TRUE(pair.actual.profile->runtime.cuda);
    EXPECT_EQ(pair.actual.profile->runtime.device, "cuda:0");
    EXPECT_FALSE(pair.comparison.first_observed);
    EXPECT_EQ(pair.comparison.raw->count, 12u);
    EXPECT_DOUBLE_EQ(pair.actual.predictions[0].regions.at(0).score.value, .375);
    EXPECT_DOUBLE_EQ(pair.actual.predictions[1].regions.at(0).score.value, .75);
}
#endif
} // namespace
} // namespace didpix::test

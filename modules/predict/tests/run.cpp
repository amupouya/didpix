#include <didpix/predict/run.hpp>
#include <gtest/gtest.h>

namespace didpix::predict {
namespace {
class Run : public testing::Test {
protected:
    void SetUp() override {
        auto backend = model::onnx_cpu();
        if (!backend) {
            GTEST_SKIP();
        }
        auto path = std::filesystem::path(__FILE__).parent_path() / "models/pixels.onnx";
        model::Artifact file{io::Reader{io::File{path}}};
        model::Graph graph(file);
        session = std::make_unique<model::Session>(*backend, graph, file,
                                                   model::Properties{{"boxes", "detections"}});
        recipe.digest = graph.digest();
    }

    std::unique_ptr<model::Session> session;
    ann::Schema schema{1, {{7, "cat"}}};
    Recipe recipe{"",
                  {"pixels", "image", "NHWC"},
                  {"boxes", "detections", "BNF"},
                  img::Format::rgb,
                  {2, 1},
                  {img::Axes::hwc, {{0}, {1, .5f}, {2}}},
                  {"boxes", "detections", {Format::xyxy, true}},
                  {{7, .25}},
                  Activation::probability};
    // Reshape exposes the two RGB pixels as one six-field detection row.
    std::array<uint8_t, 6> bytes{0, 0, 2, 1, 1, 0};
    img::View image{{std::as_bytes(std::span(bytes)), tensor::DType::u8, tensor::Layout({1, 2, 3})},
                    img::Format::rgb};
    Request item{4, {10, 9}, image};
};
} // namespace

TEST(QuantizedRun, ChannelFirstInputAndFieldFirstOutputUseIndependentScales) {
    auto backend = model::onnx_cpu();
    if (!backend) {
        GTEST_SKIP();
    }
    auto path = std::filesystem::path(__FILE__).parent_path() / "models/pixels_u8.onnx";
    model::Artifact file{io::Reader{io::File{path}}};
    model::Graph graph(file);
    model::Session session(*backend, graph, file, {{"boxes", "detections"}});
    Recipe r{graph.digest(),
             {"pixels", "image", "NCHW"},
             {"boxes", "detections", "BFN"},
             img::Format::rgb,
             {2, 1},
             {img::Axes::chw, {{0}, {1, .5f}, {2}}},
             {"boxes", "detections", {Format::xyxy, true}, true},
             {{7, .25}},
             Activation::probability};
    // The fixture only transposes and reshapes. Each output field therefore
    // uses the scale of the corresponding R, G or B input channel.
    r.encode = pipe::Quantization{{.25, .125, .5}, {}, 1, false};
    r.decode = pipe::Quantization{{.25, .125, .5, .25, .125, .5}, {}, 1, true};
    ann::Schema schema(4, {{7, "cat"}});
    std::array<uint8_t, 6> bytes{0, 0, 2, 1, 1, 0};
    img::View image{{std::as_bytes(std::span(bytes)), tensor::DType::u8, tensor::Layout({1, 2, 3})},
                    img::Format::rgb};
    Request item{4, {10, 9}, image};
    // The entire input budget is six bytes. A temporary float batch would need 24.
    Worker worker(session, r, schema);
    EXPECT_THROW((void)run(worker, {&item, 1}, {.workspace = 5}), std::length_error);
    auto result = run(worker, {&item, 1}, {.workspace = 6, .capture = true});
    ASSERT_TRUE(result.trace);
    constexpr std::array<uint8_t, 6> expected{0, 4, 0, 4, 4, 0};
    EXPECT_TRUE(
        std::ranges::equal(result.trace->input.read().flat(), std::as_bytes(std::span(expected))));
    const auto &region = result.images.at(0).regions.at(0);
    EXPECT_EQ(region.score.value, .5);
    EXPECT_EQ(region.bounds, (geo::XYXY{0, 0, 2, 1}));
    ASSERT_TRUE(result.trace);
    EXPECT_EQ(result.trace->output.read().flat()[4], std::byte{4});
    r.decode->scales.pop_back();
    EXPECT_THROW((void)run(Worker(session, r, schema), {&item, 1}), std::invalid_argument);
    EXPECT_EQ(session.history().inferences, 1u);
}

TEST_F(Run, WorkspaceRechecksLimitsAndNeverReusesCapturedPixels) {
    Worker worker(*session, recipe, schema);
    Workspace workspace;
    auto first = run_with(workspace, worker, {&item, 1});
    ASSERT_EQ(first.images.at(0).regions.size(), 1u);
    EXPECT_THROW((void)run_with(workspace, worker, {&item, 1}, {.workspace = 23}),
                 std::length_error);
    std::stop_source stop;
    stop.request_stop();
    EXPECT_THROW((void)run_with(workspace, worker, {&item, 1}, {}, stop.get_token()),
                 std::runtime_error);
    EXPECT_EQ(session->history().inferences, 1u);

    bytes[4] = 0;
    auto negative = run_with(workspace, worker, {&item, 1}, {.workspace = 24, .capture = true});
    ASSERT_TRUE(negative.trace);
    EXPECT_TRUE(negative.images.at(0).regions.empty());
    bytes[4] = 1;
    auto pair = std::array{item, Request{5, {11, 9}, image}};
    EXPECT_THROW((void)run_with(workspace, worker, pair, {.workspace = 47}), std::length_error);
    EXPECT_EQ(run_with(workspace, worker, pair, {.workspace = 48}).images.size(), 2u);
    auto tail = run_with(workspace, worker, {&item, 1}, {.workspace = 24, .capture = true});
    ASSERT_TRUE(tail.trace);
    EXPECT_EQ(tail.images.at(0).regions.at(0).score.value, .5);
    const std::array<float, 6> expected{0, 0, 2, 1, 0, 0};
    EXPECT_TRUE(std::ranges::equal(negative.trace->input.read().flat(),
                                   std::as_bytes(std::span(expected))));
    EXPECT_EQ(session->history().inferences, 4u);
}

TEST_F(Run, OneDispatchKeepsNegativeImagesAndOptionalBoundaries) {
    Worker w(*session, recipe, schema);
    auto negative = bytes;
    negative[4] = 0;
    img::View empty{
        {std::as_bytes(std::span(negative)), tensor::DType::u8, tensor::Layout({1, 2, 3})},
        img::Format::rgb};
    auto result = run(w, std::array{item, Request{5, {11, 9}, empty}}, {.capture = true});
    EXPECT_EQ(session->history().inferences, 1u);
    ASSERT_EQ(result.images.size(), 2u);
    auto &region = result.images.at(0).regions.at(0);
    EXPECT_EQ(region.bounds, (geo::XYXY{0, 0, 2, 1}));
    EXPECT_EQ(region.score.value, .5);
    EXPECT_EQ(region.score.label, 7u);
    EXPECT_TRUE(result.images[1].regions.empty());
    EXPECT_EQ(result.images[1].id, 5u);
    ASSERT_TRUE(result.trace);
    EXPECT_EQ(result.trace->input.read().flat().size(), 48u);
    EXPECT_EQ(difference(*result.trace, *result.trace, true).count, 12u);
}

TEST_F(Run, RestoresCroppedPixelsToTheFullFrame) {
    std::array<uint8_t, 12> pixels{0, 0, 0, 0, 0, 2, 1, 1, 0, 0, 0, 0};
    img::View frame{
        {std::as_bytes(std::span(pixels)), tensor::DType::u8, tensor::Layout({1, 4, 3})},
        img::Format::rgb};
    Request tile{3, {8, 1}, frame, 2, Window{1, 0, 2, 1}};
    auto result = run(Worker(*session, recipe, schema), {&tile, 1});
    EXPECT_EQ(result.images.at(0).regions.at(0).bounds, (geo::XYXY{1, 0, 3, 1}));
    EXPECT_FALSE(result.trace);
}

TEST_F(Run, NearestResizeUsesTheRecordedPixelEdgeMap) {
    std::array<uint8_t, 12> pixels{0, 0, 2, 0, 0, 2, 1, 1, 0, 1, 1, 0};
    img::View frame{
        {std::as_bytes(std::span(pixels)), tensor::DType::u8, tensor::Layout({1, 4, 3})},
        img::Format::rgb};
    Request request{3, {8, 1}, frame};
    recipe.sampling.method = img::Sample::nearest;
    auto result = run(Worker(*session, recipe, schema), {&request, 1});
    EXPECT_EQ(result.images.at(0).regions.at(0).bounds, (geo::XYXY{0, 0, 4, 1}));
}

TEST_F(Run, SavedProfilesUseTheSameDetectorRulesWithoutDispatch) {
    auto profile = Worker(*session, recipe, schema).profile();
    validate(profile, schema);
    profile.recipe.detector.head.top = 2;
    EXPECT_THROW(validate(profile, schema), std::invalid_argument);
    EXPECT_EQ(session->history().inferences, 0u);
}

TEST_F(Run, RejectsAmbiguityAndBudgetsBeforeDispatch) {
    auto bad = recipe;
    bad.output.axes = "BFN";
    EXPECT_THROW((void)Worker(*session, bad, schema), std::invalid_argument);
    bad = recipe;
    bad.digest = "stale";
    EXPECT_THROW((void)Worker(*session, bad, schema), std::invalid_argument);
    bad = recipe;
    bad.decode = pipe::Quantization{{.5}, {}, {}, true};
    EXPECT_THROW((void)Worker(*session, bad, schema), std::invalid_argument);
    Worker w(*session, recipe, schema);
    EXPECT_THROW((void)run(w, std::array{item, item}), std::invalid_argument);
    EXPECT_THROW((void)run(w, {&item, 1}, {.workspace = 23}), std::length_error);
    std::stop_source stop;
    stop.request_stop();
    EXPECT_ANY_THROW((void)run(w, {&item, 1}, {}, stop.get_token()));
    EXPECT_EQ(session->history().inferences, 0u);
}

TEST_F(Run, RejectNonadjacentDuplicatesWithoutReorderingValidRequests) {
    Worker worker(*session, recipe, schema);
    std::array batch{item, item, item};
    batch[1].id = 2;
    EXPECT_THROW((void)run(worker, batch), std::invalid_argument);
    EXPECT_EQ(session->history().inferences, 0u);
    batch[2].id = 3;
    auto out = run(worker, batch);
    ASSERT_EQ(out.images.size(), 3u);
    EXPECT_EQ(out.images[0].id, 4u);
    EXPECT_EQ(out.images[1].id, 2u);
    EXPECT_EQ(out.images[2].id, 3u);
    EXPECT_EQ(session->history().inferences, 1u);
}

} // namespace didpix::predict

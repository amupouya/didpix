#include "fixture.hpp"
#include <didpix/apps/benchmark/pipeline.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::benchmark {
TEST(Pipeline, DecodeOnceThenRenderAndRejectWrongId) {
    auto cpu = model::onnx_cpu();
    if (!cpu) {
        GTEST_SKIP();
    }
    auto path =
        std::filesystem::path(__FILE__).parent_path().parent_path().parent_path().parent_path() /
        "modules/predict/tests/models/pixels.onnx";
    model::Artifact file{io::Reader{io::File{path}}};
    model::Graph graph(file);
    model::Session session(*cpu, graph, file, {{"boxes", "detections"}});
    predict::Recipe recipe{graph.digest(),
                           {"pixels", "image", "NHWC"},
                           {"boxes", "detections", "BNF"},
                           img::Format::rgb,
                           {2, 1},
                           {img::Axes::hwc, {{0}, {1, .5f}, {2}}},
                           {"boxes", "detections", {predict::Format::xyxy, true}},
                           {{7, .25}},
                           predict::Activation::probability};
    ann::Schema schema{1, {{7, "cat"}}};
    predict::Worker w(session, recipe, schema);
    std::array<uint8_t, 6> bytes{0, 0, 2, 1, 1, 0};
    img::View image{{std::as_bytes(std::span(bytes)), tensor::DType::u8, tensor::Layout({1, 2, 3})},
                    img::Format::rgb};
    auto s = test::spec();
    s.scope = Scope::pipeline;
    s.preprocessing = "RGB";
    s.postprocessing = "boxes";
    auto p = plan({"frames", false, 0, {{4, 1, {1, 2, 3}}, {5, 1, {1, 2, 3}}}}, {&s, 1},
                  {.warmups = 0, .blocks = 1});
    size_t reads = 0, draws = 0;
    auto result = run(p, [&](size_t, size_t) {
        return Worker{[&](Call c) {
            (void)pipeline(
                w, c,
                [&](const Sample &row) {
                    ++reads;
                    return predict::Request{row.id, {10, 9}, image};
                },
                {},
                [&](auto rows) {
                    ++draws;
                    EXPECT_EQ(rows[0].id, c.rows[0].id);
                });
        }};
    });
    ASSERT_TRUE(result.runs[0].issue.empty());
    EXPECT_EQ(reads, 3u);
    EXPECT_EQ(draws, 3u);
    EXPECT_EQ(result.runs[0].blocks[0].samples[0].trace.events().size(), 5u);
    auto bad = run(p, [&](size_t, size_t) {
        return Worker{[&](Call c) {
            (void)pipeline(w, c,
                           [&](const Sample &) { return predict::Request{9, {10, 9}, image}; });
        }};
    });
    EXPECT_FALSE(bad.runs[0].issue.empty());
    EXPECT_EQ(session.history().inferences, 3u);
}
} // namespace didpix::apps::benchmark

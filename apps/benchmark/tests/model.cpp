#include "fixture.hpp"
#include <didpix/apps/benchmark/model.hpp>
#include <gtest/gtest.h>
#include <algorithm>

namespace didpix::apps::benchmark {
TEST(Model, NamedSharedBiasAndSelectedOutputsWithNoReload) {
    auto cpu = model::onnx_cpu();
    if (!cpu) {
        GTEST_SKIP();
    }
    auto path =
        std::filesystem::path(__FILE__).parent_path().parent_path().parent_path().parent_path() /
        "modules/model/tests/models/affine.onnx";
    model::Artifact file{io::Reader{io::File{path}}};
    model::Session session(*cpu, model::Graph(file), file,
                           {{"y", "response"}, {"positive", "raw"}});
    auto s = identify(test::spec(), session);
    EXPECT_EQ(s.device, session.identity().device);
    EXPECT_EQ(s.model, session.identity().digest);
    std::array<float, 2> x{3, 5}, bias{2, 1};
    auto view = [](auto &v, tensor::Shape shape) {
        return tensor::View(std::as_bytes(std::span(v)), tensor::DType::f32, tensor::Layout(shape));
    };
    std::array inputs{model::Input{"bias", view(bias, {2})}, model::Input{"x", view(x, {1, 2})}};
    auto p = plan({"data", false, 0, {{1, 1, {2}}}}, {&s, 1}, {.warmups = 1, .blocks = 2});
    const std::array<float, 2> expected{8, -4};
    auto result = run(p, [&](size_t, size_t) {
        return Worker{[&](Call c) {
            auto y = dispatch(session, c, {inputs, {}, 1});
            ASSERT_EQ(y.outputs.size(), 2u);
            EXPECT_TRUE(
                std::ranges::equal(y.outputs[0].read().flat(), std::as_bytes(std::span(expected))));
        }};
    });
    ASSERT_EQ(result.runs[0].blocks.size(), 2u);
    EXPECT_EQ(session.history().warmups, 2u);
    EXPECT_EQ(session.history().inferences, 2u);
    EXPECT_EQ(result.runs[0].blocks[0].samples[0].trace.at(Stage::execute)->completion,
              Completion::combined);
    auto invalid = run(p, [&](size_t, size_t) {
        return Worker{[&](Call c) { (void)dispatch(session, c, {inputs, {}}); }};
    });
    EXPECT_FALSE(invalid.runs[0].issue.empty());
    EXPECT_EQ(session.history().inferences, 2u);
}

TEST(Model, UnbatchedTensorRepresentsOneIndependentSample) {
    auto cpu = model::onnx_cpu();
    if (!cpu) {
        GTEST_SKIP();
    }
    auto path =
        std::filesystem::path(__FILE__).parent_path().parent_path().parent_path().parent_path() /
        "modules/model/tests/models/nonzero.onnx";
    model::Artifact file{io::Reader{io::File{path}}};
    model::Session session(*cpu, model::Graph(file), file, {{"indices", "raw"}});
    auto s = identify(test::spec(), session);
    std::array<float, 4> values{0, 7, 5, 0};
    std::array feed{model::Input{
        "x", {std::as_bytes(std::span(values)), tensor::DType::f32, tensor::Layout({2, 2})}}};
    std::array outputs{model::Output{"indices", tensor::Shape{2, 2}}};
    auto p = plan({"grid", true, 0, {{1, 1, {2, 2}}}}, {&s, 1}, {.warmups = 0, .blocks = 1});
    auto x = run(std::move(p), [&](size_t, size_t) {
        return Worker{[&](Call c) {
            const auto result = dispatch(session, c, {feed, outputs, std::nullopt});
            std::array<int64_t, 4> expected{0, 1, 1, 0};
            EXPECT_TRUE(std::ranges::equal(result.outputs.at(0).read().flat(),
                                           std::as_bytes(std::span(expected))));
        }};
    });
    EXPECT_TRUE(x.runs.at(0).issue.empty());
}
} // namespace didpix::apps::benchmark

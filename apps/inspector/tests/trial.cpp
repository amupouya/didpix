#include <didpix/apps/inspector/trial.hpp>
#include "fixture.hpp"
#include <gtest/gtest.h>

namespace didpix::apps::inspector {

TEST(Trial, ActualCpuOutputsAndBoundedPrefixes) {
    auto cpu = model::onnx_cpu();
    if (!cpu) {
        GTEST_SKIP();
    }
    Artifact a(test::reader());
    Meaning outputs[]{{"y", "response"}, {"positive", "raw"}};
    Assessment preflight(a, cpu->profile(), {outputs});
    ASSERT_TRUE(preflight.ready());
    model::Session session(*cpu, a.graph(), a.snapshot(), preflight.mapping().roles);
    std::array<float, 2> x{3, 5}, bias{2, 1};
    model::Input inputs[]{
        {"x", {std::as_bytes(std::span(x)), tensor::DType::f32, tensor::Layout({1, 2})}},
        {"bias", {std::as_bytes(std::span(bias)), tensor::DType::f32, tensor::Layout({2})}}};
    model::Output selection[]{{"y"}, {"positive"}};
    auto r = trial(preflight, session, inputs, selection, {.values = 3});
    EXPECT_EQ(r.input_bytes, 16u);
    EXPECT_EQ(r.output_bytes, 16u);
    ASSERT_EQ(r.samples.size(), 2u);
    EXPECT_EQ(r.samples[0].prefix, (std::vector<long double>{8, -4}));
    EXPECT_EQ(r.samples[1].prefix, (std::vector<long double>{8}));
    EXPECT_EQ(r.samples[1].stats.minimum, 0);
    EXPECT_TRUE(r.samples[1].truncated);
    EXPECT_EQ(session.history().inferences, 1u);
}

TEST(Trial, NoInvocationOnUnknownRolesStaleMappingOrLimits) {
    struct Never final : model::Kernel {
        void execute(std::span<const tensor::View>, std::span<const model::Destination>,
                     std::stop_token) override {
            FAIL();
        }
    };

    model::Backend backend({"fake", "1", "cpu", 10, {{"", 17}}, {tensor::DType::f32}},
                           [](auto &, auto &, auto &, auto) { return std::make_unique<Never>(); });
    Artifact a(test::reader());
    Meaning outputs[]{{"y", "raw"}, {"positive", "raw"}};
    Assessment ok(a, backend.profile(), {outputs});
    model::Session s(backend, a.graph(), a.snapshot(), ok.mapping().roles);
    EXPECT_EQ(s.history().inferences, 0u);
    Assessment missing(a, backend.profile());
    EXPECT_THROW((void)trial(missing, s, {}), std::invalid_argument);
    outputs[0].role = "scores";
    Assessment changed(a, backend.profile(), {outputs});
    EXPECT_THROW((void)trial(changed, s, {}), std::invalid_argument);
    EXPECT_THROW((void)trial(ok, s, {}, {}, {.outputs = 1}), std::length_error);
    EXPECT_THROW((void)trial(ok, s, {}), std::invalid_argument);
    EXPECT_EQ(s.history().inferences, 0u);
}

TEST(Trial, RejectReplacedExternalWeightsBeforeDispatch) {
    auto cpu = model::onnx_cpu();
    if (!cpu) {
        GTEST_SKIP();
    }
    Artifact a(test::reader("external.onnx"));
    Meaning outputs[]{{"y", "raw"}, {"positive", "raw"}};
    std::array<float, 3> weights{0, 2, -1};
    model::Files files;
    files.try_emplace("w.bin", io::Reader(std::as_bytes(std::span(weights))));
    Assessment first(a, cpu->profile(), {outputs}, files);
    model::Session session(*cpu, a.graph(), a.snapshot(), first.mapping().roles, files);
    weights[1] = 7;
    files.clear();
    files.try_emplace("w.bin", io::Reader(std::as_bytes(std::span(weights))));
    Assessment changed(a, cpu->profile(), {outputs}, files);
    ASSERT_TRUE(changed.ready());
    ASSERT_NE(changed.resources(), session.identity().files);
    std::array<float, 2> x{1, 2};
    model::Input inputs[]{
        {"x", {std::as_bytes(std::span(x)), tensor::DType::f32, tensor::Layout({1, 2})}},
        {"bias", {std::as_bytes(std::span(x)), tensor::DType::f32, tensor::Layout({2})}}};
    EXPECT_THROW((void)trial(changed, session, inputs), std::invalid_argument);
    EXPECT_EQ(session.history().inferences, 0u);
    auto valid = trial(first, session, inputs, std::array{model::Output{"y"}});
    EXPECT_EQ(valid.samples.at(0).prefix, (std::vector<long double>{3, 0}));
}

TEST(Trial, RequireExplicitDataDependentOutputCapacity) {
    auto cpu = model::onnx_cpu();
    if (!cpu) {
        GTEST_SKIP();
    }
    Artifact a(test::reader("nonzero.onnx"));
    Meaning output{"indices", "raw"};
    Assessment ready(a, cpu->profile(), {{&output, 1}});
    ASSERT_TRUE(ready.ready());
    model::Session session(*cpu, a.graph(), a.snapshot(), ready.mapping().roles);
    std::array<float, 4> data{0, 7, 5, 0};
    model::Input inputs[]{
        {"x", {std::as_bytes(std::span(data)), tensor::DType::f32, tensor::Layout({2, 2})}}};
    EXPECT_THROW((void)trial(ready, session, inputs), std::invalid_argument);
    EXPECT_EQ(session.history().inferences, 0u);
    auto run =
        trial(ready, session, inputs, std::array{model::Output{"indices", tensor::Shape{2, 2}}});
    EXPECT_EQ(run.samples.at(0).prefix, (std::vector<long double>{0, 1, 1, 0}));
}

} // namespace didpix::apps::inspector

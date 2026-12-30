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

} // namespace didpix::apps::inspector

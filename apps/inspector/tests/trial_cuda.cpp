#include <didpix/apps/inspector/trial.hpp>
#include "fixture.hpp"
#include <gtest/gtest.h>

namespace didpix::apps::inspector {
TEST(Trial, CudaConvolutionMatchesHandComputedValues) {
    auto backend = model::onnx_cuda({.arena_bytes = 128u << 20});
    ASSERT_TRUE(backend);
    Artifact a(test::reader("conv.onnx"));
    Meaning outputs[]{{"y", "raw"}};
    Assessment preflight(a, backend->profile(), {outputs});
    ASSERT_TRUE(preflight.ready());
    model::Session session(*backend, a.graph(), a.snapshot(), preflight.mapping().roles);
    const std::array<float, 9> x{1, 2, 3, 4, 5, 6, 7, 8, 9};
    const std::array inputs{model::Input{
        "x", {std::as_bytes(std::span(x)), tensor::DType::f32, tensor::Layout({1, 1, 3, 3})}}};
    auto result = trial(preflight, session, inputs);
    ASSERT_TRUE(result.identity.cuda);
    EXPECT_EQ(result.identity.device, "cuda:0");
    // Cross-correlate the four 2x2 windows with [[1,0],[-1,2]].
    ASSERT_EQ(result.samples.size(), 1u);
    EXPECT_EQ(result.samples.front().prefix, (std::vector<long double>{7, 9, 13, 15}));
    EXPECT_EQ(result.samples.front().stats.mean, 11);
    EXPECT_FALSE(result.samples.front().truncated);
}
} // namespace didpix::apps::inspector

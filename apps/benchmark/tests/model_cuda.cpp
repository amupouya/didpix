#include "fixture.hpp"
#include <didpix/apps/benchmark/model.hpp>
#include <didpix/model/cuda.hpp>
#include <gtest/gtest.h>
#include <algorithm>

namespace didpix::apps::benchmark {
TEST(Model, ResidentConvolutionUsesPreparedDeviceBuffers) {
    if (tensor::cuda_devices().empty()) {
        GTEST_SKIP();
    }
    auto gpu = model::onnx_cuda();
    auto path =
        std::filesystem::path(__FILE__).parent_path().parent_path().parent_path().parent_path() /
        "modules/model/tests/models/conv.onnx";
    model::Artifact file{io::Reader{io::File{path}}};
    model::Session session(*gpu, model::Graph(file), file, {{"y", "raw"}});
    auto s = identify(test::spec(), session);
    s.placement = Placement::resident;
    EXPECT_EQ(s.device, "cuda:0");
    auto p = plan({"conv", true, 0, {{1, 1, {1, 3, 3}}}}, {&s, 1}, {.warmups = 1, .blocks = 3});
    tensor::CudaPool pool(0, 52);
    auto type = tensor::DType::f32;
    std::array input{model::Resident{"x", pool.allocate(type, {1, 1, 3, 3})}};
    std::array output{model::Resident{"y", pool.allocate(type, {1, 1, 2, 2})}};
    std::array<float, 9> x{1, 2, 3, 4, 5, 6, 7, 8, 9};
    (void)input[0].value.upload({std::as_bytes(std::span(x)), type, tensor::Layout({1, 1, 3, 3})});
    auto result = run(p, [&](size_t, size_t) {
        return Worker{[&](Call c) { resident(session, c, input, output); }};
    });
    ASSERT_TRUE(result.runs[0].issue.empty());
    EXPECT_EQ(session.history().inferences, 3u);
    std::array<float, 4> y;
    (void)output[0].value.download(
        {std::as_writable_bytes(std::span(y)), type, tensor::Layout({1, 1, 2, 2})});
    EXPECT_EQ(y, (std::array<float, 4>{7, 9, 13, 15}));
}

TEST(Model, Binary16HostOutputsOnStrictCuda) {
    if (tensor::cuda_devices().empty()) {
        GTEST_SKIP();
    }
    auto gpu = model::onnx_cuda();
    auto path =
        std::filesystem::path(__FILE__).parent_path().parent_path().parent_path().parent_path() /
        "modules/model/tests/models/conv16.onnx";
    model::Artifact file{io::Reader{io::File{path}}};
    model::Session session(*gpu, model::Graph(file), file, {{"y", "raw"}});
    auto s = identify(test::spec(), session);
    s.precision = "f16";
    auto p = plan({"conv16", true, 0, {{1, 1, {1, 3, 3}}}}, {&s, 1}, {.warmups = 0, .blocks = 1});
    // Exact binary16 values 1 through 9. The 2x2 filter [[1,0],[-1,2]] gives 7,9,13,15.
    const std::array<uint16_t, 9> x{0x3c00, 0x4000, 0x4200, 0x4400, 0x4500,
                                    0x4600, 0x4700, 0x4800, 0x4880};
    const std::array<uint16_t, 4> y{0x4700, 0x4880, 0x4a80, 0x4b80};
    const std::array inputs{model::Input{
        "x", {std::as_bytes(std::span(x)), tensor::DType::f16, tensor::Layout({1, 1, 3, 3})}}};
    auto result = run(std::move(p), [&](size_t, size_t) {
        return Worker{[&](Call c) {
            const auto response = dispatch(session, c, {inputs, {}});
            EXPECT_TRUE(std::ranges::equal(response.outputs.at(0).read().flat(),
                                           std::as_bytes(std::span(y))));
        }};
    });
    ASSERT_TRUE(result.runs.at(0).issue.empty());
    EXPECT_EQ(result.runs[0].blocks[0].samples[0].trace.at(Stage::execute)->clock, Clock::wall);
}
} // namespace didpix::apps::benchmark

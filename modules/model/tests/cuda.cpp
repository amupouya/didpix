#include <didpix/model/cuda.hpp>
#include <gtest/gtest.h>

namespace didpix::model {
namespace {
using tensor::DType;
const Properties roles{{"positive", "raw"}, {"y", "raw"}};

Artifact fixture() {
    auto path = std::filesystem::path(__FILE__).parent_path() / "models/affine.onnx";
    return Artifact(io::Reader(io::File(path)));
}
} // namespace

TEST(ResidentCuda, ChainRowViewsAndKeepIntermediatesOnDevice) {
    if (tensor::cuda_devices().empty()) {
        GTEST_SKIP();
    }
    auto artifact = fixture();
    auto backend = onnx_cuda({.arena_bytes = 128u << 20, .io_bytes = 40});
    Session session(*backend, Graph(artifact), artifact, roles);
    ASSERT_TRUE(session.identity().cuda);
    EXPECT_EQ(session.identity().cuda->io_bytes, 40u);
    tensor::CudaPool pool(0, 56);
    auto rows = pool.allocate(DType::f32, {6, 2});
    auto bias = pool.allocate(DType::f32, {2});
    const std::array<float, 4> source{1, 2, -4, -1};
    const std::array<float, 2> b{1, 1};
    ASSERT_EQ(rows.rows(0, 2)
                  .upload({std::as_bytes(std::span(source)), DType::f32, tensor::Layout({2, 2})})
                  .bytes,
              16u);
    ASSERT_EQ(bias.upload({std::as_bytes(std::span(b)), DType::f32, tensor::Layout({2})}).bytes,
              8u);

    std::array inputs{Resident{"bias", bias}, Resident{"x", rows.rows(0, 2)}};
    std::array outputs{Resident{"y", rows.rows(2, 2)}};
    auto owner = std::make_shared<tensor::CudaBuffer>(rows);
    auto external = [&](size_t first, bool writable) {
        auto slice = rows.rows(first, 2);
        return tensor::CudaBuffer::borrow({0, slice.address(), 16, owner, writable}, DType::f32,
                                          {2, 2}, nullptr);
    };
    inputs[1].value = external(0, false);
    outputs[0].value = external(2, false);
    EXPECT_THROW((void)run_device(session, inputs, outputs), std::invalid_argument);
    EXPECT_EQ(session.history().inferences, 0u);
    outputs[0].value = external(2, true);
    EXPECT_TRUE(run_device(session, inputs, outputs, {}, Phase::warmup));
    inputs[1].value = outputs[0].value;
    outputs[0] = {"positive", rows.rows(4, 2)};
    EXPECT_FALSE(run_device(session, inputs, outputs));
    std::array<float, 4> result{};
    ASSERT_EQ(outputs[0]
                  .value
                  .download({std::as_writable_bytes(std::span(result)), DType::f32,
                             tensor::Layout({2, 2})})
                  .bytes,
              16u);
    // relu((x * [2,-1] + 1) * [2,-1] + 1)
    EXPECT_EQ(result, (std::array<float, 4>{7, 2, 0, 0}));
    EXPECT_EQ(session.history().warmups, 1u);
    EXPECT_EQ(session.history().inferences, 1u);
    EXPECT_EQ(pool.used(), 56u);
}

TEST(ResidentCuda, RejectInvalidBindingsBeforeDispatch) {
    if (tensor::cuda_devices().empty()) {
        GTEST_SKIP();
    }
    auto artifact = fixture();
    Graph graph(artifact);
    Session gpu(*onnx_cuda({.io_bytes = 40}), graph, artifact, roles);
    Session cpu(*onnx_cpu(), graph, artifact, roles);
    tensor::CudaPool pool(0, 64);
    auto rows = pool.allocate(DType::f32, {5, 2});
    std::array inputs{Resident{"x", rows.rows(0, 2)},
                      Resident{"bias", pool.allocate(DType::f32, {2})}};
    std::array outputs{Resident{"y", rows.rows(2, 2)}, Resident{"positive", rows.rows(3, 2)}};
    const auto one = std::span(outputs).first(1);
    EXPECT_THROW((void)run_device(cpu, inputs, one), std::invalid_argument);
    EXPECT_THROW((void)run_device(gpu, inputs, {}), std::invalid_argument);
    EXPECT_THROW((void)run_device(gpu, inputs, outputs), std::length_error);
    EXPECT_THROW((void)run_device(gpu, inputs, one, {.outputs = 15}), std::length_error);
    EXPECT_THROW((void)run_device(gpu, inputs, one, {.inputs = 23}), std::length_error);
    std::stop_source stop;
    stop.request_stop();
    EXPECT_THROW((void)run_device(gpu, inputs, one, {.stop = stop.get_token()}),
                 std::runtime_error);
    outputs[0].value = rows.rows(1, 2);
    EXPECT_THROW((void)run_device(gpu, inputs, one), std::invalid_argument);
    outputs[0].value = rows.rows(2, 1);
    EXPECT_THROW((void)run_device(gpu, inputs, one), std::invalid_argument);
    outputs[0].value = pool.allocate(DType::i32, {2, 2});
    EXPECT_THROW((void)run_device(gpu, inputs, one), std::invalid_argument);
    inputs[1] = inputs[0];
    EXPECT_THROW((void)run_device(gpu, inputs, one), std::invalid_argument);
    EXPECT_EQ(gpu.history().inferences, 0u);
    EXPECT_EQ(gpu.history().failed, 0u);
}
} // namespace didpix::model

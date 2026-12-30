#include <didpix/model/invocation.hpp>
#include <didpix/model/run.hpp>
#include <gtest/gtest.h>
#include <algorithm>

namespace didpix::model {
namespace {
Artifact fixture(const char *name = "affine.onnx") {
    return Artifact(
        io::Reader(io::File(std::filesystem::path(__FILE__).parent_path() / "models" / name)));
}
} // namespace

namespace {
using tensor::DType;

template <class T, size_t N>
tensor::View view(const std::array<T, N> &values, tensor::Shape shape) {
    return {std::as_bytes(std::span(values)), DType::f32, tensor::Layout(std::move(shape))};
}
} // namespace

TEST(Run, ResolveOutputsBeforeFillingTheBoundInput) {
    const auto cpu = onnx_cpu();
    if (!cpu) {
        GTEST_SKIP();
    }
    auto artifact = fixture();
    Session session(*cpu, Graph(artifact), artifact, {{"y", "response"}, {"positive", "raw"}});
    std::array<float, 2> x{}, bias{2, 1};
    const std::array inputs{Input{"bias", view(bias, {2})}, Input{"x", view(x, {1, 2})}};
    const std::array outputs{Output{"y"}};
    EXPECT_THROW((void)Invocation(session, inputs, outputs, {.outputs = 7}), std::length_error);
    Invocation call(session, inputs, outputs);
    ASSERT_EQ(call.outputs().size(), 1u);
    EXPECT_EQ(call.outputs()[0].shape, (tensor::Shape{1, 2}));
    EXPECT_EQ(session.history().inferences, 0u);
    x = {3, 5};
    const auto result = call.execute();
    const std::array<float, 2> expected{8, -4};
    EXPECT_TRUE(
        std::ranges::equal(result.outputs.at(0).read().flat(), std::as_bytes(std::span(expected))));
    EXPECT_THROW((void)call.execute(), std::logic_error);
    std::stop_source stop;
    Invocation cancelled(session, inputs, outputs, {.stop = stop.get_token()});
    stop.request_stop();
    EXPECT_ANY_THROW((void)cancelled.execute());
    EXPECT_EQ(session.history().inferences, 1u);
}

TEST(Run, ExplicitOutputOrderAndMixedOwnershipSurviveAnotherCall) {
    const auto cpu = onnx_cpu();
    if (!cpu) {
        GTEST_SKIP();
    }
    auto artifact = fixture();
    Session session(*cpu, Graph(artifact), artifact, {{"y", "response"}, {"positive", "raw"}});
    std::array<float, 2> x{3, 5}, bias{2, 1}, out{};
    const std::array inputs{Input{"bias", view(bias, {2})}, Input{"x", view(x, {1, 2})}};
    const tensor::Writable dest(std::as_writable_bytes(std::span(out)), DType::f32,
                                tensor::Layout({1, 2}));
    const std::array outputs{Output{"positive", {}, dest}, Output{"y"}};
    const auto first = run(session, inputs, outputs, {}, Phase::warmup);
    EXPECT_TRUE(first.cold);
    EXPECT_EQ(first.owned_bytes, 8u);
    EXPECT_EQ(first.output_bytes, 16u);
    EXPECT_FALSE(first.outputs.at(0).owned());
    EXPECT_EQ(first.outputs[0].read().flat().data(), dest.flat().data());
    EXPECT_EQ(out, (std::array<float, 2>{8, 0}));
    x.fill(0);
    const auto second = run(session, inputs, std::array{Output{"y"}});
    EXPECT_FALSE(second.cold);
    ASSERT_EQ(second.outputs.size(), 1u);
    EXPECT_EQ(second.outputs.front().role, "response");
    EXPECT_TRUE(
        std::ranges::equal(second.outputs.front().read().flat(), std::as_bytes(std::span(bias))));
    const std::array<float, 2> expected{8, -4};
    EXPECT_TRUE(
        std::ranges::equal(first.outputs.at(1).read().flat(), std::as_bytes(std::span(expected))));
    EXPECT_EQ(session.history().warmups, 1u);
    EXPECT_EQ(session.history().inferences, 1u);
}

TEST(Run, NonzeroRequiresAConcreteCapacityBeforeInvocation) {
    const auto cpu = onnx_cpu();
    if (!cpu) {
        GTEST_SKIP();
    }
    auto artifact = fixture("nonzero.onnx");
    Session session(*cpu, Graph(artifact), artifact, {{"indices", "raw"}});
    const std::array<float, 4> data{0, 7, 5, 0};
    const std::array inputs{Input{"x", view(data, {2, 2})}};
    EXPECT_THROW((void)run(session, inputs), std::invalid_argument);
    const std::array outputs{Output{"indices", tensor::Shape{2, 2}}};
    EXPECT_THROW((void)run(session, inputs, outputs, {.outputs = 31}), std::length_error);
    EXPECT_EQ(session.history().inferences, 0u);
    auto result = run(session, inputs, outputs);
    const std::array<int64_t, 4> expected{0, 1, 1, 0};
    EXPECT_TRUE(
        std::ranges::equal(result.outputs.at(0).read().flat(), std::as_bytes(std::span(expected))));
}

TEST(Run, ZeroMatchesCanProduceAnEmptyIndexTensor) {
    const auto cpu = onnx_cpu();
    if (!cpu) {
        GTEST_SKIP();
    }
    auto artifact = fixture("nonzero.onnx");
    Session session(*cpu, Graph(artifact), artifact, {{"indices", "raw"}});
    const std::array<float, 4> data{};
    const std::array inputs{Input{"x", view(data, {2, 2})}};
    const std::array outputs{Output{"indices", tensor::Shape{2, 0}}};
    auto result = run(session, inputs, outputs, {.outputs = 0});
    EXPECT_EQ(result.output_bytes, 0u);
    EXPECT_TRUE(result.outputs.at(0).read().flat().empty());
}

TEST(Run, RealPerAxisQuantizationSaturatesAndRoundsTiesToEven) {
    const auto cpu = onnx_cpu();
    if (!cpu) {
        GTEST_SKIP();
    }
    auto artifact = fixture("quant.onnx");
    Session session(*cpu, Graph(artifact), artifact, {{"q", "raw"}});
    const std::array<float, 6> data{1, 2, -10, 1000, 1.25f, 3};
    auto result = run(session, std::array{Input{"x", view(data, {3, 2})}});
    const std::array<uint8_t, 6> expected{3, 11, 0, 255, 3, 12};
    EXPECT_TRUE(
        std::ranges::equal(result.outputs.at(0).read().flat(), std::as_bytes(std::span(expected))));
}

TEST(Run, BackendFailureCannotPublishAPartialResult) {
    class Broken : public Kernel {
        void execute(std::span<const tensor::View>, std::span<const Destination> out,
                     std::stop_token) override {
            out.front().value.flat().front() = std::byte{1};
            throw std::runtime_error("inference failed");
        }
    };

    Backend backend({"fake", "1", "cpu", 10, {{"", 17}}, {DType::f32, DType::u8}},
                    [](const auto &, const auto &, const auto &, Options) {
                        return std::make_unique<Broken>();
                    });
    auto artifact = fixture("quant.onnx");
    Session session(backend, Graph(artifact), artifact, {{"q", "raw"}});
    const std::array<float, 2> data{};
    EXPECT_THROW((void)run(session, std::array{Input{"x", view(data, {1, 2})}}),
                 std::runtime_error);
    EXPECT_EQ(session.history().failed, 1u);
    EXPECT_EQ(session.history().inferences, 0u);
}

TEST(Run, SlidingWindowsPreserveResultsAndRejectInvalidStorage) {
    auto cpu = onnx_cpu();
    if (!cpu) {
        GTEST_SKIP();
    }
    auto source = fixture();
    Session session(*cpu, Graph(source), source, {{"y", "raw"}, {"positive", "raw"}});
    const std::array<float, 8> x{1, 2, -4, -1, 3, 7, 0, 9};
    const std::array<float, 2> bias{1, 1};
    const Input inputs[]{{"bias", view(bias, {2})}, {"x", view(x, {4, 2})}};
    const Output outputs[]{{"y"}};
    const std::array<size_t, 1> rows{1};
    auto plan =
        RowInvocation::prepare(session, inputs, rows, 2, outputs, {.inputs = 24, .outputs = 16});
    ASSERT_TRUE(plan);
    const auto last = plan->execute(2);
    const auto first = plan->execute(0);
    const std::array<float, 4> end{7, -6, 1, -8}, start{3, -1, -7, 2};
    EXPECT_TRUE(std::ranges::equal(last.outputs[0].read().flat(), std::as_bytes(std::span(end))));
    EXPECT_TRUE(
        std::ranges::equal(first.outputs[0].read().flat(), std::as_bytes(std::span(start))));
    EXPECT_THROW((void)plan->execute(3), std::out_of_range);
    EXPECT_THROW((void)RowInvocation::prepare(session, inputs, rows, 0), std::invalid_argument);
    EXPECT_THROW((void)RowInvocation::prepare(session, inputs, std::array<size_t, 2>{1, 1}, 2),
                 std::invalid_argument);
    EXPECT_THROW((void)RowInvocation::prepare(session, inputs, std::array<size_t, 1>{2}, 2),
                 std::invalid_argument);
    tensor::Tensor borrowed(DType::f32, {2, 2}, 16);
    const Output supplied[]{{"y", {}, borrowed.write()}};
    EXPECT_THROW((void)RowInvocation::prepare(session, inputs, rows, 2, supplied),
                 std::invalid_argument);
    EXPECT_EQ(session.history().inferences, 2u);
}
} // namespace didpix::model

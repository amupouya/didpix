#include <didpix/model/inspect.hpp>
#include <gtest/gtest.h>

namespace didpix::model {
namespace {
Artifact fixture(const char *name = "affine.onnx") {
    return Artifact(
        io::Reader(io::File(std::filesystem::path(__FILE__).parent_path() / "models" / name)));
}
} // namespace

TEST(Inspect, LogicalBytesExcludeRuntimeOverhead) {
    const Graph graph(fixture());
    auto missing = inspect(graph);
    EXPECT_FALSE(missing.inputs);
    EXPECT_FALSE(missing.outputs);
    EXPECT_EQ(missing.unresolved.size(), 3u);
    auto report = inspect(graph, {{"N", 3}});
    EXPECT_EQ(report.weights, 8);
    EXPECT_EQ(report.elements, 2u);
    EXPECT_EQ(report.inputs, 32);
    EXPECT_EQ(report.outputs, 48);
    EXPECT_EQ(report.operators.at({"", "Mul"}), 1u);
    EXPECT_THROW((void)inspect(graph, {{"N", SIZE_MAX}}), std::exception);
}

TEST(Inspect, PerAxisEvidenceRemainsUnknownWhenBudgetIsExhausted) {
    auto artifact = fixture("quant.onnx");
    auto report = inspect(Graph(artifact));
    const auto &q = report.quantization.at(0);
    EXPECT_EQ(q.axis, 1);
    EXPECT_EQ(q.tensor, "q");
    EXPECT_EQ(q.scales, (std::vector<double>{.5, 2}));
    EXPECT_EQ(q.zeros, (std::vector<double>{1, 10}));
    EXPECT_EQ(report.weights, 10);
    auto limited = inspect(Graph(artifact, {.coefficients = 0}));
    EXPECT_TRUE(limited.quantization.at(0).scales.empty());
    EXPECT_EQ(limited.quantization.at(0).scale, "scales");
}

TEST(Inspect, DataDependentOutputRemainsUnresolved) {
    const auto report = inspect(Graph(fixture("nonzero.onnx")), {{"N", 4}});
    EXPECT_EQ(report.inputs, 32);
    EXPECT_FALSE(report.outputs);
    EXPECT_EQ(report.unresolved.at(0), "indices");
}

TEST(Inspect, SharedRangesResolveOnceWithoutChangingDeclarations) {
    const Signature sig({{"in", tensor::DType::u8, std::vector<Dim>{{0, 10, "N"}}}},
                        {{"out", tensor::DType::i32, std::vector<Dim>{{10, 20, "N"}}}});
    auto result = describe(sig);
    EXPECT_EQ(result.resolved.at("N"), 10u);
    EXPECT_TRUE(result.inputs.front().dynamic);
    EXPECT_EQ(result.outputs.front().bytes, 40u);
    EXPECT_EQ(result.inputs.front().bytes, 10u);
    EXPECT_THROW((void)describe(sig, {{"N", 11}}), std::invalid_argument);
    EXPECT_THROW((void)describe(sig, {{"other", 0}}), std::invalid_argument);
    const Port a{"a", tensor::DType::u8, std::vector<Dim>{Dim::fixed(SIZE_MAX)}};
    auto b = a;
    b.name = "b";
    EXPECT_EQ(describe(Signature({a, b}, {a})).inputs[1].bytes, SIZE_MAX);
}

TEST(Inspect, CombinedReportPreservesDynamicPortEvidenceAndCancellation) {
    const Graph graph(fixture("nonzero.onnx"));
    auto [ports, report] = inspect_detailed(graph, {{"N", 4}});
    EXPECT_EQ(report.inputs, 32u);
    EXPECT_EQ(ports.inputs[0].bytes, 32u);
    EXPECT_FALSE(report.outputs);
    EXPECT_FALSE(ports.outputs[0].bytes);
    EXPECT_EQ(report.unresolved, (std::vector<std::string>{"indices"}));
    EXPECT_THROW((void)inspect_detailed(graph, {{"unknown", 1}}), std::invalid_argument);
    EXPECT_NO_THROW((void)inspect(graph, {{"unknown", 1}}));
    std::stop_source cancelled;
    cancelled.request_stop();
    EXPECT_THROW((void)inspect_detailed(graph, {}, cancelled.get_token()), std::system_error);
}

TEST(Inspect, MatrixProductCapturesAllThreeScalePairs) {
    const auto product = fixture("product.onnx");
    const auto full = inspect(Graph(product));
    ASSERT_EQ(full.quantization.size(), 3u);
    for (size_t i = 0; i < 3; ++i) {
        const auto &q = full.quantization[i];
        EXPECT_EQ(q.scales, (std::vector<double>{.5 / (1u << i)}));
        EXPECT_EQ(q.zeros, (std::vector<double>{double(i + 1)}));
    }
    const auto limited = inspect(Graph(product, {.coefficients = 5}));
    EXPECT_EQ(limited.quantization[2].scales, (std::vector<double>{.125}));
    EXPECT_TRUE(limited.quantization[2].zeros.empty());
}
} // namespace didpix::model

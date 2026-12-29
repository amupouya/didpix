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
} // namespace didpix::model

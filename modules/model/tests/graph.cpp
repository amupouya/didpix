#include <didpix/model/graph.hpp>
#include <gtest/gtest.h>

namespace didpix::model {
namespace {
Artifact fixture(const char *name) {
    return Artifact(
        io::Reader(io::File(std::filesystem::path(__FILE__).parent_path() / "models" / name)));
}
} // namespace

TEST(Graph, OfflineInterfaceAndOrderedProducers) {
    const Graph graph(fixture("affine.onnx"));
    const auto &info = graph.info();
    EXPECT_EQ(info.meta.version, 4);
    EXPECT_EQ(info.meta.opsets.at(""), 17);
    EXPECT_EQ(info.meta.properties.at("purpose"), "native correctness");
    ASSERT_EQ(info.signature.inputs().size(), 2u);
    EXPECT_EQ(info.signature.inputs()[0].shape->front().symbol, "N");
    EXPECT_EQ(info.nodes.at(1).inputs.at(0), "scaled");
    EXPECT_EQ(info.nodes.at(2).op, "Relu");
    EXPECT_EQ(info.weights.at(0).bytes, 8);
}

TEST(Graph, MissingSidecarIsNotOpenedDuringInspection) {
    const Graph graph(fixture("external.onnx"));
    const auto &weight = graph.info().manifest.at(0);
    EXPECT_EQ(weight.location, "w.bin");
    EXPECT_EQ(weight.range, io::Range(4, 8));
}

TEST(Graph, MalformedTopologyAndResourceLimits) {
    EXPECT_THROW((void)Graph(fixture("invalid.onnx")), std::invalid_argument);
    auto model = fixture("affine.onnx");
    EXPECT_THROW((void)Graph(model, {.nodes = 2}), std::length_error);
    EXPECT_THROW((void)Graph(model, {.bytes = 5}), std::length_error);
    EXPECT_THROW((void)Graph(Artifact(io::Reader(model.bytes().first(17)))), std::invalid_argument);
}
} // namespace didpix::model

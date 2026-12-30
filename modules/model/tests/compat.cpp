#include <didpix/model/compat.hpp>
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
const Profile cpu{"example", "1", "cpu", 9, {{"", 17}}, {tensor::DType::f32}};
const Properties roles{{"positive", "raw"}, {"y", "raw"}};
} // namespace

TEST(Compat, MissingOrMisspelledMeaningHasNoImplicitFallback) {
    const Graph graph(fixture());
    EXPECT_TRUE(compatibility(graph, cpu, roles).empty());
    auto issues = compatibility(graph, cpu, {{"y", "raw"}, {"scores", "raw"}});
    ASSERT_EQ(issues.size(), 2u);
    EXPECT_EQ(issues[0].issue, Issue::meaning);
    EXPECT_EQ(issues[0].subject, "positive");
    EXPECT_EQ(issues[1].subject, "scores");
}

TEST(Compat, ExplainRevisionKernelsTypesAndShapeGaps) {
    const Graph graph(fixture());
    Profile limited{"test", "1",   "cpu",        8, {{"", 15}}, {tensor::DType::i8},
                    false,  false, {{"", "Mul"}}};
    const auto issues = compatibility(graph, limited, roles);
    for (auto issue :
         {Issue::version, Issue::domain, Issue::type, Issue::dynamic, Issue::operation}) {
        EXPECT_NE(std::ranges::find(issues, issue, &Finding::issue), issues.end());
    }
}

TEST(Compat, RequireActualSidecarEvidence) {
    const Graph graph(fixture("external.onnx"));
    const auto issues = compatibility(graph, cpu, roles);
    ASSERT_EQ(issues.size(), 1u);
    EXPECT_EQ(issues[0].issue, Issue::external);
}

TEST(Compat, PointFieldOrderCameraOrderUnitsAndMissingCalibrationStayDistinct) {
    const Port cloud{"points",
                     tensor::DType::f32,
                     std::vector<Dim>{{0, 1000, "P"}, Dim::fixed(3)},
                     "PC",
                     "m",
                     {"x", "y", "z"},
                     {"left", "right"},
                     "rig"};
    const Port calibration{"extrinsics", tensor::DType::f32,
                           std::vector<Dim>{Dim::fixed(4), Dim::fixed(4)}};
    Signature required({cloud, calibration}, {{"out", tensor::DType::f32, {}}});
    EXPECT_TRUE(conventions(required, std::array{calibration, cloud}).empty());
    auto source = cloud;
    source.unit = "mm";
    source.frame = "camera";
    std::swap(source.fields[0], source.fields[2]);
    std::swap(source.sensors[0], source.sensors[1]);
    auto issues = conventions(required, std::array{source});
    ASSERT_EQ(issues.size(), 5u);
    for (auto issue : {Issue::missing, Issue::unit, Issue::frame, Issue::fields, Issue::sensors}) {
        EXPECT_NE(std::ranges::find(issues, issue, &Finding::issue), issues.end());
    }
    EXPECT_EQ(issues.back().subject, "extrinsics");
}

TEST(Compat, SingleConventionRetainsIdentityAndMetadataValidation) {
    Port input{"cloud", tensor::DType::f32, {}, "PF", "m", {"x", "y"}};
    std::vector<Finding> gaps;
    check_convention(input, nullptr, gaps);
    ASSERT_EQ(gaps.size(), 1u);
    EXPECT_EQ(gaps[0].issue, Issue::missing);
    auto other = input;
    other.name = "camera";
    EXPECT_THROW(check_convention(input, &other, gaps), std::invalid_argument);
    input.fields[1] = "x";
    EXPECT_THROW(check_convention(input, nullptr, gaps), std::invalid_argument);
}
} // namespace didpix::model

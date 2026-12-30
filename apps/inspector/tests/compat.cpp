#include <didpix/apps/inspector/compat.hpp>
#include "fixture.hpp"
#include <gtest/gtest.h>

namespace didpix::apps::inspector {

TEST(Compat, CheckEveryRoleAndPinTheRequestedRuntime) {
    Artifact a(test::reader());
    model::Profile profile{"example", "2", "cpu", 10, {{"", 17}}, {tensor::DType::f32}};
    Assessment incomplete(a, profile);
    ASSERT_EQ(incomplete.issues().size(), 2u);
    EXPECT_FALSE(incomplete.ready());
    Meaning outputs[]{{"positive", "raw"}, {"y", "scores", "NC"}};
    Assessment ok(a, profile, {outputs});
    EXPECT_TRUE(ok.ready());
    EXPECT_EQ(ok.runtime().device, "cpu");
    EXPECT_EQ(ok.digest(), a.digest());
    profile.operators = {{"", "Mul"}};
    Assessment limited(a, profile, {outputs});
    EXPECT_FALSE(limited.ready());
    EXPECT_EQ(limited.issues().size(), 2u);
}

TEST(Compat, FilesAndSpatialEvidenceGateReadiness) {
    Artifact a(test::reader("external.onnx"));
    model::Profile profile{"test", "1", "cpu", 10, {{"", 17}}, {tensor::DType::f32}};
    Meaning outputs[]{{"positive", "raw"}, {"y", "raw"}};
    Requirement need{Kind::calibration, {"intrinsics", {}, {}}};
    Assessment failed(a, profile, {outputs, {&need, 1}});
    ASSERT_EQ(failed.issues().size(), 2u);
    EXPECT_EQ(failed.inputs().missing_calibration.size(), 1u);
    std::array<std::byte, 12> buffer{};
    model::Files files;
    files.try_emplace("w.bin", io::Reader(buffer));
    Assessment ok(a, profile, {outputs}, files);
    EXPECT_TRUE(ok.ready());
    EXPECT_EQ(ok.resources().at("w.bin"), files.at("w.bin").digest());
}

} // namespace didpix::apps::inspector

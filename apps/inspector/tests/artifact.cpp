#include <didpix/apps/inspector/artifact.hpp>
#include "fixture.hpp"
#include <gtest/gtest.h>

namespace didpix::apps::inspector {

TEST(Artifact, ReadMetadataWithoutExecutingOrMovingTheInputCursor) {
    auto input = test::reader();
    Artifact a(input);
    EXPECT_EQ(input.tell(), 0u);
    EXPECT_EQ(a.bytes(), 249u);
    EXPECT_EQ(a.digest(), "488c02e6aee408f557902a4763846dd782e3c7a985aecd340e2120a0a392bb0e");
    EXPECT_EQ(a.info().meta.version, 4);
    EXPECT_EQ(a.info().meta.opsets.at(""), 17);
    EXPECT_EQ(a.info().meta.properties.at("purpose"), "native correctness");
}

TEST(Artifact, RejectCorruptionAndExcessiveWork) {
    EXPECT_THROW((void)Artifact(test::reader("invalid.onnx")), std::invalid_argument);
    EXPECT_THROW((void)Artifact(test::reader(), {.bytes = 248}), std::length_error);
    EXPECT_THROW((void)Artifact(test::reader(), {.nodes = 2}), std::length_error);
}

} // namespace didpix::apps::inspector

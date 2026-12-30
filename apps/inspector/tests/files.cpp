#include <didpix/apps/inspector/files.hpp>
#include "fixture.hpp"
#include <gtest/gtest.h>

namespace didpix::apps::inspector {

TEST(Files, ReportMissingAndShortSidecarsByRequiredEnd) {
    Artifact a(test::reader("external.onnx"));
    auto missing = files(a);
    ASSERT_EQ(missing.resources.size(), 1u);
    EXPECT_FALSE(missing.complete());
    EXPECT_EQ(missing.resources.at("w.bin").required, 12u);
    std::array<std::byte, 11> bytes{};
    model::Files supplied;
    supplied.try_emplace("w.bin", io::Reader(bytes));
    EXPECT_EQ(files(a, supplied).resources.at("w.bin").state, FileState::short_file);
}

TEST(Files, AvailableIsDistinctFromChecksumVerified) {
    Artifact a(test::reader("external.onnx"));
    std::array<std::byte, 12> bytes{};
    model::Files supplied;
    supplied.try_emplace("w.bin", io::Reader(bytes));
    supplied.try_emplace("unrelated", io::Reader(bytes));
    auto result = files(a, supplied);
    ASSERT_TRUE(result.complete());
    ASSERT_EQ(result.resources.size(), 1u);
    EXPECT_EQ(result.resources.at("w.bin").state, FileState::present);
    EXPECT_EQ(result.resources.at("w.bin").digest, supplied.at("w.bin").digest());
    EXPECT_TRUE(files(Artifact(test::reader())).resources.empty());
}

} // namespace didpix::apps::inspector

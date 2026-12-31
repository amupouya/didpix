#include <didpix/apps/converter/local.hpp>
#include "fixture.hpp"
#include <gtest/gtest.h>
#include <fstream>
#include <random>

namespace didpix::apps::converter {
namespace {
namespace fs = std::filesystem;

class Local : public testing::Test {
protected:
    fs::path parent, stage;

    void SetUp() override {
        auto path = fs::temp_directory_path() /
                    ("didpix-convert-" + std::to_string(std::random_device{}()));
        ASSERT_TRUE(fs::create_directory(path));
        parent = path;
        stage = parent / "stage";
    }

    void TearDown() override {
        if (!parent.empty()) {
            fs::remove_all(parent);
        }
    }
};

TEST_F(Local, NestedLabelsAndNegativesSurviveIndependentReadback) {
    auto map = test::mapping();
    auto src = test::source();
    Request manifest[] = {test::request(14), test::request(15)};
    manifest[0].path = "val/14.txt";
    Plan plans[] = {Plan(detect(src, map, manifest[0])), Plan(detect(src, map, manifest[1]))};
    auto result = run_local(plans, manifest, map, stage);
    ASSERT_TRUE(result.passed());
    EXPECT_EQ(result.bytes, 18u);
    EXPECT_EQ(result.verified, 2u);
    EXPECT_EQ(fs::file_size(stage / "labels/15.txt"), 0u);
    std::ifstream label(stage / "labels/val/14.txt");
    std::string line;
    std::getline(label, line);
    EXPECT_EQ(line, "1 0.5 0.5 0.2 0.5");
    std::ifstream identity(stage / "identity/val/14.txt.json");
    std::getline(identity, line);
    EXPECT_NE(line.find(R"("sample":[5,114,2])"), std::string::npos);
    EXPECT_NE(line.find(R"("path":"val/14.txt")"), std::string::npos);
    EXPECT_NE(line.find(R"("rows":[[12,)"), std::string::npos);
    EXPECT_THROW((void)run_local(plans, manifest, map, stage), std::invalid_argument);
    EXPECT_TRUE(verify_local(stage, plans[0], map).passed());
}

TEST_F(Local, DetectModifiedLabelsAndSidecars) {
    const auto request = test::request(14);
    const auto plan = Plan(test::prepare(14));
    auto map = test::mapping();
    ASSERT_TRUE(run_local({&plan, 1}, {&request, 1}, map, stage).passed());
    std::ofstream(stage / "labels/14.txt") << "1 0.5 0.5 0.4 0.5\n";
    auto changed = verify_local(stage, plan, map);
    EXPECT_EQ(changed.outside_tolerance, 1u);
    const auto sidecar = stage / "identity/14.txt.json";
    std::ofstream(sidecar, std::ios::app) << " ";
    EXPECT_FALSE(verify_local(stage, plan, map).identity);
    fs::resize_file(sidecar, fs::file_size(sidecar) - 1);
    std::fstream(sidecar, std::ios::in | std::ios::out).put('!');
    EXPECT_FALSE(verify_local(stage, plan, map).identity);
}

TEST_F(Local, NoStageBeforeApprovalAndNoWritesOutsideTheBudget) {
    const auto request = test::request(13);
    const auto blocked = Plan(test::prepare(13));
    auto map = test::mapping();
    EXPECT_THROW((void)run_local({&blocked, 1}, {&request, 1}, map, stage), std::logic_error);
    EXPECT_FALSE(fs::exists(stage));
    auto valid = test::request(14);
    Plan ready(test::prepare(14));
    std::stop_source stop;
    stop.request_stop();
    EXPECT_THROW((void)run_local({&ready, 1}, {&valid, 1}, map, stage,
                                 {.limits = {.stop = stop.get_token()}}),
                 data::Cancelled);
    EXPECT_FALSE(fs::exists(stage));
    EXPECT_THROW((void)run_local({&ready, 1}, {&valid, 1}, map, stage, {.bytes = 18}),
                 std::length_error);
    EXPECT_FALSE(fs::exists(stage / "identity/14.txt.json"));
    EXPECT_FALSE(fs::exists(parent / "14.txt"));
}
} // namespace
} // namespace didpix::apps::converter

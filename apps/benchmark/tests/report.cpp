#include "fixture.hpp"
#include <didpix/apps/benchmark/report.hpp>
#include <gtest/gtest.h>
#include <limits>

namespace didpix::apps::benchmark {
namespace {
Report example() {
    Spec cases[]{test::spec(), test::spec(), test::spec()};
    auto p = plan({"<script>alert(1)</script>", false, 5, {{1, 1, {2}}}}, cases,
                  {.warmups = 0, .blocks = 1});
    auto x = run(p, [](size_t i, size_t) {
        return Worker{[i](Call c) {
            if (i == 1 && c.phase == Phase::steady) {
                c.receipts.push_back({Status::dropped});
            }
            if (i == 2) {
                throw std::runtime_error("private");
            }
        }};
    });
    return {std::move(x), {{0, 1, {}}, {0, 2, {}}}, {"id-1"}};
}
} // namespace

TEST(Report, PreservesFailedPartialAndCompleteWithoutExecutableText) {
    auto report = example();
    auto encoded = json(report);
    EXPECT_EQ(read(encoded), report);
    auto page = html(report);
    EXPECT_EQ(page.find("<script>"), std::string::npos);
    EXPECT_NE(page.find("&lt;script&gt;"), std::string::npos);
    EXPECT_NE(page.find("1 dropped"), std::string::npos);
    EXPECT_EQ(encoded.find("private"), std::string::npos);
}

TEST(Report, RejectsInvalidVersionLimitsAndPaths) {
    auto r = example();
    auto text = json(r);
    EXPECT_THROW((void)read(text, 1), std::length_error);
    text.replace(text.find("benchmark/1"), 11, "benchmark/2");
    EXPECT_THROW((void)read(text), std::invalid_argument);
    r.references = {"/home/person/file"};
    EXPECT_THROW((void)json(r), std::invalid_argument);
}

TEST(Report, HtmlChecksUnrenderedMetadataAndFloatingPointLimits) {
    auto r = example();
    r.references = {"/home/secret"};
    EXPECT_THROW((void)html(r), std::invalid_argument);
    r.references.clear();
    r.experiment.runs.front().spec.sidecars["secret"] = "../private";
    EXPECT_THROW((void)html(r), std::invalid_argument);
    r.experiment.runs.front().spec.sidecars.clear();
    r.pairs.front().rules.min_quality = std::numeric_limits<double>::infinity();
    EXPECT_THROW((void)html(r), std::invalid_argument);
}

TEST(Report, RejectsDuplicateKeysNegativeCountersAndUnplannedBatches) {
    auto r = example();
    auto text = json(r);
    EXPECT_THROW((void)read("{\"unit\":\"ns\"," + text.substr(1)), std::invalid_argument);
    text.insert(text.find("\"id\":1") + 5, "-");
    EXPECT_THROW((void)read(text), std::invalid_argument);
    r.experiment.runs[0].blocks[0].samples[0].worker = 1;
    EXPECT_THROW((void)json(r), std::invalid_argument);
}

} // namespace didpix::apps::benchmark

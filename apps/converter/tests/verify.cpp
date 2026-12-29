#include <didpix/apps/converter/verify.hpp>
#include <gtest/gtest.h>
#include "fixture.hpp"

namespace didpix::apps::converter {

namespace {
Artifact reopen(const Plan &plan, std::string_view text) {
    return {plan.preview().identity(), io::Reader(std::as_bytes(std::span(text)))};
}
} // namespace

TEST(ConverterVerify, PixelToleranceNeverAppliesToClassesOrObjectIds) {
    Plan plan(test::prepare(14));
    auto map = test::mapping();
    auto label = reopen(plan, "1 0.5 0.5 0.2 0.5\n");
    EXPECT_TRUE(verify(plan, map, label).passed());
    // Shift both x edges by 0.125 px on a 100 px wide image.
    auto drift = reopen(plan, "1 0.50125 0.5 0.2 0.5\n");
    auto report = verify(plan, map, drift, 0.12);
    EXPECT_FALSE(report.passed());
    EXPECT_NEAR(report.max_pixels, 0.125, 1e-12);
    ASSERT_TRUE(report.worst);
    EXPECT_EQ(report.worst->id, 12u);
    EXPECT_TRUE(verify(plan, map, drift, 0.126).passed());
    EXPECT_FALSE(verify(plan, map, reopen(plan, "0 0.5 0.5 0.2 0.5"), 1000).passed());
    ++label.identity.rows[0].object.version;
    EXPECT_FALSE(verify(plan, map, label).identity);
}

TEST(ConverterVerify, IndependentEvidenceRejectsWrongImagesAndChangedRowCounts) {
    Plan plan(test::prepare(14));
    auto map = test::mapping();
    auto label = reopen(plan, "1 0.5 0.5 0.2 0.5");
    ++label.identity.request.image.id;
    EXPECT_FALSE(verify(plan, map, label).passed());
    EXPECT_EQ(verify(plan, map, reopen(plan, "")).missing, 1u);
    EXPECT_EQ(verify(plan, map, reopen(plan, "1 0.5 0.5 0.2 0.5\n1 0.5 0.5 0.2 0.5")).extra, 1u);
    EXPECT_EQ(verify(plan, map, reopen(plan, "bad row")).syntax.rejected, 1u);
    EXPECT_EQ(verify(plan, map, reopen(plan, "1 1 1 0.8 0.5"), 1000).syntax.invalid, 1u);
    EXPECT_THROW((void)verify(plan, map, label, -1), std::invalid_argument);
    EXPECT_THROW((void)verify(plan, Mapping({3, 2}, {11, 91}), label), std::invalid_argument);
}

TEST(ConverterVerify, AnEmptyNegativeNeedsAnIndependentSidecar) {
    Plan plan(test::prepare(15));
    auto artifact = reopen(plan, "");
    EXPECT_TRUE(verify(plan, test::mapping(), artifact).passed());
    artifact.identity.file = "other.png";
    EXPECT_FALSE(verify(plan, test::mapping(), artifact).passed());
}
} // namespace didpix::apps::converter

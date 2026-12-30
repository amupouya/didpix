#include <didpix/apps/inspector/report.hpp>
#include "fixture.hpp"
#include <gtest/gtest.h>

namespace didpix::apps::inspector {

TEST(Report, OfflineFindingsAndPrivateSummary) {
    Artifact a(test::reader("external.onnx"));
    auto result = inspect(a);
    EXPECT_EQ(result.mapping.issues.size(), 2u);
    EXPECT_FALSE(result.inventory.complete());
    EXPECT_FALSE(result.storage.total);
    auto text = summary(result);
    EXPECT_EQ(text.find("w.bin"), std::string::npos);
    EXPECT_EQ(text.find(result.digest), std::string::npos);
    EXPECT_NE(text.find("\"logical_bytes\":null"), std::string::npos);
    EXPECT_NE(summary(result, true).find(result.digest), std::string::npos);
    EXPECT_THROW((void)summary(result, false, 8), std::length_error);
}

TEST(Report, ExplicitContractAndShapeAssumptions) {
    Artifact a(test::reader());
    Meaning outputs[]{{"y", "raw"}, {"positive", "raw"}};
    auto r = inspect(a, {.symbols = {{"N", 3}}, .storage = {2, true}, .contract = {outputs}});
    EXPECT_TRUE(r.mapping.complete());
    EXPECT_TRUE(r.inventory.complete());
    EXPECT_EQ(r.storage.total, 168u);
    EXPECT_EQ(r.measurements.operators.at({"", "Relu"}), 1u);
    EXPECT_EQ(r.interface.outputs[0].shape.value(), (tensor::Shape{3, 2}));
    EXPECT_THROW((void)inspect(a, {.symbols = {{"n", 3}}}), std::invalid_argument);
}

TEST(Report, QuantizationBudgetAndCancellationAreVisible) {
    Artifact a(test::reader("quant.onnx"), {.coefficients = 0});
    auto report = inspect(a);
    ASSERT_EQ(report.coefficients.size(), 1u);
    EXPECT_EQ(report.coefficients[0].state, QuantState::unresolved);
    EXPECT_NE(summary(report).find("\"unresolved_quantization\":1"), std::string::npos);
    std::stop_source cancelled;
    cancelled.request_stop();
    EXPECT_THROW((void)inspect(a, {.stop = cancelled.get_token()}), std::runtime_error);
}

} // namespace didpix::apps::inspector

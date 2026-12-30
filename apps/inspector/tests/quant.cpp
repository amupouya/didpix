#include <didpix/apps/inspector/quant.hpp>
#include "fixture.hpp"
#include <gtest/gtest.h>

namespace didpix::apps::inspector {

TEST(Quant, ActualPerAxisValuesAndClippedEvidence) {
    model::Artifact bytes(test::reader("quant.onnx"));
    auto report = model::inspect(model::Graph(bytes));
    auto rows = quant(report);
    ASSERT_FALSE(rows.empty());
    EXPECT_EQ(rows[0].state, QuantState::known);
    EXPECT_EQ(report.quantization[0].axis, 1);
    EXPECT_EQ(report.quantization[0].scales, (std::vector<double>{.5, 2}));
    EXPECT_EQ(report.quantization[0].zeros, (std::vector<double>{1, 10}));
    auto limited = quant(model::inspect(model::Graph(bytes, {.coefficients = 0})));
    EXPECT_EQ(limited[0].state, QuantState::unresolved);
    EXPECT_TRUE(limited[0].scale_missing);
}

TEST(Quant, InvalidScalesAndUnknownAxisRemainDistinct) {
    model::Report r;
    r.quantization = {{0, "x", "s", "", {}, {0}},
                      {1, "x", "s", "", {}, {1, 2}},
                      {2, "x", "s", "z", {}, {1}, {.2}}};
    auto q = quant(r);
    EXPECT_EQ(q[0].state, QuantState::invalid);
    EXPECT_TRUE(q[1].axis_missing);
    EXPECT_FALSE(q[1].zero_missing);
    EXPECT_EQ(q[2].state, QuantState::invalid);
}

} // namespace didpix::apps::inspector

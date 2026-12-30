#include <didpix/apps/debugger/report.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::debugger {

namespace {
Timeline checkpoint(unsigned value, Id revision = 1) {
    Capture c(Session({{5, revision}, {1, 1}}, {}),
              {{.mode = pipe::TraceMode::all, .capture_bytes = 16}});
    std::array bytes{std::byte(value)};
    c.record({876543, {}, 1}, tensor::View(bytes, tensor::DType::u8, tensor::Layout({1})));
    return Timeline(std::move(c));
}
} // namespace

TEST(Report, RegressionRequiresCompatiblePinsAndCompleteEvidence) {
    EXPECT_EQ(check(checkpoint(4), checkpoint(4)).verdict, Verdict::pass);
    EXPECT_EQ(check(checkpoint(4), checkpoint(4, 2)).verdict, Verdict::incompatible);
    auto audit = check(checkpoint(4), checkpoint(3));
    EXPECT_EQ(audit.verdict, Verdict::fail);
    EXPECT_EQ(summary(audit).find("876543"), std::string::npos);
    EXPECT_NE(summary(audit, false).find("876543"), std::string::npos);
    EXPECT_THROW((void)summary(audit, true, 1), std::length_error);
    Timeline empty(Capture(Session({}, {})));
    EXPECT_EQ(check(empty, empty).verdict, Verdict::inconclusive);
    EXPECT_EQ(check(empty, empty).advice, Advice::pixel_probe);
}

TEST(Report, FinalCaptureDoesNotProveIntermediateCauses) {
    History h{{}, {}, {{{7}, {{}, pipe::Change::clipped}, true, false}}, false};
    auto r = explain(h, true);
    EXPECT_TRUE(r.established.empty());
    EXPECT_EQ(r.advice, Advice::pixel_probe);
    EXPECT_EQ(explain(h).established, (std::vector<Port>{{7}}));
    h.observations.front().uncertain = true;
    EXPECT_TRUE(explain(h).established.empty());
}

} // namespace didpix::apps::debugger

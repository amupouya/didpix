#include <didpix/apps/probe/report.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::probe {

TEST(Report, AmbiguousSignalsDoNotPublishAUniqueEstimate) {
    std::array<std::byte, 8 * 8 * 3> data{};
    for (size_t i = 0; i < data.size(); ++i) {
        data[i] = std::byte(i / 3);
    }
    tensor::View v(data, tensor::DType::u8, tensor::Layout({8, 8, 3}));
    auto r = analyze({v, img::Format::rgb}, {v, Site::input});
    EXPECT_EQ(r.evidence, Evidence::ambiguous);
    EXPECT_EQ(r.measured.stats.finite, 192u);
    auto json = summary(r);
    EXPECT_NE(json.find("\"next\":\"color\""), std::string::npos);
    EXPECT_EQ(json.find("\"estimate\":"), std::string::npos);
    EXPECT_THROW((void)summary(r, 5), std::length_error);
}

TEST(Report, UnknownOutputAndMissingCheckAreExplicit) {
    std::array<std::byte, 8 * 8 * 3> data{};
    tensor::View v(data, tensor::DType::u8, tensor::Layout({8, 8, 3}));
    auto r = analyze({v, img::Format::rgb}, {v, Site::input});
    EXPECT_EQ(r.evidence, Evidence::unknown);
    EXPECT_EQ(summary(Check{Verdict::missing, {}}), "{\"verdict\":\"missing\"}");
}

} // namespace didpix::apps::probe

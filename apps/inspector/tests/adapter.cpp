#include <didpix/apps/inspector/adapter.hpp>
#include "fixture.hpp"
#include <gtest/gtest.h>

namespace didpix::apps::inspector {

TEST(Adapter, MissingMeaningAndExplicitRawAreDifferent) {
    model::Graph graph(model::Artifact(test::reader()));
    auto &s = graph.info().signature;
    EXPECT_EQ(adapter(s, {}).issues.size(), 2u);
    Meaning m[]{{"positive", "raw"}, {"y", "scores", "NC", tensor::DType::f32}};
    auto result = adapter(s, m);
    EXPECT_TRUE(result.complete());
    EXPECT_EQ(result.axes.at("y"), "NC");
    EXPECT_EQ(result.roles.at("positive"), "raw");
    m[1].role = "  ";
    EXPECT_FALSE(adapter(s, m).complete());
}

TEST(Adapter, RejectDuplicateUnknownAndConflictingDeclarations) {
    model::Signature s({}, {{"scores", tensor::DType::f32, std::vector<model::Dim>(2), "NC"}});
    Meaning m[]{{"scores", "raw", "CN", tensor::DType::u8}, {"missing", "raw"}};
    auto result = adapter(s, m);
    ASSERT_EQ(result.issues.size(), 3u);
    EXPECT_EQ(result.issues[0].issue, model::Issue::type);
    EXPECT_EQ(result.issues[1].issue, model::Issue::axes);
    m[1].name = "scores";
    EXPECT_THROW((void)adapter(s, m), std::invalid_argument);
}

} // namespace didpix::apps::inspector

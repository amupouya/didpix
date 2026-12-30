#include <didpix/apps/inspector/graph.hpp>
#include "fixture.hpp"
#include <gtest/gtest.h>

namespace didpix::apps::inspector {

TEST(Graph, FollowIntermediateAndDownstreamOperators) {
    model::Graph g(model::Artifact(test::reader()));
    auto scaled = route(g, "scaled");
    EXPECT_EQ(scaled.nodes, (std::vector<size_t>{0}));
    ASSERT_EQ(scaled.inputs.size(), 1u);
    EXPECT_EQ(g.info().signature.inputs()[scaled.inputs[0]].name, "x");
    EXPECT_EQ(scaled.weights, (std::vector<size_t>{0}));
    auto end = route(g, "positive");
    EXPECT_EQ(end.nodes, (std::vector<size_t>{0, 1, 2}));
    EXPECT_EQ(end.inputs.size(), 2u);
    EXPECT_FALSE(end.incomplete);
}

TEST(Graph, RootsUnknownValuesAndCancellation) {
    model::Graph g(model::Artifact(test::reader()));
    EXPECT_TRUE(route(g, "x").nodes.empty());
    EXPECT_THROW((void)route(g, "missing"), std::out_of_range);
    std::stop_source stop;
    stop.request_stop();
    EXPECT_THROW((void)route(g, "y", stop.get_token()), std::runtime_error);
}

} // namespace didpix::apps::inspector

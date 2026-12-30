#include <didpix/apps/inspector/memory.hpp>
#include "fixture.hpp"
#include <gtest/gtest.h>

namespace didpix::apps::inspector {

TEST(Memory, DenseStorageAndSharedInitializerAssumptions) {
    model::Graph graph(model::Artifact(test::reader()));
    auto r = model::inspect(graph, {{"N", 3}});
    auto m = memory(r, {2, true});
    EXPECT_EQ(m.initializer_elements, 2u);
    EXPECT_EQ(m.inputs, 64);
    EXPECT_EQ(m.outputs, 96);
    EXPECT_EQ(m.total, 168);
    EXPECT_EQ(memory(r, {2, false}).total, 176);
    auto unresolved = memory(model::inspect(graph));
    EXPECT_EQ(unresolved.known_bytes, 8u);
    EXPECT_FALSE(unresolved.total);
}

TEST(Memory, RejectOverflowAndZeroConcurrency) {
    model::Report r;
    r.weights = SIZE_MAX;
    r.outputs = 1;
    EXPECT_THROW((void)memory(r), std::overflow_error);
    EXPECT_THROW((void)memory(r, {2, false}), std::overflow_error);
    EXPECT_THROW((void)memory(r, {0}), std::invalid_argument);
}

} // namespace didpix::apps::inspector

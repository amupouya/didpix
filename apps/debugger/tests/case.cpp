#include <didpix/apps/debugger/case.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::debugger {

namespace {
Case example(Port target) {
    pipe::Type t{pipe::Kind::scalar, "", "u8"};
    pipe::Layout byte{{}, 1};
    auto node = [&](Id id) { return pipe::Node{id, {1, 2}, {{5, t}}, {{7, t}}}; };
    pipe::Graph graph({9,
                       {{1, "unused", t}, {3, "raw", t}},
                       {node(3), node(7), node(8)},
                       {{{{}, 1}, 3, 5}, {{{}, 3}, 7, 5}, {{7, 7}, 8, 5}},
                       {{0, "a", {3, 7}}, {1, "b", {8, 7}}}});
    pipe::Plan plan(std::move(graph), {byte, byte},
                    {{3, {1, 2}, {byte}}, {7, {1, 2}, {byte}}, {8, {1, 2}, {byte}}},
                    std::array<Id, 2>{0, 1});
    pipe::RunKey key{9,
                     3,
                     5,
                     0,
                     false,
                     7,
                     "cpu",
                     0,
                     {{1, 4, 1, {}, t}, {3, 5, 2, {}, t}},
                     {{3, {1, 2}, 1, {}}, {7, {1, 2}, 1, {}}, {8, {1, 2}, 1, {}}}};
    Session s({{1, 9}, {2, 1}, 7}, {{1, {{1, 4}, 1}}, {3, {{1, 5}, 2}}});
    Record record(s, pipe::Recording(key, {{3, false, {}}, {7, false, {}}, {8, false, {}}}));
    return isolate(plan, record, target);
}
} // namespace

TEST(Case, IntermediateOutputEliminatesSiblingAndDownstreamWork) {
    auto c = example({7, 7});
    EXPECT_EQ(c.inputs, (std::vector<size_t>{1}));
    EXPECT_EQ(c.plan.steps().size(), 1u);
    EXPECT_EQ(c.record.choices().key().inputs[0].source, 5u);
    pipe::Runner runner(std::move(c.plan), {{7, {1, 2}, 1, [](pipe::Call call) {
                                                 call.outputs[0].bytes[0] =
                                                     call.inputs[0].bytes[0] ^ std::byte{1};
                                             }}});
    std::array raw{std::byte{6}};
    std::array feeds{pipe::Feed{3, {5, 2}, {{}, 1}, raw}};
    auto r = replay(c.record, c.record.session(), runner, feeds);
    EXPECT_EQ(r.outputs[0].bytes()[0], std::byte{7});
}

TEST(Case, KeepAncestorsAndRejectMissingPort) {
    auto c = example({8, 7});
    ASSERT_EQ(c.plan.steps().size(), 2u);
    EXPECT_EQ(c.record.choices().choices()[0].stage, 7u);
    EXPECT_THROW((void)example({7, 4}), std::invalid_argument);
}

} // namespace didpix::apps::debugger

#include <didpix/pipe/plan.hpp>
#include <gtest/gtest.h>
#include <array>
#include <system_error>

namespace didpix::pipe {

namespace {

const Type pixels{Kind::image, "HW", "u8"};
const Layout frame{{4, 8}, 1};
const std::array<Id, 1> output{0};

Graph fork_graph() {
    auto stage = [](Id id) {
        return Node{id, {1, 2}, {{0, pixels, true, id == 3}}, {{0, pixels}}};
    };
    return Graph({1,
                  {{0, "source", pixels}},
                  {stage(0), stage(1), stage(2), stage(3)},
                  {{{{}, 0}, 0, 0}, {{0, 0}, 1, 0}, {{0, 0}, 2, 0}, {{1, 0}, 3, 0}, {{2, 0}, 3, 0}},
                  {{0, "out", {3, 0}}, {1, "left", {1, 0}}, {2, "raw", {{}, 0}}}});
}

std::vector<Descriptor> stages() {
    return {{0, {1, 2}, {frame}, 5},
            {1, {1, 2}, {frame}, 7},
            {2, {1, 2}, {frame}, 2},
            {3, {1, 2}, {frame}, 4, 0, false, true}};
}

} // namespace

TEST(Plan, ForkKeepsSharedInputLiveUntilSecondBranch) {
    Plan plan(fork_graph(), {frame}, stages(), output);
    EXPECT_EQ(plan.buffer({0, 0}).last, 2u);
    EXPECT_EQ(plan.buffer({3, 0}).last, 4u);
    EXPECT_EQ(plan.buffer({3, 0}).block, plan.buffer({0, 0}).block);
    EXPECT_NE(plan.buffer({2, 0}).block, plan.buffer({1, 0}).block);
    EXPECT_EQ(plan.reserved(), 3 * 32 + 7);
    EXPECT_EQ(plan.scratch(), 7u);
    EXPECT_EQ(plan.retained(), 32u);
    EXPECT_THROW((void)Plan(fork_graph(), {frame}, stages(), output, {.bytes = 102}),
                 std::length_error);
    EXPECT_THROW((void)Plan(fork_graph(), {frame}, stages(), output, {.scratch = 6}),
                 std::length_error);
    EXPECT_THROW((void)Plan(fork_graph(), {frame}, stages(), output, {.retained = 31}),
                 std::length_error);
}

TEST(Plan, UnusedBranchesNeedNoAdapterAndIdentityNeedsNoBlock) {
    auto descriptors = stages();
    descriptors.resize(2);
    const std::array<Id, 1> left{1}, raw{2};
    Plan plan(fork_graph(), {frame}, descriptors, left);
    EXPECT_EQ(plan.steps().size(), 2u);
    EXPECT_EQ(plan.reserved(), 71u);
    Plan identity(fork_graph(), {frame}, {}, raw);
    EXPECT_EQ(identity.reserved(), 0u);
    EXPECT_EQ(identity.retained(), 32u);
    EXPECT_THROW((void)identity.buffer({0, 0}), std::out_of_range);
}

TEST(Plan, InvalidSignaturesAndLateShapeMismatch) {
    auto spec = stages();
    spec[2].outputs[0].shape[0] = 5;
    EXPECT_THROW((void)Plan(fork_graph(), {frame}, spec, output), std::invalid_argument);
    spec = stages();
    spec[3].operation.version = 7;
    EXPECT_THROW((void)Plan(fork_graph(), {frame}, spec, output), std::invalid_argument);
    spec = stages();
    spec[1].supported = false;
    EXPECT_THROW((void)Plan(fork_graph(), {frame}, spec, output), std::invalid_argument);
    const Layout dynamic{{3, 8}, 1, true};
    EXPECT_NO_THROW(dynamic.check({{1, 8}, 1}));
    EXPECT_THROW(dynamic.check({{4, 1}, 1}), std::invalid_argument);
    EXPECT_THROW(frame.check({{2, 8}, 1}), std::invalid_argument);
    EXPECT_THROW((void)(Layout{{SIZE_MAX, 3}, 2}.bytes()), std::length_error);
    std::stop_source stop;
    stop.request_stop();
    EXPECT_THROW((void)Plan(fork_graph(), {frame}, spec, output, {}, stop.get_token()),
                 std::system_error);
}

TEST(Plan, PreviewHaloAndGlobalEvidence) {
    Descriptor filter{1, {1, 2}, {frame}, 0, 2};
    auto tile = preview(filter, 20, 10, {1, 5, 4, 4}, .5);
    EXPECT_EQ(tile.support, (Rect{0, 3, 7, 7}));
    EXPECT_EQ(tile.scale, .5);
    filter.global = true;
    EXPECT_EQ(preview(filter, 20, 10, {1, 5, 4, 4}).support, (Rect{0, 0, 20, 10}));
    EXPECT_TRUE(preview(filter, 20, 10, {1, 5, 4, 4}, 1, true).approximate);
    filter.halo = SIZE_MAX;
    EXPECT_FALSE(preview(filter, 20, 10, {1, 5, 4, 4}, 1, true).approximate);
    EXPECT_THROW((void)preview(filter, 20, 10, {SIZE_MAX, 0, 1, 1}), std::invalid_argument);
}

} // namespace didpix::pipe

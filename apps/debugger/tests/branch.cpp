#include <didpix/apps/debugger/branch.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::debugger {

namespace {
Timeline forked(unsigned value, bool missing = false) {
    Capture c(Session({}, {}), {{.mode = pipe::TraceMode::all, .capture_bytes = 16}});
    auto add = [&](Id id, unsigned v, std::vector<pipe::Wire> parents) {
        std::array<std::byte, 1> b{std::byte(v)};
        c.record({id, {}, 0, parents}, tensor::View(b, tensor::DType::u8, tensor::Layout({1})));
    };
    if (!missing) {
        add(1, 1, {});
    }
    add(2, value, {{1, 0}});
    add(3, value + 1, {{1, 0}});
    add(4, value + 2, {{2, 0}, {3, 0}});
    return Timeline(std::move(c));
}
} // namespace

TEST(Branch, KeepBothFirstDifferencesAndSuppressDownstreamMerge) {
    auto result = compare(forked(4), forked(2));
    ASSERT_EQ(result.first.size(), 2u);
    EXPECT_EQ(result.first[0].ports.actual.stage, 2u);
    EXPECT_EQ(result.first[1].ports.actual.stage, 3u);
    EXPECT_FALSE(result.incomplete());
    EXPECT_TRUE(compare(forked(2), forked(2)).first.empty());
}

TEST(Branch, MissingRootIsNotAnUnchangedCheckpoint) {
    auto result = compare(forked(4, true), forked(2));
    EXPECT_TRUE(result.incomplete());
    ASSERT_EQ(result.first.size(), 2u);
    EXPECT_TRUE(result.first[0].uncertain);
    EXPECT_THROW((void)compare(forked(2), forked(3), {}, {}, {.output = 0}), std::length_error);
}

TEST(Branch, CompareSiblingRootsWithoutCountingUnrelatedPorts) {
    auto t = forked(4);
    auto result = compare(t, t, {}, {}, {}, Pair{{2}, {3}});
    ASSERT_EQ(result.first.size(), 1u);
    EXPECT_FALSE(result.incomplete());
    EXPECT_EQ(result.first.front().ports.actual.stage, 2u);
    EXPECT_EQ(result.first.front().ports.reference.stage, 3u);
    EXPECT_EQ(result.first.front().difference.values->max_abs, 1);
}

} // namespace didpix::apps::debugger

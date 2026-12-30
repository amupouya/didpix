#include <didpix/apps/debugger/capture.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::debugger {

TEST(Capture, GatherStridedPixelsAndEvictWithoutErasingDecisions) {
    Capture c(Session({}, {}), {{.mode = pipe::TraceMode::all, .capture_bytes = 4}});
    std::array<std::byte, 6> b{std::byte{1}, std::byte{2}, std::byte{99}, std::byte{3},
                               std::byte{4}};
    tensor::View v(b, tensor::DType::u8, tensor::Layout({2, 2}, {3, 1}));
    ASSERT_TRUE(c.record({3, {1, 2}, 0}, v, {.axes = "HW", .format = img::Format::gray}));
    EXPECT_EQ(c.trace().entries()[0].bytes[2], std::byte{3});
    EXPECT_EQ(c.trace().captured(), 4u);
    ASSERT_TRUE(c.record({4, {1, 2}, 0}, v));
    EXPECT_EQ(c.trace().entries()[0].capture, pipe::Capture::evicted);
    EXPECT_EQ(c.trace().entries()[0].event.dtype, "u8");
}

TEST(Capture, CheckpointSelectionAndBroadcastBudgetPrecedeGather) {
    Capture c(
        Session({}, {}),
        {{.mode = pipe::TraceMode::checkpoints, .capture_bytes = 6, .checkpoints = {4, 2, 3}}});
    std::array<std::byte, 3> b{std::byte{1}, std::byte{2}, std::byte{3}};
    tensor::View v(b, tensor::DType::u8, tensor::Layout({2, 3}, {0, -1}, 2));
    tensor::View large(b, tensor::DType::u8, tensor::Layout({1000000, 3}, {0, 1}));
    ASSERT_TRUE(c.record({1, {}, 0}, large));
    ASSERT_TRUE(c.record({2, {}, 0}, v));
    ASSERT_TRUE(c.record({3, {}, 0}, large));
    ASSERT_TRUE(c.record({4, {}, 0}, v, {}, pipe::Capture::redacted));
    EXPECT_FALSE(c.context(0).oversized);
    EXPECT_TRUE(c.context(2).oversized);
    EXPECT_EQ(c.trace().entries()[3].capture, pipe::Capture::redacted);
    EXPECT_EQ(c.trace().captured(), 6u);
    EXPECT_EQ(c.trace().entries()[1].bytes,
              (std::vector<std::byte>{b[2], b[1], b[0], b[2], b[1], b[0]}));
}

TEST(Capture, CountDistinctObjectsAndDiscardRedactedGeometry) {
    Capture c(Session({}, {{0, {{1, 2}, 3}}}), {{.mode = pipe::TraceMode::all}});
    Label a{{2, 3}, 5, {1, {7, 1}, 2, {2}, geo::XYXY{0, 0, 2, 2}}};
    auto b = a;
    b.shape.id = 4;
    Context ctx{.labels = std::vector<Label>{a, b}};
    ASSERT_TRUE(c.record({1, {}, 0}, {}, ctx));
    EXPECT_EQ(c.context(0).objects, 1u);
    EXPECT_EQ(c.context(0).labels->size(), 2u);
    ASSERT_TRUE(c.record({2, {}, 0}, {}, ctx, pipe::Capture::redacted));
    EXPECT_FALSE(c.context(1).labels);
    Capture small(Session({}, {}), {.details = 1});
    EXPECT_FALSE(small.record({1, {}, 0}));
    EXPECT_TRUE(small.truncated());
}

} // namespace didpix::apps::debugger

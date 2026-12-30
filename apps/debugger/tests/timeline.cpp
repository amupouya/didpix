#include <didpix/apps/debugger/timeline.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::debugger {

TEST(Timeline, SelectOnlyRequestedBranchAndKeepUnknownCounts) {
    Capture c(Session({}, {{5, {{1, 2}, 1}}}));
    c.record({0, {}, 3, {{{}, 5}}}, {}, {.objects = 12});
    c.record({1, {}, 0, {{7, 0}}});
    c.record({2, {}, 4, {{0, 3}}}, {}, {.objects = 0});
    Timeline t(std::move(c));
    auto path = t.route({2, 4});
    EXPECT_EQ(path.rows, (std::vector<size_t>{0, 2}));
    EXPECT_EQ(path.inputs, (std::vector<Id>{5}));
    EXPECT_FALSE(path.incomplete);
    EXPECT_TRUE(t.route({1}).incomplete);
    EXPECT_FALSE(t.context(1).objects);
    EXPECT_EQ(t.context(2).objects, 0u);
    EXPECT_FALSE(t.find({2, 0}));
}

TEST(Timeline, RetainChannelFormatAndExposeCheckedNumericViews) {
    Capture c(Session({}, {}), {{.mode = pipe::TraceMode::all, .capture_bytes = 8}});
    std::array<std::byte, 3> b{std::byte{10}, std::byte{20}, std::byte{30}};
    c.record({1, {}, 0}, tensor::View(b, tensor::DType::u8, tensor::Layout({1, 1, 3})),
             {.axes = "HWC", .unit = "pixels", .frame = 9, .format = img::Format::rgb});
    b.fill(std::byte{0});
    Timeline t(std::move(c));
    EXPECT_EQ(t.image(0)->row(0)[1], std::byte{20});
    EXPECT_EQ(t.view(0)->layout().shape().size(), 3u);
    EXPECT_EQ(t.context(0).frame, 9u);
    EXPECT_THROW((void)t.entry(1), std::out_of_range);
}

TEST(Timeline, OversizedBroadcastDoesNotAllocateItsLogicalPayload) {
    Capture c(Session({}, {}), {{.mode = pipe::TraceMode::all, .capture_bytes = 4}});
    std::array bytes{std::byte{1}};
    ASSERT_TRUE(c.record({3, {}, 0},
                         tensor::View(bytes, tensor::DType::u8, tensor::Layout({1000000}, {0}))));
    Timeline t(std::move(c));
    EXPECT_EQ(t.availability(0), pipe::Capture::oversized);
    EXPECT_FALSE(t.view(0));
    EXPECT_EQ(t.entry(0).event.shape[0], 1000000u);
}

} // namespace didpix::apps::debugger

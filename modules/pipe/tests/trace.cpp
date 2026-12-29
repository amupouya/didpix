#include <didpix/pipe/trace.hpp>
#include <gtest/gtest.h>
#include <array>
#include <system_error>

namespace didpix::pipe {

namespace {
constexpr Element object{{3, 4}, 10};

Event event(Id stage, Change change, std::vector<Wire> inputs = {}) {
    return {stage, {1, 2}, 0, std::move(inputs), {{3, 4}}, {{object, change}}};
}
} // namespace

TEST(Trace, IndependentBranchesHaveTwoEarliestChanges) {
    Trace trace;
    trace.record(event(0, Change::unchanged));
    trace.record(event(1, Change::moved, {{0, 0}}));
    trace.record(event(2, Change::clipped, {{0, 0}}));
    trace.record(event(3, Change::dropped, {{1, 0}, {2, 0}}));
    const auto first = trace.earliest(object);
    EXPECT_FALSE(first.incomplete);
    EXPECT_EQ(first.outputs, (std::vector<Wire>{{1, 0}, {2, 0}}));
    EXPECT_TRUE(trace.earliest({{4, 4}, 10}).incomplete);
    EXPECT_THROW(trace.record(event(3, Change::unchanged)), std::invalid_argument);
}

TEST(Trace, PayloadLifetimeEvictionAndRedaction) {
    Trace trace({.mode = TraceMode::all, .capture_bytes = 3});
    std::array bytes{std::byte{1}, std::byte{2}};
    trace.record(event(1, Change::moved), bytes);
    bytes[0] = std::byte{9};
    EXPECT_EQ(trace.entries()[0].bytes.front(), std::byte{1});
    trace.record(event(2, Change::unchanged), bytes, Capture::redacted);
    trace.record(event(3, Change::unchanged), bytes);
    EXPECT_EQ(trace.captured(), 2u);
    EXPECT_TRUE(trace.entries()[0].bytes.empty());
    EXPECT_EQ(trace.entries()[0].capture, Capture::evicted);
    EXPECT_EQ(trace.entries()[1].capture, Capture::redacted);
    EXPECT_EQ(trace.entries()[2].capture, Capture::stored);
    const auto first = trace.earliest(object);
    EXPECT_EQ(first.outputs.front(), (Wire{1, 0}));
    trace.record(event(4, Change::unchanged), trace.entries()[2].bytes);
    EXPECT_EQ(trace.entries()[2].capture, Capture::evicted);
    EXPECT_EQ(trace.entries()[3].bytes.front(), std::byte{9});
}

TEST(Trace, MissingParentsAndSeparateBudgets) {
    Trace trace(
        {.mode = TraceMode::checkpoints, .events = 2, .capture_bytes = 0, .checkpoints = {1}});
    const std::array bytes{std::byte{1}};
    trace.record(event(1, Change::unknown, {{0, 0}}), bytes);
    EXPECT_EQ(trace.entries()[0].capture, Capture::oversized);
    trace.record(event(2, Change::moved), bytes);
    EXPECT_EQ(trace.entries()[1].capture, Capture::uncaptured);
    EXPECT_TRUE(trace.earliest(object).incomplete);
    EXPECT_FALSE(trace.record(event(3, Change::dropped)));
    EXPECT_TRUE(trace.truncated());
    Trace small({.evidence_bytes = 1});
    EXPECT_FALSE(small.record(event(1, Change::moved)));
    Trace disabled({.mode = TraceMode::off});
    EXPECT_FALSE(disabled.record(event(1, Change::unknown)));
    EXPECT_FALSE(disabled.truncated());
    std::stop_source stop;
    stop.request_stop();
    EXPECT_THROW((void)trace.earliest(object, stop.get_token()), std::system_error);
}

} // namespace didpix::pipe

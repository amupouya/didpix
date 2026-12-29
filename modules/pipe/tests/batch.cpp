#include <didpix/pipe/batch.hpp>
#include <gtest/gtest.h>
#include <atomic>
#include <future>
#include <limits>
#include <thread>

namespace didpix::pipe {

namespace {

const Type type{Kind::tensor, "C", "u8"};
const Layout layout{{1}, 1};
const RunKey key{1, 0, 7, 0, false, 1, "cpu", 0, {{0, 7, 2, {1}, type}}, {{9, {1, 1}, 3, {}}}};

Runner prepare(Kernel kernel) {
    Graph graph({1,
                 {{0, "sensor", type}},
                 {{9, {1, 1}, {{0, type}}, {{0, type}}}},
                 {{{{}, 0}, 9, 0}},
                 {{0, "prepared", {9, 0}}}});
    Plan plan(std::move(graph), {layout}, {{9, {1, 1}, {layout}, 3}}, std::array<Id, 1>{0});
    return Runner(std::move(plan), {{9, {1, 1}, 3, std::move(kernel)}});
}

void increment(Call call) {
    call.outputs[0].bytes[0] = std::byte(std::to_integer<int>(call.inputs[0].bytes[0]) + 1);
}

struct Sequence {
    Recording record{key, {{9, false, {}}}};
    std::array<std::byte, 5> pixels{};
    std::vector<Feed> feeds;
    std::vector<Job> jobs;

    Sequence() {
        feeds.reserve(pixels.size());
        for (size_t i = 0; i < pixels.size(); ++i) {
            pixels[i] = std::byte(i);
            feeds.push_back({0, {7, 2}, layout, std::span(pixels).subspan(i, 1)});
            jobs.push_back({100 + i, static_cast<int64_t>(i / 2) - 1,
                            Request{std::span(feeds).last(1), key, record}});
        }
    }
};

} // namespace

TEST(Batch, OfflineTailBorrowsInputsAndDeliversOwnedTensorsOnCallerThread) {
    Sequence sequence;
    const auto caller = std::this_thread::get_id();
    size_t seen = 0;
    auto runner = prepare([&](Call call) {
        EXPECT_EQ(std::this_thread::get_id(), caller);
        EXPECT_EQ(call.inputs[0].bytes.data(), &sequence.pixels[seen]);
        EXPECT_EQ(call.scratch.size(), 3u);
        increment(call);
    });
    std::shared_ptr<const std::vector<std::byte>> retained;
    auto sink = [&](const Receipt &receipt) {
        EXPECT_EQ(receipt.id, 100 + seen);
        EXPECT_EQ(receipt.time, sequence.jobs[seen].time);
        ASSERT_TRUE(receipt.result);
        const auto &result = *receipt.result;
        EXPECT_EQ(result.stages.at(0).stage, 9u);
        EXPECT_EQ(result.outputs.at(0).layout, layout);
        EXPECT_EQ(result.outputs.at(0).bytes()[0], std::byte(seen + 1));
        EXPECT_TRUE(result.trace.entries().empty());
        retained = result.outputs[0].storage;
        ++seen;
    };
    const auto report = batch(runner, sequence.jobs, sink, {.queue = 2});
    EXPECT_EQ(report.produced, 5u);
    EXPECT_EQ(report.bytes_per_slot, 4u);
    EXPECT_EQ(report.capacity, 2u);
    EXPECT_EQ(retained->at(0), std::byte{5});
    EXPECT_EQ(sequence.pixels[4], std::byte{4});
}

TEST(Batch, ReversedCompletionCannotReorderDeliveryOrReuseABlockedSlot) {
    Sequence sequence;
    std::promise<void> second_ready;
    auto ready = second_ready.get_future();
    std::atomic<size_t> entered = 0;
    auto runner = prepare([&](Call call) {
        ++entered;
        const auto value = call.inputs[0].bytes[0];
        if (value == std::byte{0}) {
            ready.wait();
        }
        increment(call);
        if (value == std::byte{1}) {
            second_ready.set_value();
        }
    });
    const auto caller = std::this_thread::get_id();
    size_t seen = 0;
    auto sink = [&](const Receipt &receipt) {
        EXPECT_EQ(std::this_thread::get_id(), caller);
        EXPECT_EQ(receipt.id, 100 + seen);
        ASSERT_TRUE(receipt.result);
        EXPECT_EQ(receipt.result->outputs[0].bytes()[0], std::byte(seen + 1));
        if (seen == 0) {
            EXPECT_EQ(entered.load(), 2u);
        }
        ++seen;
    };
    const auto report = batch(runner, sequence.jobs, sink, {.workers = 2, .queue = 2});
    EXPECT_EQ(report.produced, 5u);
    EXPECT_EQ(report.dropped, 0u);
}

TEST(Batch, BlockedSinkKeepsItsSlotUntilTheCallbackReturns) {
    Sequence sequence;
    std::promise<void> inside, released;
    auto entered = inside.get_future();
    auto finished = released.get_future();
    std::atomic<size_t> starts = 0;
    auto runner = prepare([&](Call call) {
        ++starts;
        if (call.inputs[0].bytes[0] == std::byte{1}) {
            entered.wait();
            released.set_value();
        }
        increment(call);
    });
    auto sink = [&](const Receipt &receipt) {
        if (receipt.id == 100) {
            inside.set_value();
            finished.wait();
            EXPECT_EQ(starts.load(), 2u);
        }
    };
    const auto report = batch(runner, sequence.jobs, sink, {.workers = 2, .queue = 2});
    EXPECT_EQ(report.produced, 5u);
}

TEST(Batch, LiveBurstReportsExactVictimsAndLimitingResource) {
    Sequence sequence;
    for (auto flow : {Flow::drop_oldest, Flow::drop_newest}) {
        const bool oldest = flow == Flow::drop_oldest;
        size_t seen = 0;
        auto sink = [&](const Receipt &receipt) {
            EXPECT_EQ(receipt.id, sequence.jobs[seen].id);
            EXPECT_EQ(receipt.time, sequence.jobs[seen].time);
            if (oldest ? seen < 3 : seen >= 2) {
                EXPECT_EQ(receipt.status, Delivery::dropped);
                EXPECT_EQ(receipt.cause, oldest ? DropCause::bytes : DropCause::queue);
                EXPECT_FALSE(receipt.result);
            } else {
                EXPECT_EQ(receipt.status, Delivery::produced);
                ASSERT_TRUE(receipt.result);
                const auto &event = receipt.result->trace.entries()[0].event;
                EXPECT_EQ(event.sources.at(0), (Origin{7, 2}));
                EXPECT_EQ(receipt.result->trace.captured(), 1u);
            }
            ++seen;
        };
        BatchLimits limits{
            .queue = oldest ? 5u : 2u,
            .bytes = oldest ? 2058u : 9000u,
            .flow = flow,
            .trace = {.mode = TraceMode::all, .evidence_bytes = 1024, .capture_bytes = 1}};
        auto report = batch(prepare(increment), sequence.jobs, sink, limits);
        EXPECT_EQ(report.bytes_per_slot, 1029u);
        EXPECT_EQ(report.dropped, 3u);
        EXPECT_EQ(report.produced, 2u);
        EXPECT_EQ(seen, report.requested);
    }
}

TEST(Batch, MissingObservationAndProviderFailureDoNotLoseFollowingJobs) {
    Sequence sequence;
    sequence.jobs[1].request.reset();
    auto runner = prepare([](Call call) {
        if (call.inputs[0].bytes[0] == std::byte{2}) {
            throw std::domain_error("Bad measurement");
        }
        increment(call);
    });
    auto sink = [](const Receipt &receipt) {
        if (receipt.id == 101) {
            EXPECT_EQ(receipt.status, Delivery::missing);
            EXPECT_FALSE(receipt.error);
        } else if (receipt.id == 102) {
            EXPECT_EQ(receipt.status, Delivery::failed);
            ASSERT_TRUE(receipt.error);
            EXPECT_THROW(std::rethrow_exception(receipt.error), RunError);
        } else {
            EXPECT_EQ(receipt.status, Delivery::produced);
        }
        EXPECT_EQ(bool(receipt.result), receipt.status == Delivery::produced);
    };
    auto report = batch(runner, sequence.jobs, sink, {.workers = 2, .queue = 3});
    EXPECT_EQ(report.missing, 1u);
    EXPECT_EQ(report.failed, 1u);
    EXPECT_EQ(report.produced, 3u);
}

TEST(Batch, CancellationAccountsForEveryUnstartedJob) {
    Sequence sequence;
    std::stop_source stop;
    size_t calls = 0;
    auto runner = prepare([&](Call call) {
        ++calls;
        increment(call);
    });
    auto sink = [&](const Receipt &receipt) {
        if (receipt.id == 100) {
            stop.request_stop();
        } else {
            EXPECT_EQ(receipt.status, Delivery::cancelled);
            EXPECT_FALSE(receipt.result);
        }
    };
    auto report = batch(runner, sequence.jobs, sink, {}, stop.get_token());
    EXPECT_EQ(calls, 1u);
    EXPECT_EQ(report.cancelled, 4u);
    EXPECT_EQ(report.produced, 1u);
    report = batch(runner, sequence.jobs, [](const Receipt &) {}, {.workers = 2}, stop.get_token());
    EXPECT_EQ(report.cancelled, 5u);
    EXPECT_EQ(calls, 1u);
}

TEST(Batch, SinkFailureJoinsWorkersAndLeavesPreparedPlanReusable) {
    Sequence sequence;
    auto runner = prepare(increment);
    auto fail = [](const Receipt &) { throw std::runtime_error("Sink closed"); };
    EXPECT_THROW((void)batch(runner, sequence.jobs, fail, {.workers = 2, .queue = 2}),
                 std::runtime_error);
    EXPECT_EQ(batch(runner, sequence.jobs, [](const Receipt &) {}).produced, 5u);
}

TEST(Batch, InvalidOrOverflowingLimitsFailBeforeExecution) {
    Sequence sequence;
    auto runner = prepare([](Call) { FAIL(); });
    const auto sink = [](const Receipt &) { FAIL(); };
    EXPECT_EQ(batch(runner, {}, sink).requested, 0u);
    EXPECT_THROW((void)batch(runner, sequence.jobs, sink, {.queue = 0}), std::invalid_argument);
    EXPECT_THROW((void)batch(runner, sequence.jobs, sink, {.workers = 0}), std::invalid_argument);
    EXPECT_THROW((void)batch(runner, sequence.jobs, sink, {.bytes = 3}), std::length_error);
    BatchLimits limits;
    limits.trace.mode = TraceMode::all;
    limits.trace.capture_bytes = std::numeric_limits<size_t>::max();
    EXPECT_THROW((void)batch(runner, sequence.jobs, sink, limits), std::length_error);
}

} // namespace didpix::pipe

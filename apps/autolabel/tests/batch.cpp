#include "fixture.hpp"
#include <didpix/apps/autolabel/batch.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::autolabel {
namespace {
std::vector<Delivery> empty_results(std::span<const Ticket> items, std::stop_token) {
    std::vector<Delivery> result;
    for (auto &t : items) {
        result.push_back({t, {}});
    }
    return result;
}

TEST(Batch, ExactOrderedLedgerIncludingTailAndBackpressure) {
    size_t reads = 0, received = 0;
    Work w{{1, 2},
           10241,
           [&](size_t i) {
               ++reads;
               return Job{test::ticket(i), 1, 3};
           },
           test::live(test::ticket()),
           empty_results,
           [&](auto rows) {
               for (auto &r : rows) {
                   EXPECT_EQ(r.index, received++);
                   EXPECT_EQ(r.status, Status::empty);
                   EXPECT_EQ(r.delivery->ticket.slot, r.index);
               }
               return Ack::committed;
           }};
    auto p = generate(w, {w.plan, w.count});
    EXPECT_EQ(p.state, Pause::done);
    EXPECT_EQ(p.calls, 1281u);
    EXPECT_EQ(received, w.count);
    EXPECT_EQ(reads, w.count);
    w.sink = [](auto) { return Ack::refused; };
    auto paused = generate(w, {w.plan, w.count});
    EXPECT_EQ(paused.calls, 1u);
    EXPECT_EQ(paused.cursor.next, 0u);
    EXPECT_EQ(paused.state, Pause::backpressure);
}

TEST(Batch, LostAcknowledgementReconcilesBeforeRetry) {
    std::stop_source stop;
    Work w{{2, 1},
           18,
           [](size_t i) { return Job{test::ticket(i), 1, 1}; },
           test::live(test::ticket()),
           empty_results,
           [](auto) -> Ack { throw std::runtime_error("lost acknowledgement"); }};
    auto p = generate(w, {w.plan, w.count});
    EXPECT_EQ(p.cursor.pending, 8u);
    EXPECT_EQ(generate(w, p.cursor).calls, 0u);
    w.reconcile = [](Cursor) { return Ack::committed; };
    w.sink = [&](auto rows) {
        EXPECT_EQ(rows.front().index, 8u);
        stop.request_stop();
        return Ack::committed;
    };
    auto q = generate(w, p.cursor, stop.get_token());
    EXPECT_EQ(q.state, Pause::stopped);
    EXPECT_EQ(q.remaining(), 2u);
    ++w.plan.revision;
    EXPECT_THROW((void)generate(w, q.cursor), std::invalid_argument);
}

TEST(Batch, ExplicitExclusionsOversizeAndFixedTail) {
    auto s = test::spec();
    s.limits.fixed_batch = 2;
    s.limits.input = 6;
    auto profile = std::make_shared<const Profile>(s, *test::schema());
    std::vector<Reason> reasons;
    Work w{{1, 1},
           5,
           [&](size_t i) {
               auto t = test::ticket(i);
               t.profile = profile;
               return Job{t, 1, i == 3 ? 7u : 3u, i == 2 ? Exclusion::locked : Exclusion::none};
           },
           test::live(test::ticket()),
           empty_results,
           [&](auto rows) {
               for (auto &r : rows) {
                   reasons.push_back(r.reason);
               }
               return Ack::committed;
           }};
    EXPECT_EQ(generate(w, {w.plan, w.count}).calls, 1u);
    EXPECT_EQ(reasons, (std::vector{Reason::none, Reason::none, Reason::protected_source,
                                    Reason::oversized, Reason::fixed_tail}));
}
} // namespace
} // namespace didpix::apps::autolabel

namespace didpix::apps::autolabel {
TEST(Batch, LateCompletionAfterCancellationCannotAdvanceTheCursor) {
    std::stop_source stop;
    size_t commits = 0;
    Work w{{1, 1},
           10,
           [](size_t i) { return Job{test::ticket(i), 1, 1}; },
           test::live(test::ticket()),
           [&](auto group, auto token) {
               stop.request_stop();
               return empty_results(group, token);
           },
           [&](auto) {
               ++commits;
               return Ack::committed;
           }};
    auto p = generate(w, {w.plan, w.count}, stop.get_token());
    EXPECT_EQ(p.state, Pause::stopped);
    EXPECT_EQ(p.remaining(), w.count);
    EXPECT_EQ(commits, 0u);
}
} // namespace didpix::apps::autolabel

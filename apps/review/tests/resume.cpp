#include <didpix/apps/review/resume.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::review {

namespace {

Queue work() {
    Sample rows[]{{{{1, 1}, 2}, 3, 4, Partition::train, true},
                  {{{1, 2}, 1}, 3, 4, Partition::train, true}};
    return choose(Scope({1, 7}, rows), {4, 5, {2}});
}

} // namespace

TEST(Resume, PinQueueAndSampleUntilHostCommits) {
    auto q = work();
    auto start = cursor(q);
    EXPECT_THROW((void)advance(q, start, q.items[1].sample.ref), std::invalid_argument);
    auto next = advance(q, start, *start.next);
    EXPECT_EQ(next.next, q.items[1].sample.ref);
    EXPECT_FALSE(advance(q, next, *next.next).next);
    ++q.snapshot.revision;
    EXPECT_THROW((void)advance(q, next, *next.next), std::invalid_argument);
}

TEST(Resume, StopAtUnknownOrOverBudgetWithoutOverflow) {
    auto q = work();
    std::optional<size_t> sizes[]{8, SIZE_MAX};
    auto w = prefetch(q, cursor(q), sizes, 2, SIZE_MAX);
    EXPECT_EQ(w.count, 1u);
    EXPECT_EQ(w.bytes, 8u);
    EXPECT_TRUE(w.blocked);
    sizes[0].reset();
    EXPECT_EQ(prefetch(q, cursor(q), sizes, 2, 100).count, 0u);
    EXPECT_EQ(prefetch(q, cursor(q, 1), sizes, 1, SIZE_MAX).bytes, SIZE_MAX);
}

} // namespace didpix::apps::review

#include <didpix/apps/inference/stream.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::inference {

namespace {
media::Frame live_frame(int64_t pts) {
    return {{pts}, {img::DType::u8, {1, 2, 3}, 6}};
}
} // namespace

TEST(Stream, SlowConsumerAccountsForEveryFrameIncludingEqualTimestamps) {
    Stream s(2, 7, 2, media::Overflow::drop_oldest);
    for (size_t i = 0; i < 100; ++i) {
        auto status = s.offer(live_frame(5));
        if (i >= 2) {
            EXPECT_EQ(status.dropped, (Key{2, 7, i - 2, 5}));
        }
    }
    auto packet = s.take();
    ASSERT_TRUE(packet);
    EXPECT_EQ(packet->key.ordinal, 98u);
    auto c = s.counts();
    EXPECT_EQ(c.received, c.delivered + c.dropped + c.pending);
    EXPECT_EQ(c.dropped, 98u);
}

TEST(Stream, BackpressureRetainsOwnershipAndNewestDropIsExplicit) {
    Stream s(1, 2, 1, media::Overflow::wait);
    EXPECT_FALSE(s.offer(live_frame(0)).retry);
    auto f = live_frame(1);
    EXPECT_TRUE(s.offer(std::move(f)).retry);
    EXPECT_EQ(f.view().cols(), 2);
    EXPECT_TRUE(s.take());
    EXPECT_FALSE(s.offer(std::move(f)).retry);
    EXPECT_EQ(s.counts().received, 2u);
    Stream latest(1, 1, 1, media::Overflow::drop_newest);
    (void)latest.offer(live_frame(1));
    EXPECT_EQ(latest.offer(live_frame(2)).dropped, (Key{1, 1, 1, 2}));
    EXPECT_THROW((void)Stream(1, 1, 0, media::Overflow::wait), std::invalid_argument);
}

TEST(Stream, VirtualCameraTransfersEveryUpstreamOrdinal) {
    media::Live feed({media::SourceKind::pattern, "", 1, media::Overflow::wait});
    Stream queue(42, 1, 2, media::Overflow::drop_oldest);
    size_t lost = 0;
    while (auto frame = feed.next()) {
        auto status = queue.offer(std::move(*frame));
        if (status.dropped) {
            EXPECT_EQ(status.dropped->ordinal, lost);
            EXPECT_EQ(status.dropped->pts, static_cast<int64_t>(lost));
            ++lost;
        }
    }
    EXPECT_EQ(feed.backlog().dropped, 0u);
    EXPECT_EQ(lost, 8u);
    EXPECT_EQ(queue.counts().pending, 2u);
}
} // namespace didpix::apps::inference

#include <didpix/media/live.hpp>
#include <gtest/gtest.h>

namespace didpix::media {

TEST(Live, BoundedVirtualCameraAndDrain) {
    Live feed({SourceKind::pattern, "", 1});
    EXPECT_EQ(feed.info().width, 64);
    size_t frames = 0;
    while (auto f = feed.next()) {
        EXPECT_EQ(f->stamp.pts, frames++);
        EXPECT_LE(feed.backlog().pending, 1u);
    }
    EXPECT_EQ(frames, 10u);
    EXPECT_EQ(feed.backlog().dropped, 0u);
}

TEST(Live, DropAccountingAndCancellation) {
    for (auto policy : {Overflow::drop_oldest, Overflow::drop_newest}) {
        Live feed({SourceKind::pattern, "", 1, policy});
        while (feed.next()) {
        }
        auto counts = feed.backlog();
        EXPECT_EQ(counts.received, 10u);
        EXPECT_EQ(counts.delivered + counts.dropped, 10u);
    }
    std::stop_source stop;
    Live feed({SourceKind::pattern, "", 1}, {.stop = stop.get_token()});
    stop.request_stop();
    EXPECT_THROW((void)feed.next(), std::system_error);
}

TEST(Live, RefuseOtherProtocolsBeforeOpen) {
    EXPECT_THROW((void)Live({SourceKind::rtsp, "file:///invalid"}), std::invalid_argument);
    EXPECT_THROW((void)Live({SourceKind::camera, "", 0}), std::invalid_argument);
}

} // namespace didpix::media

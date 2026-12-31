#include <didpix/apps/autolabel/inbox.hpp>
#include "fixture.hpp"
#include <gtest/gtest.h>
#include <algorithm>

namespace didpix::apps::autolabel {
TEST(Inbox, DeliveryOrderDoesNotChangeTheWinningGeneration) {
    std::array<int, 3> order{0, 1, 2};
    do {
        Inbox inbox;
        auto t = test::ticket();
        auto newer = t;
        ++newer.attempt;
        ++newer.pin.context.generation;
        inbox.open(t);
        inbox.open(newer);
        for (auto index : order) {
            auto current = index == 2 ? newer : t;
            Delivery d{current, {}};
            if (index) {
                d.items.push_back(test::item(current, index));
            }
            auto result = inbox.receive(std::move(d), test::live(newer), ann::Rejections({}));
            EXPECT_EQ(result.state, index == 2 ? Admission::received : Admission::stale);
        }
        EXPECT_EQ(inbox.size(), 1u);
        EXPECT_TRUE(inbox.find({1, 4, 2}));
    } while (std::next_permutation(order.begin(), order.end()));
}

TEST(Inbox, RepeatsCollisionsAndPagedEviction) {
    Inbox box(2);
    auto t = test::ticket();
    box.open(t);
    auto send = [&](Delivery d) {
        return box.receive(std::move(d), test::live(t), ann::Rejections({})).state;
    };
    EXPECT_EQ(send({t, {test::item(t, 1), test::item(t, 2), test::item(t, 3)}}), Admission::full);
    EXPECT_EQ(box.size(), 0u);
    EXPECT_EQ(send({t, {test::item(t, 2), test::item(t, 1)}}), Admission::received);
    EXPECT_EQ(send({t, {test::item(t, 1)}}), Admission::duplicate);
    EXPECT_EQ(send({t, {test::item(t, 1, 4)}}), Admission::conflict);
    auto page = box.page(0, 1);
    EXPECT_TRUE(page.more);
    EXPECT_EQ(page.ids[0].proposal, 2u);
    EXPECT_TRUE(box.release(page.ids[0]));
    EXPECT_EQ(box.page(page.cursor, 1).ids.at(0).proposal, 1u);
    EXPECT_TRUE(box.release({1, 4, 1}));
    EXPECT_EQ(box.bytes(), 0u);
}

TEST(Inbox, RejectedGeometryIsScopedAndDatasetsStayDistinct) {
    Inbox box;
    auto t = test::ticket();
    auto old = test::item(t, 1).proposal()->decide(t.pin.context,
                                                   {ann::Disposition::rejected, 1, 2, "wrong"});
    box.open(t);
    auto result = box.receive({t, {test::item(t, 2)}}, test::live(t), ann::Rejections({&old, 1}));
    EXPECT_EQ(result.rejected.size(), 1u);
    for (auto dataset : {1u, 2u}) {
        t.slot++;
        t.pin.source.snapshot.id = t.pin.source.subject.sample.key.dataset = dataset;
        box.open(t);
        EXPECT_EQ(box.receive({t, {test::item(t, 1)}}, test::live(t), ann::Rejections({}))
                      .admitted.size(),
                  1u);
    }
    EXPECT_EQ(box.size(), 2u);
}
} // namespace didpix::apps::autolabel

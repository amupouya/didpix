#include <didpix/apps/inference/handoff.hpp>
#include "fixture.hpp"
#include <gtest/gtest.h>

namespace didpix::apps::inference {

TEST(Handoff, SuggestionsRequireHumanReviewAndRejectionsSurviveNewIds) {
    auto b = test::saved();
    Pin pin{b.keys[0], {1, 2, 3, 4, 5, 6, 7, 8}, "model"};
    Evidence e(std::move(b), {pin});
    std::array ids{Payload{0, 41, 9}};
    auto delivered = handoff(e, 0, pin, ids, ann::Rejections({}));
    ASSERT_TRUE(delivered.items.at(0).region);
    EXPECT_EQ(delivered.items.at(0).region->bounds, test::region().bounds);
    const auto &proposal = delivered.items.at(0).proposal;
    EXPECT_EQ(proposal.state(), ann::Disposition::suggested);
    std::array history{
        proposal.decide(pin.context, {ann::Disposition::rejected, 1, 1, "incorrect"})};
    ids[0].proposal = 42;
    auto next = handoff(e, 0, pin, ids, ann::Rejections(history));
    EXPECT_TRUE(next.items.empty());
    EXPECT_EQ(next.repeated, (std::vector<uint64_t>{42}));
}

TEST(Handoff, DeniesStaleContextsWrongRowsAndUnboundedPayloads) {
    auto b = test::saved();
    Pin pin{b.keys[0], {1, 2, 3, 4, 5, 6, 7, 8}, "model"};
    Evidence e(std::move(b), {pin});
    std::array ids{Payload{0, 41, 9}};
    ann::Rejections none({});
    EXPECT_THROW((void)handoff(e, 0, pin, ids, none, 12), std::length_error);
    ids[0].index = 1;
    EXPECT_THROW((void)handoff(e, 0, pin, ids, none), std::invalid_argument);
    ids[0].index = 0;
    pin.context.generation++;
    EXPECT_THROW((void)handoff(e, 0, pin, ids, none), std::invalid_argument);
}

TEST(Handoff, EmptyResultsAlsoRequireTheCurrentResourceRevision) {
    auto b = test::saved({});
    Pin pin{b.keys[0], {1, 2, 3, 4, 5, 6, 7, 8}, "model"};
    Evidence evidence(std::move(b), {pin});
    ++pin.key.revision;
    EXPECT_THROW((void)handoff(evidence, 0, pin, {}, ann::Rejections({})), std::invalid_argument);
}
} // namespace didpix::apps::inference

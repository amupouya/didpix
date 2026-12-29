#include <didpix/predict/proposal.hpp>
#include <gtest/gtest.h>

#include <array>

namespace didpix::predict {
TEST(Proposal, ClassAndExactPayloadArePartOfRepeatEvidence) {
    Classes c(ann::Schema(4, {{1, "one"}, {2, "two"}}), {{1}, {2}}, Activation::probability);
    ann::Context ctx{1, 2, 3, 4, 5, 6, 7, 8};
    std::array e{Evidence{1, 9, 10, 3, {1, .8, 0}, "shape"}};
    auto a = suggest(ctx, ctx, c, e, ann::Rejections({}));
    auto &p = a.items.at(0).proposal;
    EXPECT_EQ(p.state(), ann::Disposition::suggested);
    std::array old{p.decide(ctx, {ann::Disposition::rejected, 8, 2, "incorrect"})};
    ann::Rejections index(old);
    e[0].id = 77;
    EXPECT_EQ(suggest(ctx, ctx, c, e, index).repeated, (std::vector<uint64_t>{77}));
    e[0].score = {2, .8, 1};
    EXPECT_EQ(suggest(ctx, ctx, c, e, index).items.size(), 1u);
}

TEST(Proposal, StalePromptsCannotReplaceEdits) {
    Classes c(ann::Schema(4, {{1, "one"}}), {{1}}, Activation::probability);
    ann::Context ctx{1, 2, 3, 4, 5, 6, 7, 8}, stale = ctx;
    stale.generation--;
    EXPECT_THROW((void)suggest(stale, ctx, c, {}, ann::Rejections({})), std::invalid_argument);
    std::array e{Evidence{1, 9, 10, 3, {1, .8, 0}, "shape"}};
    EXPECT_THROW((void)suggest(ctx, ctx, c, e, ann::Rejections({}), 1), std::length_error);
}
} // namespace didpix::predict

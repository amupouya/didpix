#include <didpix/predict/proposal.hpp>
#include <gtest/gtest.h>

#include <array>

namespace didpix::predict {
TEST(Proposal, RegionSurvivesItsSourceAndUsesVersionOneWireIdentity) {
    Classes c(ann::Schema(4, {{1, "one"}}), {{1}}, Activation::probability);
    ann::Context ctx{1, 2, 3, 4, 5, 6, 7, 8};
    Region region{{5, 3}, 8, 2, {1, .8, 0}, {-0., 0, 1, 2}};
    const std::array ids{RegionId{0, 42, 17}};
    const std::array<size_t, 1> kept{0};
    auto deliver = [&](size_t limit) {
        return suggest_regions(ctx, ctx, c, {5, 3, 7, -1}, std::span(&region, 1), kept, ids,
                               ann::Rejections({}), limit);
    };
    auto items = deliver(92).items;
    ASSERT_EQ(items.size(), 1u);
    const auto &s = items.front();
    ASSERT_TRUE(s.region);
    region.bounds.x1 = .25;
    EXPECT_EQ(s.region->bounds.x1, 0);
    EXPECT_EQ(s.region->row, 2u);
    std::string expected("1/0/");
    expected.resize(92, 0);
    expected[4] = 1;
    expected[12] = 5;
    expected[20] = 3;
    expected[28] = 7;
    expected[36] = 1;
    expected.replace(44, 8, 8, char(255));
    expected[74] = char(240);
    expected[75] = 63;
    expected[83] = 64;
    EXPECT_EQ(s.proposal.candidate().identity, expected);
    EXPECT_THROW((void)deliver(91), std::length_error);
    region.origin.revision++;
    EXPECT_THROW((void)deliver(100), std::invalid_argument);
}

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

#include <didpix/ann/proposal.hpp>
#include <gtest/gtest.h>
#include <array>
#include <stdexcept>

namespace didpix::ann {

TEST(Proposal, DeferralRequiresFreshPromptAndHumanResult) {
    Context c{2, 3, 4, 5, 6, 7, 8, 9, ObjectKey{11, 12}};
    Proposal p({1, 42, c, .85, "mask:v1"});
    auto d = p.decide(c, {Disposition::deferred, 1, 1, "inspect"});
    auto stale = c;
    ++stale.generation;
    Object human{{11, 13}, 2, 5, {{7}}};
    const Resolution edit{Disposition::edited, 2, 2, "corrected"};
    EXPECT_THROW((void)d.decide(stale, edit, &human), std::invalid_argument);
    EXPECT_THROW((void)d.decide(c, edit), std::invalid_argument);
    auto accepted = d.decide(c, edit, &human);
    ASSERT_EQ(accepted.history().size(), 2u);
    EXPECT_EQ(accepted.history().back().result, human.key);
    EXPECT_EQ(p.state(), Disposition::suggested);
    EXPECT_THROW((void)accepted.decide(c, edit, &human), std::invalid_argument);
    human.layer = Layer::reference;
    EXPECT_THROW((void)p.decide(c, edit, &human), std::invalid_argument);
}

TEST(Proposal, RejectionsAreScopedAndExact) {
    Candidate c{1, 2, {3, 4, 5, 6, 7, 8, 9, 10}, .75, "box:abcd"};
    Proposal original(c);
    Rejections rejected(
        std::array{original.decide(c.context, {Disposition::rejected, 1, 0, "wrong"})});
    ++c.id;
    EXPECT_TRUE(rejected.suppress(c));
    c.identity += 'x';
    EXPECT_FALSE(rejected.suppress(c));
    c.identity.pop_back();
    ++c.context.snapshot;
    EXPECT_FALSE(rejected.suppress(c));
    --c.context.snapshot;
    ++c.context.model;
    EXPECT_FALSE(rejected.suppress(c));
}

} // namespace didpix::ann

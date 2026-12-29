#include <didpix/apps/cleaner/quarantine.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::cleaner {

TEST(Quarantine, RestoreOriginalDocumentAndSampleCorrespondence) {
    data::Document doc{{3, 7}, 1};
    data::Sample row{.ref = {{1, 2}, 4}, .locator = "a.png", .documents = {&doc, 1}};
    data::Dataset base(data::Snapshot({{1, 8}}, {&row, 1}));
    Copy copy{row.ref, 9, {}, true};
    Approval approve{2, {1, 8}, {{1, 9}, {{1, 8}}}};
    auto preview = quarantine(base, approve, {&copy, 1});
    auto next = preview.apply(base);
    EXPECT_FALSE(base.snapshot().at(0).quarantined);
    EXPECT_TRUE(next.snapshot().at(0).quarantined);
    EXPECT_EQ(next.snapshot().at(0).ref.revision, 5u);
    auto restored = preview.compensate(next, 10);
    auto &original = restored.snapshot().at(0);
    EXPECT_EQ(original.ref, row.ref);
    EXPECT_EQ(original.locator, "a.png");
    EXPECT_EQ(original.documents.front(), doc);
    EXPECT_FALSE(original.quarantined);
    EXPECT_THROW((void)preview.compensate(restored, 11), data::Rejected);
    EXPECT_THROW((void)quarantine(next, approve, {&copy, 1}), data::Rejected);
}

TEST(Quarantine, RejectMissingReviewOrWrongSurvivor) {
    data::Sample rows[]{{{{1, 1}, 2}}, {{{1, 2}, 3}}};
    data::Dataset base(data::Snapshot({{1, 5}}, rows));
    Approval a{1, {1, 5}, {{1, 6}, {{1, 5}}}};
    data::Focus unique{6, {3, 4}};
    Copy copies[]{{rows[0].ref, 1, {&unique, 1}, true}, {rows[1].ref, 8, {}, true}};
    Comparison pair{
        {copies[0].ref, copies[1].ref, 0}, Match::exact, std::numeric_limits<double>::infinity()};
    EXPECT_THROW((void)quarantine(base, a, copies), std::invalid_argument);
    EXPECT_THROW((void)quarantine(base, a, copies, copies[1].ref, {&pair, 1}),
                 std::invalid_argument);
    auto preview = quarantine(base, a, copies, copies[0].ref, {&pair, 1});
    EXPECT_FALSE(preview.candidate().snapshot().at(0).quarantined);
    EXPECT_TRUE(preview.candidate().snapshot().at(1).quarantined);
    copies[0].complete = false;
    EXPECT_THROW((void)quarantine(base, a, copies, copies[0].ref, {&pair, 1}),
                 std::invalid_argument);
}

} // namespace didpix::apps::cleaner

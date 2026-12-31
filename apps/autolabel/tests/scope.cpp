#include <didpix/apps/autolabel/scope.hpp>
#include <gtest/gtest.h>
#include <array>

namespace didpix::apps::autolabel {
TEST(Scope, PreservesRankAndExclusionsWithoutReadingMedia) {
    data::Slot slot{
        .role = 2, .state = data::Availability::available, .asset = data::Version{3, 4}};
    data::Sample rows[]{{.ref = {{1, 1}, 2}, .slots = {&slot, 1}},
                        {.ref = {{1, 3}, 2}, .slots = {&slot, 1}}};
    data::Snapshot snapshot({{1, 2}}, rows);
    data::Subject order[]{{rows[1].ref}, {rows[0].ref}, {{{1, 2}, 1}}};
    data::Selection selection({1, 2}, data::Level::sample, order);
    const Access rights[]{{true}, {true, false, true}, {true}};
    auto work = plan(snapshot, selection, 2, 4, rights);
    ASSERT_EQ(work.size(), 3u);
    EXPECT_EQ(work[0].source.subject.sample.key.id, 3u);
    EXPECT_EQ(work[0].reason, Exclusion::none);
    EXPECT_EQ(work[1].reason, Exclusion::protected_split);
    EXPECT_EQ(work[2].reason, Exclusion::unavailable);
    EXPECT_THROW((void)plan(snapshot, selection, 2, 4, {}), std::invalid_argument);
    EXPECT_THROW((void)plan(snapshot, selection, 2, 4, rights, {.bytes = 1}), std::length_error);
}
} // namespace didpix::apps::autolabel

namespace didpix::apps::autolabel {
TEST(Scope, MissingNegativeAndReviewedAreDifferent) {
    data::Slot slot{
        .role = 2, .state = data::Availability::available, .asset = data::Version{3, 4}};
    data::Document doc{{4, 1}, 1};
    data::Coverage missing{4, ann::LabelFile::missing, ann::Examination::unseen};
    data::Coverage negative{4, ann::LabelFile::empty, ann::Examination::negative};
    data::Sample rows[]{{.ref = {{1, 1}, 2},
                         .slots = {&slot, 1},
                         .documents = {&doc, 1},
                         .coverage = {&missing, 1}},
                        {.ref = {{1, 2}, 2},
                         .slots = {&slot, 1},
                         .documents = {&doc, 1},
                         .coverage = {&negative, 1}},
                        {.ref = {{1, 3}, 2}, .slots = {&slot, 1}, .documents = {&doc, 1}}};
    data::Snapshot snapshot({{1, 2}}, rows);
    data::Subject order[]{{rows[0].ref}, {rows[1].ref}, {rows[2].ref}};
    data::Selection selection({1, 2}, data::Level::sample, order);
    const Access rights[]{{true}, {true}, {.permitted = true, .reviewed = true}};
    auto members = plan(snapshot, selection, 2, 4, rights);
    EXPECT_EQ(members[0].reason, Exclusion::none);
    EXPECT_EQ(members[0].file, ann::LabelFile::missing);
    EXPECT_EQ(members[1].reason, Exclusion::negative);
    EXPECT_EQ(members[2].reason, Exclusion::reviewed);
}
} // namespace didpix::apps::autolabel

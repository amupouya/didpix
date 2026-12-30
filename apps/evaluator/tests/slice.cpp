#include <didpix/apps/evaluator/slice.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::evaluator {

namespace {

Detection weak() {
    data::Ref a{{1, 7}, 1}, b{{2, 7}, 2}, c{{2, 8}, 1};
    Roster r({1, 3}, eval::Split::test, {{a, 1, 1}, {b, 1, 1}, {c, 1, 1}});
    geo::XYXY z{0, 0, 2, 2};
    Predictions p{{2, 8}, {a, b, c}, {{{a, 2, 7, z, 4}, .2}, {{a, 4, 7, z, 8}, .9}}};
    Labels t{{3, 2}, {a, b, c}, {{{b, 2, 7, z, 4}}}};
    return Detection(Evidence(r, {{}, {7}}, p, t));
}

} // namespace

TEST(Slice, HalfOpenAreaAndOriginalDatasetKeys) {
    auto selected = slice(weak(), {1, 1, 7, {{4, 8}}});
    EXPECT_EQ(selected.samples.size(), 3u);
    EXPECT_EQ(selected.counts, (eval::Counts{0, 1, 1}));
    ASSERT_EQ(selected.errors.size(), 2u);
    EXPECT_EQ(selected.errors[0].sample.key.dataset, 1u);
    EXPECT_EQ(selected.errors[1].sample.key.dataset, 2u);
    EXPECT_EQ(selected.errors[1].status, eval::Status::miss);
    EXPECT_EQ(selected.errors[1].object, 2u);
    EXPECT_EQ(slice(weak(), {2}).rates.precision.reason, eval::Missing::no_predictions);
}

TEST(Slice, HumanAttributionNeverInfersCausesFromCounts) {
    auto selected = slice(weak());
    Finding rows[]{{selected.errors[0], Cause::model}, {selected.errors[2], Cause::annotation}};
    auto out = attribute(selected, rows);
    EXPECT_EQ(out.model, 1u);
    EXPECT_EQ(out.annotation, 1u);
    EXPECT_EQ(out.unresolved, 1u);
    ++rows[1].error.labels.revision;
    EXPECT_THROW((void)attribute(selected, rows), std::invalid_argument);
    rows[1] = rows[0];
    EXPECT_THROW((void)attribute(selected, rows), std::invalid_argument);
}

} // namespace didpix::apps::evaluator

#include <didpix/fmt/loss.hpp>
#include <gtest/gtest.h>
#include <algorithm>

namespace didpix::fmt {

namespace {

const ExportKey key{{"didpix.test", "1", "rows", "image", "detect"},
                    {1, 1},
                    {2, 2},
                    {3, 3},
                    {4, 4},
                    {5, 5},
                    "digits=9"};
const Subject subject{{{0, 7}, 4}, {2, 8}, ann::ObjectKey{9, 3}, Entity::object};
const Finding mask{{subject, "mask"}, Change::approximated, "occupied bounds"};
const Finding crowd{{subject, "crowd"}, Change::omitted, "no crowd bit", true, Presence::absent};

} // namespace

TEST(Loss, CountsAcrossChunksAreIndependentOfWitnessCap) {
    auto second = mask;
    second.field.subject.object->id = 11;
    Audit audit(key.target, 1);
    Finding first[]{mask, second};
    audit.add(first);
    audit.add({&crowd, 1});
    auto report = std::move(audit).finish(true);
    EXPECT_EQ(report.totals.samples, 1u);
    EXPECT_EQ(report.totals.objects, 2u);
    EXPECT_EQ(report.totals.fields, 3u);
    EXPECT_EQ(report.examples.size(), 1u);
    EXPECT_EQ(report.totals.by_change[size_t(Change::approximated)], 2u);
    EXPECT_THROW((void)check(key, first, {}, true, 0, {.bytes = 1}), std::length_error);
}

TEST(Loss, DecisionsAreScopedToExactFactsAndPinnedVersions) {
    Finding pending[]{mask, crowd};
    auto blocked = check(key, pending);
    size_t calls = 0;
    auto write = [&](const Plan &p, const ExportKey &k) {
        p.require(k);
        ++calls;
    };
    EXPECT_THROW(write(blocked, key), std::logic_error);
    EXPECT_FALSE(check(key, pending, pending, false).ready());
    EXPECT_FALSE(check(key, pending, {&mask, 1}).ready());
    auto approved = check(key, pending, pending);
    auto stale = key;
    ++stale.mapping.revision;
    EXPECT_THROW(write(approved, stale), std::invalid_argument);
    stale = key;
    stale.settings = "digits=3";
    EXPECT_THROW(write(approved, stale), std::invalid_argument);
    EXPECT_EQ(calls, 0u);
    write(approved, key);
    EXPECT_EQ(calls, 1u);
    pending[0].reason = "different approximation";
    EXPECT_THROW((void)check(key, pending, {&mask, 1}), std::invalid_argument);
}

TEST(Loss, MissingSidecarsAndBlockers) {
    auto recoverable = crowd;
    recoverable.recovery = data::Version{4, 5};
    EXPECT_THROW((void)check(key, {&recoverable, 1}), std::invalid_argument);
    auto bundle = key;
    bundle.sidecars.push_back(*recoverable.recovery);
    auto plan = check(bundle, {&recoverable, 1});
    EXPECT_TRUE(plan.ready());
    EXPECT_EQ(plan.report().totals.recovered, 1u);
    EXPECT_EQ(plan.report().totals.by_change[size_t(Change::omitted)], 1u);
    Finding hole{{subject, "hole"}, Change::unsupported, "holes unsupported"};
    EXPECT_FALSE(check(key, {&hole, 1}).ready());
    EXPECT_THROW((void)check(key, {&hole, 1}, {&hole, 1}), std::invalid_argument);
}

TEST(Loss, JoinByIdentityAndMeasureOnlyContinuousFields) {
    Fact a[]{{{subject, "x"}, 10., "px", true},       {{subject, "y"}, 1., "m", true},
             {{subject, "id"}, UINT64_MAX},           {{subject, "coverage"}, Presence::absent},
             {{subject, "tag"}, std::string{}},       {{subject, "removed"}, true},
             {{subject, "unsure"}, Presence::unknown}};
    Fact b[]{{{subject, "tag"}, Presence::null},
             {{subject, "y"}, 1.5, "m", true},
             {{subject, "id"}, uint64_t(0)},
             {{subject, "x"}, 10.125, "px", true},
             {{subject, "coverage"}, Presence::absent},
             {{subject, "added"}, false},
             {{subject, "unsure"}, Presence::unknown}};
    Tolerance t[]{{"px", .125}, {"m", .1}};
    auto r = compare(a, b, t, 1);
    EXPECT_EQ(r.matched, 6u);
    EXPECT_EQ(r.extra, 1u);
    EXPECT_EQ(r.missing, 1u);
    EXPECT_EQ(r.changed, 4u);
    EXPECT_EQ(r.incomparable, 1u);
    EXPECT_EQ(r.within, 1u);
    ASSERT_EQ(r.drift.size(), 2u);
    EXPECT_EQ(r.drift[0].index, 0u);
    EXPECT_EQ(r.drift[0].maximum, .125);
    EXPECT_EQ(r.drift[1].maximum, .5);
    EXPECT_EQ(r.examples.size(), 1u);
    b[0] = b[1];
    EXPECT_THROW((void)compare(a, b), std::invalid_argument);
}

} // namespace didpix::fmt

#include <didpix/data/diff.hpp>
#include <gtest/gtest.h>

namespace didpix::data {

TEST(Diff, LocatorEncodingPixelsAndCalibrationAreIndependent) {
    Slot a{.role = 1,
           .asset = Version{1, 1},
           .calibration = Version{1, 0},
           .encoded = Fingerprint{1, 0, 3},
           .pixels = Fingerprint{2, 0, 4}};
    Slot b = a;
    b.encoded->value++;
    b.calibration->revision++;
    Sample x{.ref = {{1, 7}, 1}, .locator = "a", .slots = {&a, 1}}, y = x;
    y.locator = "b";
    y.slots = {&b, 1};
    auto d = compare(&x, &y);
    EXPECT_TRUE(d.differs(Aspect::locator));
    EXPECT_TRUE(d.differs(Aspect::encoded));
    EXPECT_TRUE(d.differs(Aspect::calibration));
    EXPECT_FALSE(d.differs(Aspect::pixels));
    EXPECT_FALSE(d.uncertain(Aspect::pixels));
    b.pixels->profile++;
    EXPECT_TRUE(compare(&x, &y).uncertain(Aspect::pixels));
}

TEST(Diff, MergeContinuationAndPartialAbsence) {
    Sample rows[]{{{{1, 0}, 1}}, {{{1, 1}, 1}}, {{{1, 2}, 1}}};
    Snapshot s({{1, 1}}, {rows, 2}, 1), t({.version = {1, 2}, .complete = false}, {rows + 1, 2}, 1);
    auto d = diff(s, t, 1);
    ASSERT_TRUE(d.next);
    EXPECT_EQ(d.rows.front().kind, Kind::unresolved);
    auto tail = diff(s, t, 1, false, d.next);
    EXPECT_EQ(tail.rows.front().kind, Kind::added);
    EXPECT_FALSE(tail.complete);
    EXPECT_EQ(diff(t, s, 3).rows[1].kind, Kind::removed);
    EXPECT_EQ(diff(s, s, 3).shared, 2u);
    EXPECT_THROW((void)diff(t, s, 1, false, d.next), std::invalid_argument);
}

TEST(Diff, AmbiguousExternalMappingsAreReported) {
    Sample a{{{1, 1}, 1}}, b{{{2, 2}, 1}};
    Snapshot s({{1, 1}}, {&a, 1}), t({{2, 1}}, {&b, 1});
    Correspondence pairs[]{{a.ref.key, b.ref.key}, {a.ref.key, b.ref.key}};
    auto r = align(s, t, pairs);
    EXPECT_EQ(r[1].kind, Kind::unresolved);
    EXPECT_TRUE(r[0].uncertain(Aspect::membership));
    EXPECT_THROW((void)diff(s, t, 2), std::invalid_argument);
}

} // namespace didpix::data

namespace didpix::data {

TEST(Diff, GeometryEditDoesNotBecomeAClassChange) {
    Label before{{1, {3, 2}}, 5}, after{{1, {3, 3}}, 5};
    Document d1{{1, 2}, 1}, d2{{1, 3}, 1};
    Sample a{.ref = {{1, 8}, 1},
             .documents = {&d1, 1},
             .labels = {&before, 1},
             .geometry = Version{8, 1},
             .labels_complete = true};
    auto b = a;
    b.ref.revision++;
    b.labels = {&after, 1};
    b.documents = {&d2, 1};
    b.geometry->revision++;
    auto d = compare(&a, &b);
    EXPECT_TRUE(d.differs(Aspect::geometry));
    EXPECT_TRUE(d.differs(Aspect::annotation));
    EXPECT_FALSE(d.differs(Aspect::classes));
    after.label = 4;
    EXPECT_TRUE(compare(&a, &b).differs(Aspect::classes));
}

} // namespace didpix::data

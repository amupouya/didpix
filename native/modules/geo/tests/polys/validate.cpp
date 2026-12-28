#include <didpix/geo/polys.hpp>
#include <gtest/gtest.h>

#include <limits>
#include <stdexcept>

namespace {
using namespace didpix::geo;

const Ring outer{{0, 0}, {10, 0}, {10, 8}, {0, 8}};
const Ring inner{{2, 2}, {6, 2}, {6, 4}, {2, 4}};

TEST(Validate, RingRolesAreExplicitAndInputIsPreserved) {
    const Polys input{{outer, {inner}}};
    const auto copy = input;
    EXPECT_EQ(validate(input).issue, PolyIssue::none);
    EXPECT_EQ(input, copy);
    EXPECT_EQ(validate(Polys{}).issue, PolyIssue::none);
}

TEST(Validate, StructuralFailuresAreDistinct) {
    EXPECT_EQ(validate(Polys{{{{0, 0}, {1, 0}, {0, 0}}, {}}}).issue, PolyIssue::too_short);
    auto bad = outer;
    bad[1] = bad[0];
    EXPECT_EQ(validate(Polys{{bad, {}}}).issue, PolyIssue::duplicate_vertex);
    bad[1].y = std::numeric_limits<double>::quiet_NaN();
    EXPECT_EQ(validate(Polys{{outer, {bad}}}).issue, PolyIssue::nonfinite);
}

TEST(Validate, SelfIntersectionHasDiagnosticAndNoImplicitRepair) {
    const Ring bow{{0, 0}, {4, 4}, {0, 4}, {4, 0}};
    const auto result = validate(Polys{{bow, {}}});
    EXPECT_EQ(result.issue, PolyIssue::invalid_topology);
    EXPECT_FALSE(result.reason.empty());
    EXPECT_EQ(result.location, (Point2{2, 2}));
    EXPECT_THROW((void)signed_area(bow), std::invalid_argument);
    EXPECT_THROW((void)winding(bow), std::invalid_argument);
}

TEST(Validate, RejectsInvalidHoleAndComponentRelationships) {
    const Ring outside{{12, 0}, {14, 0}, {14, 1}, {12, 1}};
    const Ring nested{{3, 2.5}, {4, 2.5}, {4, 3}, {3, 3}};
    const Ring crossing{{9, 1}, {11, 1}, {11, 3}, {9, 3}};
    EXPECT_EQ(validate(Polys{{outer, {outside}}}).issue, PolyIssue::invalid_topology);
    EXPECT_EQ(validate(Polys{{outer, {inner, nested}}}).issue, PolyIssue::invalid_topology);
    EXPECT_EQ(validate(Polys{{outer, {crossing}}}).issue, PolyIssue::invalid_topology);
    EXPECT_EQ(validate(Polys{{outer, {}}, {inner, {}}}).issue, PolyIssue::invalid_topology);
    EXPECT_EQ(validate(Polys{{outer, {inner}}, {nested, {}}}).issue, PolyIssue::none);
    EXPECT_EQ(validate(Polys{{outer, {}}, {outside, {}}}).issue, PolyIssue::none);
}
} // namespace

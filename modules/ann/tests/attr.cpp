#include <didpix/ann/attr.hpp>
#include <gtest/gtest.h>
#include <array>
#include <limits>
#include <stdexcept>

namespace didpix::ann {

namespace {

using enum FieldType;
using enum AttrError;
constexpr auto top = std::numeric_limits<std::uint64_t>::max();
constexpr auto large = (std::uint64_t{1} << 53) + 1;
constexpr AttrBudget budget{100000, 500000, 500000, 1000000, 100000};
constexpr auto nan_value = std::numeric_limits<double>::quiet_NaN();

TEST(Attributes, OwnsDefinitionsAndSortsExactKeys) {
    std::vector<Field> source{{top, "color", choice, true, 1, 2, {}, {}, {"red", "blue"}},
                              {0, "locked", boolean}};
    Attributes fields(source);
    source.clear();
    ASSERT_EQ(fields.fields().size(), 2u);
    EXPECT_EQ(fields.fields()[0].id, 0u);
    EXPECT_EQ(fields.find(large), nullptr);
    ASSERT_NE(fields.find(top), nullptr);
    EXPECT_EQ(fields.find(top)->name, "color");
    EXPECT_EQ(fields.find(top)->allowed, (std::vector<Value>{"blue", "red"}));
}

TEST(Attributes, RejectsInvalidDefinitionsBeforeUse) {
    const Field invalid[]{{0, "", boolean},
                          {1, "x", static_cast<FieldType>(255)},
                          {1, "x", text, false, 2, 1},
                          {2, "x", i64, false, 1, 1, std::int64_t{2}, std::int64_t{1}},
                          {3, "x", boolean, false, 1, 1, true},
                          {4, "x", real, true, 1, 1, {}, nan_value},
                          {5, "x", u64, true, 1, 1, std::int64_t{0}},
                          {6, "x", i64, false, 1, 1, {}, {}, {false}},
                          {7, "x", real, false, 1, 1, {}, {}, {nan_value}},
                          {8, "x", real, false, 1, 1, 0., 1., {1.5}},
                          {9, "x", choice},
                          {10, "x", choice, false, 1, 1, {}, {}, {"a", "a"}},
                          {11, "x", choice, false, 1, 1, {}, {}, {""}},
                          {12, "x", choice, false, 2, 3, {}, {}, {"a"}}};
    for (const auto &field : invalid) {
        SCOPED_TRACE(field.id);
        EXPECT_THROW((void)Attributes({field}), std::invalid_argument);
    }
    EXPECT_THROW((void)Attributes({{0, "a", text}, {0, "b", text}}), std::invalid_argument);
    EXPECT_THROW((void)Attributes({{0, "a", text}, {1, "a", text}}), std::invalid_argument);
}

TEST(Attributes, PreservesExactValuesAndReportsOnlyInvalidMiddleRow) {
    const Attributes fields({{top, "source", u64, true, 1, 1, large, top},
                             {0, "locked", boolean, true},
                             {1, "note", text, true},
                             {2, "weight", real, false, 1, 1, 0., 1.},
                             {3, "offset", i64, true, 1, 1, INT64_MIN, std::int64_t{0}}});
    const Value lo[]{large}, hi[]{top}, off[]{false}, zero[]{std::int64_t{0}}, empty[]{""},
        bad[]{nan_value}, small[]{large - 1}, minimum[]{INT64_MIN};
    const Assignment a[]{{top, lo}, {3, minimum}, {1, empty}, {0, off}};
    const Assignment b[]{{4, empty}, {top, small}, {0, zero}, {2, bad}, {3, zero}, {3, off}};
    const Assignment c[]{{0, off}, {1, empty}, {3, zero}, {top, hi}};
    const auto report = fields.validate(std::array<AttrRow, 3>{a, b, c}, budget);
    EXPECT_TRUE(report.complete);
    EXPECT_FALSE(report.valid());
    EXPECT_EQ(report.issues, (std::vector<AttrIssue>{{1, 0, type},
                                                     {1, 1, missing},
                                                     {1, 2, nonfinite},
                                                     {1, 3, duplicate},
                                                     {1, 4, unknown},
                                                     {1, top, range}}));
    EXPECT_EQ(b[0].field, 4u);
    EXPECT_EQ(std::get<std::uint64_t>(b[1].values[0]), large - 1);
}

TEST(Attributes, PresenceIsIndependentOfLengthAndValue) {
    const Attributes fields({{1, "caption", text, true, 0, 1}, {2, "option", text}});
    const Value empty[]{""};
    const Assignment a[]{{1, {}}}, b[]{{1, empty}, {2, {}}};
    const auto report = fields.validate(std::array<AttrRow, 3>{AttrRow{}, a, b}, budget);
    EXPECT_EQ(report.issues, (std::vector<AttrIssue>{{0, 1, missing}, {2, 2, count}}));
}

TEST(Attributes, OrderedRowsAcceptBoundariesWithoutNumericCoercion) {
    const Attributes fields({{0, "locked", boolean, true, 1, 1, {}, {}, {false}},
                             {1, "offsets", i64, true, 2, 2, INT64_MIN, INT64_MAX},
                             {2, "source", u64, true, 1, 1, top, top},
                             {3, "weights", real, true, 2, 2, 0., 1.},
                             {4, "caption", text, true, 1, 1, {}, {}, {"", "other"}}});
    const Value off[]{false}, offsets[]{INT64_MIN, INT64_MAX}, source[]{top}, weights[]{0., 1.},
        caption[]{""}, zero[]{std::uint64_t{0}};
    const Assignment valid[]{{0, off}, {1, offsets}, {2, source}, {3, weights}, {4, caption}};
    EXPECT_TRUE(fields.validate(std::array<AttrRow, 1>{valid}, {1, 5, 7, 0, 0}).valid());
    const Assignment invalid[]{{0, zero}, {1, weights}, {2, off}, {3, offsets}, {4, source}};
    const auto report = fields.validate(std::array<AttrRow, 1>{invalid}, budget);
    EXPECT_EQ(report.issues,
              (std::vector<AttrIssue>{
                  {0, 0, type}, {0, 1, type}, {0, 2, type}, {0, 3, type}, {0, 4, type}}));
}

TEST(Attributes, ChoicesAndNumericAllowedSets) {
    const Attributes fields({{1, "colors", choice, true, 1, 2, {}, {}, {"red", "blue", "green"}},
                             {2, "code", u64, false, 1, 1, {}, {}, {large, top}}});
    const Value colors[]{"red", "blue"}, repeated[]{"red", "red"}, other[]{"gray"},
        many[]{"red", "blue", "green"}, numeric[]{large - 1}, code[]{large};
    const Assignment a[]{{1, colors}, {2, code}}, b[]{{1, repeated}}, c[]{{1, other}},
        d[]{{1, many}}, e[]{{1, colors}, {2, numeric}}, f[]{{1, code}};
    auto result = fields.validate(std::array<AttrRow, 6>{a, b, c, d, e, f}, budget);
    EXPECT_EQ(result.issues, (std::vector<AttrIssue>{{1, 1, repeated_choice},
                                                     {2, 1, disallowed},
                                                     {3, 1, count},
                                                     {4, 2, disallowed},
                                                     {5, 1, type}}));
}

TEST(Attributes, DiagnosticLimitNeverConvertsAnErrorIntoSuccess) {
    const Attributes fields({{2, "b", text, true}, {1, "a", boolean, true}});
    auto limits = budget;
    limits.issues = 0;
    EXPECT_TRUE(fields.validate({}, limits).valid());
    const std::array<AttrRow, 1> rows{};
    const auto none = fields.validate(rows, limits);
    EXPECT_FALSE(none.complete);
    EXPECT_FALSE(none.valid());
    EXPECT_TRUE(none.issues.empty());
    limits.issues = 1;
    const auto prefix = fields.validate(rows, limits);
    EXPECT_FALSE(prefix.complete);
    EXPECT_EQ(prefix.issues, (std::vector<AttrIssue>{{0, 1, missing}}));
    limits.issues = 2;
    const auto exact = fields.validate(rows, limits);
    EXPECT_TRUE(exact.complete);
    EXPECT_EQ(exact.issues.size(), 2u);
}

TEST(Attributes, InputLimitsIncludeUnknownAndDuplicateValues) {
    const Attributes fields({});
    const Value value[]{std::string("a\0b", 3)};
    const Assignment row[]{{top, value}, {top, value}};
    const std::array<AttrRow, 1> rows{row};
    const AttrBudget exact{1, 2, 2, 6, 1};
    EXPECT_EQ(fields.validate(rows, exact).issues, (std::vector<AttrIssue>{{0, top, duplicate}}));
    for (auto member : {&AttrBudget::rows, &AttrBudget::assignments, &AttrBudget::values,
                        &AttrBudget::text_bytes}) {
        auto limit = exact;
        --(limit.*member);
        EXPECT_THROW((void)fields.validate(rows, limit), std::length_error);
    }
    const auto max = std::numeric_limits<std::size_t>::max();
    EXPECT_TRUE(fields.validate(rows, {max, max, max, max, max}).complete);
    std::stop_source cancel;
    cancel.request_stop();
    EXPECT_THROW((void)fields.validate(rows, exact, cancel.get_token()), std::runtime_error);
    EXPECT_THROW((void)fields.validate({}, exact, cancel.get_token()), std::runtime_error);
}

TEST(Attributes, BatchedSparseRecordsAgreeWithIndependentFieldChecks) {
    const Attributes fields({{20, "quality", real, false, 1, 1, 0., 1.},
                             {1, "visible", boolean, true},
                             {7, "part", i64, true, 1, 1, std::int64_t{-3}, std::int64_t{3}}});
    constexpr std::size_t n = 32771;
    std::vector<std::array<Value, 3>> data(n);
    std::vector<std::array<Assignment, 3>> assigned(n);
    std::vector<AttrRow> rows(n);
    std::vector<AttrIssue> reference;
    for (std::size_t i = 0; i < n; ++i) {
        const auto part = static_cast<std::int64_t>(i % 11) - 5;
        const double quality =
            i % 17 == 0 ? std::numeric_limits<double>::infinity() : (i % 4) * 0.5;
        data[i] = {quality, part, i % 2 == 0};
        const std::span<const Value> v = data[i];
        assigned[i] = {Assignment{20, v.first(1)}, Assignment{7, v.subspan(1, 1)},
                       Assignment{1, v.last(1)}};
        rows[i] = std::span<const Assignment>(assigned[i]).first(i % 5 == 0 ? 2 : 3);
        if (i % 5 == 0) {
            reference.push_back({i, 1, missing});
        }
        if (part < -3 || part > 3) {
            reference.push_back({i, 7, range});
        }
        if (i % 17 == 0) {
            reference.push_back({i, 20, nonfinite});
        } else if (quality > 1.) {
            reference.push_back({i, 20, range});
        }
    }
    const auto report = fields.validate(rows, budget);
    EXPECT_TRUE(report.complete);
    EXPECT_EQ(report.issues, reference);
}

} // namespace

} // namespace didpix::ann

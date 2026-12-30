#include <didpix/data/select.hpp>
#include <gtest/gtest.h>

namespace didpix::data {

TEST(Select, OrderedSetAlgebraAndRevisionResolution) {
    Subject a{{{1, 1}, 2}}, b{{{1, 2}, 1}}, c{{{1, 3}, 3}};
    Subject xs[]{b, a, b}, ys[]{a, c};
    Selection x({1, 1}, Level::sample, xs), y({1, 1}, Level::sample, ys);
    auto u = x.combine(y, SetOp::unite);
    ASSERT_EQ(u.items().size(), 3u);
    EXPECT_EQ(u.items()[2], c);
    auto minus = x.combine(y, SetOp::subtract);
    EXPECT_EQ(minus.items()[0], b);
    Sample rows[]{{a.sample}, {{{1, 2}, 2}}};
    Snapshot s({{1, 2}}, rows);
    auto r = u.resolve(s);
    EXPECT_EQ(r[0].state, Resolution::changed);
    EXPECT_EQ(r[1].state, Resolution::unchanged);
    EXPECT_EQ(r[2].state, Resolution::removed);
    EXPECT_THROW((void)x.complement(s), std::invalid_argument);
}

TEST(Select, SameObjectAndUnknownUnderNegation) {
    Document docs[]{{{1, 1}, 3}};
    Label labels[]{{{1, {10, 1}}, 5}, {{1, {20, 1}}, 6}};
    Sample rows[]{
        {.ref = {{1, 1}, 0}, .documents = docs, .labels = labels, .labels_complete = true},
        {{{1, 2}, 0}}};
    Snapshot s({{1, 0}}, rows);
    std::vector<Term> terms{{Field::label, Op::equal, {Id{5}}},
                            {Field::label, Op::equal, {Id{6}}},
                            {Field::id, Op::both}};
    Filter any({2, 1}, Match::any_object, terms), separate({2, 2}, Match::sample, terms);
    EXPECT_TRUE(any.page(s, 1).items.empty());
    EXPECT_EQ(separate.page(s, 1).items.size(), 1u);
    Filter neg({3, 0}, Match::sample,
               {{Field::width, Op::range, {Id{2}, Id{9}}}, {Field::id, Op::negate}});
    EXPECT_EQ(neg.page(s, 2).unknown, 2u);
}

TEST(Select, CursorsPinQueryAndAdvanceOnNoMatches) {
    Sample rows[]{{{{1, 1}, 0}}, {{{1, 2}, 0}}};
    Snapshot s({{1, 1}}, rows);
    Filter f({2, 1}, Match::sample, {{Field::id, Op::equal, {Id{2}}}});
    auto p = f.page(s, 3, {}, {}, {.rows = 1});
    ASSERT_TRUE(p.next);
    EXPECT_TRUE(p.items.empty());
    auto q = f.page(s, 3, {}, p.next);
    ASSERT_EQ(q.items.size(), 1u);
    EXPECT_EQ(q.items[0].sample.key.id, 2u);
    p.next->query.revision++;
    EXPECT_THROW(f.page(s, 3, {}, p.next), std::invalid_argument);
}

TEST(Select, StableRankAndObjectFocus) {
    Subject a{{{1, 2}, 1}, Focus{1, {1, 2}}}, b{a.sample, Focus{1, {2, 2}}},
        c{{{1, 5}, 1}, Focus{1, {1, 2}}};
    Subject rows[]{c, b, a};
    Selection x({1, 3}, Level::object, rows);
    Cell cells[]{{a, 1.0}, {b, 1.0}};
    auto rank = x.ranked({{7, 0}, 0, {1, 3}, 4, cells}, true);
    EXPECT_EQ(rank.items()[0], a);
    EXPECT_EQ(rank.items()[2], c);
    auto flat = x.samples();
    EXPECT_EQ(flat.items().size(), 2u);
}

TEST(Select, IndexedTextOwnsStringsAndCombinesSortedKeysInLeftOrder) {
    Subject rows[]{{{{1, 1}, 1}}, {{{1, 2}, 1}}, {{{1, 3}, 1}}, {{{1, 4}, 1}}};
    std::string label = "test";
    Cell cells[]{{rows[0], std::string_view(label)},
                 {rows[1], {}},
                 {rows[2], std::string_view("train")},
                 {rows[3], std::string_view("train")}};
    Postings index({{1, 9}, 0, {1, 2}, 5, cells, true}, Level::sample);
    label[0] = 'X';
    auto a = index.equal(std::string_view("train"));
    auto b = index.range(std::string_view("a"), std::string_view("z"));
    EXPECT_EQ(index.missing(), 1u);
    EXPECT_TRUE(index.complete());
    ASSERT_EQ(a.items().size(), 2u);
    ASSERT_EQ(b.items().size(), 3u);
    auto u = a.combine(b, SetOp::unite);
    EXPECT_EQ(u.items().back(), rows[0]);
    auto intersect = b.combine(a, SetOp::intersect);
    EXPECT_EQ(intersect.items()[0], rows[2]);
    EXPECT_THROW((void)index.equal(Id{1}), std::invalid_argument);
}

TEST(Select, NeighborCorrectionDoesNotChangeTheSelectedObjectVersion) {
    Document d{{5, 2}, 1};
    Label labels[]{{{5, {1, 2}}, 4}, {{5, {2, 1}}, 5}};
    Sample sample{
        .ref = {{1, 8}, 2}, .documents = {&d, 1}, .labels = labels, .labels_complete = true};
    Snapshot s({{1, 8}}, {&sample, 1});
    Subject subjects[]{{{{1, 8}, 1}, Focus{5, {1, 1}}}, {{{1, 8}, 1}, Focus{5, {2, 1}}}};
    Selection queue({1, 7}, Level::object, subjects);
    auto items = queue.resolve(s);
    ASSERT_EQ(items.size(), 2u);
    EXPECT_EQ(items[0].state, Resolution::changed);
    EXPECT_EQ(items[1].state, Resolution::unchanged);
    EXPECT_EQ(items[1].current->sample.revision, 2u);
}

TEST(Select, ObjectCountsResetBetweenUnsortedEmptyAndIncompleteRows) {
    const Document docs[]{{{7, 1}, 3}};
    const Label labels[]{{{7, {2, 1}}, 5}, {{7, {1, 1}}, 6}, {{7, {2, 1}}, 7}};
    const Sample rows[]{
        {.ref = {{1, 1}, 0}, .documents = docs, .labels = labels, .labels_complete = true},
        {.ref = {{1, 2}, 0}, .labels_complete = true},
        {.ref = {{1, 3}, 0}, .documents = docs, .labels = labels}};
    const Snapshot s({{1, 1}}, rows);
    const Filter two({2, 1}, Match::sample, {{Field::count, Op::equal, {Id{2}}}});
    const auto page = two.page(s, 3);
    EXPECT_EQ(page.examined, 3u);
    EXPECT_EQ(page.unknown, 1u);
    ASSERT_EQ(page.items.size(), 1u);
    EXPECT_EQ(page.items.front().sample, rows[0].ref);
}

TEST(Select, ReorderedProjectionsAndLabelsStayBoundToTheSameObject) {
    Document doc{{7, 1}, 3};
    const Focus a{7, {1, 1}}, b{7, {2, 1}};
    const Label labels[]{{b, 5}, {a, 5}, {b, 8}, {a, 9}};
    const Sample row{
        .ref = {{1, 1}, 0}, .documents = {&doc, 1}, .labels = labels, .labels_complete = true};
    const Snapshot s({{1, 1}}, {&row, 1});
    const Cell first[]{{Subject{row.ref, a}, Id{4}}, {Subject{row.ref, b}, Id{6}}};
    const Cell second[]{{Subject{row.ref, a}, true}, {Subject{row.ref, b}, false}};
    const Column columns[]{{{8, 1}, 0, {1, 1}, 1, second}, {{9, 1}, 0, {1, 1}, 2, first}};
    std::vector<Term> expr{{Field::projected, Op::equal, {Id{4}}, 0, {9, 1}},
                           {Field::projected, Op::equal, {true}, 0, {8, 1}},
                           {Field::id, Op::both, {}},
                           {Field::count, Op::equal, {Id{2}}},
                           {Field::id, Op::both, {}},
                           {Field::label, Op::equal, {Id{9}}},
                           {Field::id, Op::both, {}}};
    const Filter selected({1, 1}, Match::any_object, expr);
    EXPECT_EQ(selected.page(s, 1, columns).items.size(), 1u);
    expr[5].args = {Id{8}};
    const Filter excluded({1, 1}, Match::any_object, expr);
    EXPECT_TRUE(excluded.page(s, 1, columns).items.empty());
    const Column duplicate[]{columns[0], columns[1], columns[1]};
    EXPECT_THROW((void)selected.page(s, 1, duplicate), std::invalid_argument);
    EXPECT_THROW((void)selected.page(s, 1, {columns, 1}), std::invalid_argument);
    EXPECT_EQ(labels[0].focus, b);
}

TEST(Select, ComplementMergesShuffledReferencesAndRejectsStaleOrAbsentMembers) {
    Sample rows[]{{{{1, 1}, 2}}, {{{1, 2}, 1}}, {{{1, 3}, 4}}, {{{1, 4}, 1}}};
    Snapshot s({{1, 7}}, rows);
    Subject subjects[]{{rows[3].ref}, {rows[0].ref}, {rows[2].ref}};
    Selection queue(s.version(), Level::sample, subjects);
    auto rest = queue.complement(s, {.bytes = sizeof(Subject) + 3 * sizeof(Ref), .output = 1});
    ASSERT_EQ(rest.items().size(), 1u);
    EXPECT_EQ(rest.items()[0].sample, rows[1].ref);
    auto again = rest.complement(s, {.bytes = 3 * sizeof(Subject)});
    ASSERT_EQ(again.items().size(), 3u);
    EXPECT_EQ(again.items()[0].sample, rows[0].ref);
    EXPECT_EQ(again.items()[2].sample, rows[3].ref);
    EXPECT_THROW((void)queue.complement(s, {.output = 0}), std::length_error);
    subjects[0].sample.revision++;
    EXPECT_THROW((void)Selection(s.version(), Level::sample, subjects).complement(s),
                 std::invalid_argument);
    subjects[0].sample.key.id = 5;
    EXPECT_THROW((void)Selection(s.version(), Level::sample, subjects).complement(s),
                 std::invalid_argument);
}

TEST(Select, ReorderedRankDoesNotRebuildTheSelectionAndResolutionKeepsRanks) {
    Sample rows[]{{{{1, 1}, 1}}, {{{1, 2}, 1}}, {{{1, 3}, 1}}};
    Snapshot s({{1, 7}}, rows);
    Subject subjects[]{{rows[0].ref}, {rows[1].ref}, {rows[2].ref}};
    Selection queue(s.version(), Level::sample, subjects);
    Cell cells[]{{subjects[0], 1.0}, {subjects[1], 3.0}, {subjects[2], 2.0}};
    Column scores{{7, 0}, 0, s.version(), 4, cells};
    auto rank = queue.ranked(scores, true,
                             {.bytes = 3 * (sizeof(std::pair<Value, Subject>) + sizeof(Subject))});
    auto results = rank.resolve(s, {.bytes = 3 * sizeof(Resolved)});
    ASSERT_EQ(results.size(), 3u);
    EXPECT_EQ(results[0].original, subjects[1]);
    EXPECT_EQ(results[1].original, subjects[2]);
    EXPECT_EQ(results[2].original, subjects[0]);
    EXPECT_THROW((void)queue.ranked(scores, true, {.output = 2}), std::length_error);
}

} // namespace didpix::data

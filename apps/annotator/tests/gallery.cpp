#include <didpix/apps/annotator/gallery.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::annotator {

TEST(Gallery, FilterAndSortWithoutTreatingUnknownAsZero) {
    data::Id classes[]{1, 2}, issues[]{8};
    Item input[]{{{}, classes, 9, issues}, {{}, classes, {}, issues}, {{}, classes, 3}};
    EXPECT_EQ(gallery(input, {.category = 2, .issue = 8, .min_area = 0}), (std::vector<size_t>{0}));
    EXPECT_EQ(gallery(input, {.order = Order::area}), (std::vector<size_t>{2, 0, 1}));
    EXPECT_THROW((void)gallery(input, {}, {.output = 2}), std::length_error);
}

TEST(Gallery, ReconcileMovedStaleAndMissingItems) {
    Item rows[2]{};
    rows[1].focus.target.document = 1;
    Bookmark mark{{1, 4}, rows[1].focus, 1};
    std::swap(rows[0], rows[1]);
    auto r = resume(mark, {1, 5}, rows);
    EXPECT_EQ(r.position, 0u);
    EXPECT_EQ(r.state, Resume::moved);
    rows[0].focus.target.object.version++;
    EXPECT_EQ(resume(mark, {1, 5}, rows).state, Resume::changed);
    EXPECT_EQ(resume(mark, {1, 5}, {rows + 1, 1}).state, Resume::missing);
}

TEST(Gallery, StableOrderingAcrossRepeatedKeysAndOutputBounds) {
    std::vector<Item> rows(4096);
    for (size_t i = 0; i < rows.size(); ++i) {
        rows[i].area = double(i % 4);
    }
    auto indices = gallery(rows, {.min_area = 2, .order = Order::area});
    ASSERT_EQ(indices.size(), 2048u);
    for (size_t i = 0; i < 1024; ++i) {
        EXPECT_EQ(indices[i], 4 * i + 2);
        EXPECT_EQ(indices[1024 + i], 4 * i + 3);
    }
    EXPECT_THROW((void)gallery(rows, {}, {.rows = 4095}), std::length_error);
}

TEST(Gallery, SortByClassOrIssueKeepsEmptyValuesLastAndTiesStable) {
    data::Id a[]{4}, b[]{2};
    Item rows[]{{{}, a, 1, b}, {{}, b, 2, a}, {}, {{}, b, 3, b}};
    EXPECT_EQ(gallery(rows, {.order = Order::category}), (std::vector<size_t>{1, 3, 0, 2}));
    EXPECT_EQ(gallery(rows, {.order = Order::issue}), (std::vector<size_t>{0, 3, 1, 2}));
    EXPECT_THROW((void)gallery(rows, {.min_area = 3, .max_area = 1}), std::invalid_argument);
    rows[1].area = -1;
    EXPECT_THROW((void)gallery(rows, {}), std::invalid_argument);
    Bookmark mark{{1, 1}, rows[0].focus, 0};
    EXPECT_THROW((void)resume(mark, {1, 2}, rows), std::invalid_argument);
    EXPECT_THROW((void)resume(mark, {2, 1}, rows), std::invalid_argument);
}
} // namespace didpix::apps::annotator

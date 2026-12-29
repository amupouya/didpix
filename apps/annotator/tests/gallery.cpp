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

} // namespace didpix::apps::annotator

#include <didpix/apps/evaluator/confusion.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::evaluator {

TEST(Confusion, NavigatePastPreviewAndPreserveAbstention) {
    data::Ref a{{1, 7}, 1}, b{{2, 7}, 2};
    Matrix m(Roster({}, eval::Split::test, {{b, 2, 3}, {a, 2, 3}}), Element::point,
             {{1, 11, 3, 0}, {0, 44, 3, 0}, {0, 12, 3, {}}, {0, 13, 3, 0, true}, {1, 45, 3, 3}}, 1);
    EXPECT_EQ(m.report().accuracy.value, .25);
    EXPECT_EQ(m.report().omitted, 2u);
    EXPECT_EQ(m.report().ignored, 1u);
    EXPECT_EQ(m.page({3, 0}, 1, 10), (std::vector<Location>{{b, 11}}));
    EXPECT_EQ(m.page({3, {}}, 0, 1).at(0).element, 12u);
    EXPECT_THROW((void)m.page({3, 0}, 3, 1), std::out_of_range);
}

TEST(Confusion, RejectDuplicateOrForeignElements) {
    Roster r({}, eval::Split::test, {{{{1, 7}, 1}, 1, 1}});
    EXPECT_THROW((void)Matrix(r, Element::voxel, {{0, 1, 1, 2}, {0, 1, 1, 1}}),
                 std::invalid_argument);
    EXPECT_THROW((void)Matrix(r, Element::sample, {{0, 1, 1, 2}, {0, 2, 1, 1}}),
                 std::invalid_argument);
    EXPECT_THROW((void)Matrix(r, Element::face, {{1, 1, 1, 2}}), std::out_of_range);
}

TEST(Confusion, PaginateLargeCellsAndRequireExplicitSampleAbsence) {
    Roster roster({}, eval::Split::test, {{{{2, 7}, 1}, 1, 1}});
    std::vector<eval::Observation> rows;
    for (unsigned i = 0; i < 4097; ++i) {
        rows.push_back({0, i, 0, i % 2});
    }
    Matrix matrix(roster, Element::pixel, std::move(rows), 0);
    EXPECT_EQ(matrix.page({0, 0}, 2048, 5).at(0).element, 4096u);
    EXPECT_EQ(matrix.report().omitted, 2048u);
    EXPECT_TRUE(matrix.page({1, 1}, 0, 10).empty());
    EXPECT_THROW((void)Matrix(roster, Element::sample, {}), std::invalid_argument);
    EXPECT_THROW((void)matrix.page({0, 0}, 0, 2, {.output = 1}), std::length_error);
}

} // namespace didpix::apps::evaluator

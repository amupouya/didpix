#include <didpix/predict/classify.hpp>
#include <gtest/gtest.h>

#include <array>

namespace didpix::predict {
TEST(Classify, TransposeRetainsSparseSourceIdsAndFiltersBackground) {
    Classes c(ann::Schema(1, {{7, "chair"}, {9, "table"}}), {{7, .5}, {9, .5}},
              Activation::probability);
    std::array f{0.f, .1f, .9f, .8f, .3f, .6f};
    std::array<uint64_t, 3> ids{42, 1, 91};
    Matrix m(f, 3, 2, true);
    auto out = classify(m, ids, c, 2);
    ASSERT_EQ(out.size(), 3u);
    EXPECT_EQ(out[0].id, 42u);
    EXPECT_EQ(out[0].score.label, 9u);
    EXPECT_EQ(out[1].id, 91u);
    EXPECT_EQ(out[1].score.label, 7u);
    EXPECT_EQ(out[2].id, 91u);
    EXPECT_THROW((void)classify(m, ids, c, 2, 2), std::length_error);
}

TEST(Classify, EmptyAndIncompleteMatrices) {
    Classes c(ann::Schema(1, {{7, "chair"}}), {{7}}, Activation::probability);
    EXPECT_TRUE(classify(Matrix({}, 0, 1), {}, c).empty());
    EXPECT_THROW((void)Matrix({}, SIZE_MAX, 2), std::invalid_argument);
    EXPECT_THROW((void)Matrix({}, 0, 1).at(0, 0), std::out_of_range);
}
} // namespace didpix::predict

#include <didpix/predict/segment.hpp>
#include <gtest/gtest.h>

#include <array>

namespace didpix::predict {
TEST(Segment, LogitsProduceMaximalRunsOnEachPlane) {
    std::array f{1.f, 0.f, -2.f, -1.f, 2.f, 3.f};
    auto r = segment(f, {3, 1, 2}, {Activation::sigmoid, .5});
    EXPECT_EQ(r, (mask::Runs({3, 1, 2}, {{0, 0, 0, 2}, {1, 0, 1, 3}})));
    EXPECT_THROW((void)segment(f, {3, 1, 2}, {Activation::sigmoid, .5, 1}), std::length_error);
}

TEST(Segment, PrototypeMixAndWindowRestoreExcludeCroppedPixels) {
    std::array p{1.f, 2.f, 3.f, 0.f};
    std::array weights{1.f, -1.f};
    auto r = instance(Matrix(p, 2, 2), weights, {2, 1}, {Activation::sigmoid, .5});
    pipe::Path path({1, 1}, {8, 1}, {{2, pipe::crop_map({8, 1}, {4, 1}, 2, 0)}});
    EXPECT_EQ(restore_mask(r, path, mask::rect(0, 0, 8, 1), 2),
              (mask::Runs({8, 1}, {{0, 0, 4, 6}})));
    EXPECT_THROW((void)instance(Matrix(p, 2, 2), {}, {2, 1}, {Activation::sigmoid, .5}),
                 std::invalid_argument);
}
} // namespace didpix::predict

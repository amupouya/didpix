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

TEST(Segment, IdentityWindowsClipSparseRunsInSourceSpace) {
    const mask::Runs input({12, 8}, {{0, 1, 1, 4}, {0, 1, 6, 12}, {0, 5, 0, 9}, {0, 7, 0, 10}});
    const pipe::Path path({1, 1}, {12, 8}, {});
    const auto window = mask::rect(3, 1, 8, 7);
    const mask::Runs expected({12, 8}, {{0, 1, 3, 4}, {0, 1, 6, 8}, {0, 5, 3, 8}});
    EXPECT_EQ(restore_mask(input, path, window, 3), expected);
    EXPECT_THROW((void)restore_mask(input, path, window, 2), std::length_error);
    std::stop_source stop;
    stop.request_stop();
    EXPECT_ANY_THROW((void)restore_mask(input, path, window, 3, stop.get_token()));
    EXPECT_TRUE(restore_mask(input, path, mask::rect(1, 1, 1, 7), 0, stop.get_token()) ==
                mask::Runs({12, 8}));
    EXPECT_ANY_THROW((void)restore_mask(input, path, mask::rect(13, 1, 13, 7), 0));
}

TEST(Segment, IdentityPathWithDifferentGridStillSamplesPixelCenters) {
    const mask::Runs input({2, 1}, {{0, 0, 1, 2}});
    const pipe::Path path({1, 1}, {8, 2}, {});
    EXPECT_EQ(restore_mask(input, path, mask::rect(0, 0, 8, 2), 2),
              mask::Runs({8, 2}, {{0, 0, 4, 8}, {0, 1, 4, 8}}));
}

} // namespace didpix::predict

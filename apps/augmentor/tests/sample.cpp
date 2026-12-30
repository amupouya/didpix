#include <didpix/apps/augmentor/sample.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::augmentor {

TEST(Sample, SkippedResizeAndZeroWeightsCannotAffectCrop) {
    Recipe r({1, 7}, {{1, {{Warp{pipe::Resize{}, 1, 1}}}, 0},
                      {2, {{Crop{100, 100}, 0}, {Crop{3, 2, pipe::Window{2, 3, 3, 2}}, 1}}}});
    Sample s(r, {{}, 6, 7, img::Format::gray}, {42});
    auto rows = s.record().choices();
    EXPECT_TRUE(rows[0].skipped);
    EXPECT_EQ(rows[0].draws.size(), 1u);
    EXPECT_EQ(std::get<uint64_t>(rows[1].draws[1].value), 1u);
    EXPECT_EQ(std::get<pipe::CropChoice>(rows[1].draws[2].value).window,
              (pipe::Window{2, 3, 3, 2}));
}

TEST(Sample, SharedSubjectsAndIndependentVariations) {
    Recipe r({3, 5}, {{9, {{Uniform{Parameter::saturation, .1, 2}}}}});
    auto value = [&](unsigned id, unsigned variation) {
        Sample s(r, {{{1, id}, 5}, 8, 8, img::Format::rgb}, {7, variation, 99});
        return std::get<double>(s.record().choices()[0].draws[2].value);
    };
    EXPECT_EQ(value(1, 4), value(2, 4));
    EXPECT_NE(value(1, 4), value(1, 5));
    EXPECT_GE(value(1, 4), .1);
    EXPECT_LT(value(1, 4), 2);
    EXPECT_THROW((void)Sample(r, {{}, 0, 1, img::Format::rgb}, {1}), std::invalid_argument);
}

} // namespace didpix::apps::augmentor

#include <didpix/predict/detect.hpp>
#include <gtest/gtest.h>

#include <array>

namespace didpix::predict {
TEST(Detect, FeatureMajorNormalizedCentersAndWeightedScores) {
    Classes c(ann::Schema(1, {{1, "one"}, {2, "two"}}), {{1, .25}, {2, .25}},
              Activation::probability);
    std::array f{.5f, 0.f, .5f, 0.f, .5f, 0.f, .25f, 0.f, .5f, 0.f, .5f, 0.f, 1.f, 0.f};
    Head h{Format::cxcywh, false, Activation::probability, geo::Size2{100, 80}, 2};
    auto out = detect(Matrix(f, 2, 7, true), h, c);
    ASSERT_EQ(out.size(), 2u);
    EXPECT_EQ(std::get<geo::XYXY>(out[0].box), (geo::XYXY{25, 30, 75, 50}));
    EXPECT_EQ(out[0].score.label, 2u);
    EXPECT_EQ(out[1].score.value, .25);
    EXPECT_THROW((void)detect(Matrix(f, 2, 7, true), h, c, 1), std::length_error);
}

TEST(Detect, RotatedFinalOutputChecksClassAndGeometry) {
    Classes c(ann::Schema(1, {{3, "three"}}), {{3}}, Activation::probability);
    std::array f{2.f, 3.f, 4.f, 2.f, .5f, .75f, 0.f};
    Matrix m(f, 1, 7);
    Head h{Format::rotated, true};
    auto out = detect(m, h, c);
    ASSERT_EQ(out.size(), 1u);
    EXPECT_EQ(std::get<geo::OBB>(out.front().box).angle, .5);
    f[6] = .5f;
    EXPECT_THROW((void)detect(m, h, c), std::invalid_argument);
    f[6] = 0;
    f[2] = -1;
    EXPECT_THROW((void)detect(m, h, c), std::invalid_argument);
}

TEST(Detect, FinalTransposedRowsCheckChannelsBeforeSkippingPadding) {
    Classes labels(ann::Schema(1, {{3, "object"}}), {{3, .5}}, Activation::probability);
    std::array values{0.f, 1.f, 0.f, 2.f, 0.f, 10.f, 0.f, 12.f, 0.f, .5f, 0.f, 0.f};
    const Matrix rows(values, 2, 6, true);
    const Head head{Format::xyxy, true};
    auto result = detect(rows, head, labels, 1);
    ASSERT_EQ(result.size(), 1u);
    EXPECT_EQ(result[0].row, 1u);
    EXPECT_EQ(std::get<geo::XYXY>(result[0].box), (geo::XYXY{1, 2, 10, 12}));
    EXPECT_THROW((void)detect(rows, head, labels, 0), std::length_error);
    values[10] = .25f;
    EXPECT_THROW((void)detect(rows, head, labels), std::invalid_argument);
    EXPECT_THROW((void)rows.at(2, 0), std::out_of_range);
    EXPECT_THROW((void)rows.at(0, 6), std::out_of_range);
}
} // namespace didpix::predict

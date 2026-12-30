#include <didpix/apps/playground/export.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::playground {

TEST(Export, PreserveChannelsOrderAndParameters) {
    Recipe r({1, 3}, {{5, Effect{pipe::Color{}, img::Format::gray}},
                      {6, Effect{pipe::Blur{5, .25}}},
                      {7, pipe::Packing{img::Axes::chw, {{0, 2, -1}}}}});
    Plan plan(r, {9, 6, img::Format::bgr});
    auto code = export_code(plan);
    ASSERT_TRUE(code.unsupported.empty());
    EXPECT_NE(code.python.find("image.shape != (6, 9, 3)"), std::string::npos);
    EXPECT_LT(code.python.find("COLOR_BGR2GRAY"),
              code.python.find("GaussianBlur(x, (5, 5), 0.25)"));
    EXPECT_NE(code.python.find("transpose(2, 0, 1)"), std::string::npos);
    EXPECT_THROW((void)export_code(plan, 16), std::length_error);
}

TEST(Export, ReportAllBlockersAndNeverEmitPartialCode) {
    Recipe r({}, {{9, Warp{pipe::Letterbox{}, 8, 8}},
                  {10, Effect{pipe::Color{}, img::Format::lab}},
                  {11, Warp{pipe::Letterbox{}, 4, 4}, false}});
    auto code = export_code(Plan(r, {6, 2, img::Format::rgb}));
    EXPECT_TRUE(code.python.empty());
    ASSERT_EQ(code.unsupported.size(), 2u);
    EXPECT_EQ(code.unsupported[0].stage, 9u);
    EXPECT_EQ(code.unsupported[1].stage, 10u);
}

TEST(Export, PhotometricAndBinaryEffectsKeepTheirOrderAndExactParameters) {
    Recipe r({1, 3}, {{1, Effect{pipe::Tone{{img::curve(.75)}}}},
                      {2, Effect{pipe::Saturation{.5}}},
                      {3, Effect{pipe::Color{}, img::Format::gray}},
                      {4, Effect{pipe::Sharpen{5, .5}}},
                      {5, Effect{pipe::Equalize{}}},
                      {6, Effect{pipe::Canny{20, 55}}},
                      {7, Effect{pipe::Morphology{img::Morph::close, 3, 3, img::Element::ellipse}}},
                      {8, Effect{pipe::Threshold{img::Threshold::otsu}}}});
    auto export_result = export_code(Plan(r, {32, 24, img::Format::bgr}));
    ASSERT_TRUE(export_result.unsupported.empty());
    size_t cursor = 0;
    for (auto marker :
         {"cv.LUT", "cv.transform", "COLOR_BGR2GRAY", "cv.addWeighted(x, 1.5, blurred, -0.5",
          "cv.equalizeHist", "cv.Canny(x, 20, 55", "MORPH_ELLIPSE", "MORPH_CLOSE", "THRESH_OTSU"}) {
        auto pos = export_result.python.find(marker, cursor);
        ASSERT_NE(pos, std::string::npos) << marker;
        cursor = pos + 1;
    }
}
} // namespace didpix::apps::playground

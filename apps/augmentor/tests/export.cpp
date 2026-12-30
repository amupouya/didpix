#include <didpix/apps/augmentor/export.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::augmentor {

TEST(Export, ExportActualChoicesAndExcludeSkippedSteps) {
    Source src{{}, 20, 10, img::Format::rgb};
    Recipe recipe({}, {{3, {{Crop{10, 7, pipe::Window{2, 1, 10, 7}}}}},
                       {4, {{Effect{pipe::Equalize{}}}}, 0},
                       {9, {{Warp{pipe::Reflect{true, false}, 10, 7}}}}});
    auto code = export_code(Replay(Sample(recipe, src, {19}), src));
    EXPECT_TRUE(code.unsupported.empty());
    EXPECT_NE(code.python.find("x_min=2, y_min=1, x_max=12, y_max=8"), std::string::npos);
    EXPECT_NE(code.python.find("A.HorizontalFlip(p=1)"), std::string::npos);
    EXPECT_EQ(code.python.find("Stage 4"), std::string::npos);
    EXPECT_NE(code.python.find("ids[int(i)]"), std::string::npos);
}

TEST(Export, NeverSupplyPartialPrograms) {
    Source src{{}, 20, 10, img::Format::gray};
    Recipe recipe({},
                  {{5, {{Warp{pipe::Letterbox{}, 8, 8}}}}, {7, {{Effect{pipe::Canny{10, 20}}}}}});
    Replay replay(Sample(recipe, src, {1}), src);
    auto code = export_code(replay);
    ASSERT_EQ(code.unsupported.size(), 2u);
    EXPECT_EQ(code.unsupported[1].stage, 7);
    EXPECT_TRUE(code.python.empty());
    EXPECT_THROW((void)export_code(replay, 1), std::length_error);
}

} // namespace didpix::apps::augmentor

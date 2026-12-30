#include <didpix/apps/probe/export.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::probe {

TEST(Export, GuardAmbiguityAndUnsupportedInputs) {
    Inference r;
    EXPECT_EQ(generate(r, Backend::opencv).blocker, Blocker::unknown);
    r.plausible = 2;
    EXPECT_TRUE(generate(r, Backend::torchvision).code.empty());
    r.plausible = 1;
    r.ranked.push_back({{Axes::chw, 11, 9, 3, 1},
                        tensor::DType::i8,
                        geometry({21, 17}, {11, 9}, Mode::stretch),
                        img::Sample::linear,
                        {{0, 1, 2}, {1, 1, 1}, {}, {}, 0}});
    EXPECT_EQ(generate(r, Backend::opencv).blocker, Blocker::signature);
    r.ranked.front().dtype = tensor::DType::f32;
    EXPECT_EQ(generate(r, Backend::torchvision).blocker, Blocker::sampling);
    EXPECT_NE(generate(r, Backend::opencv).code.find("INTER_LINEAR"), std::string::npos);
}

TEST(Export, FixedNearestCropEmitsBothBackends) {
    Inference r{{{{Axes::nchw, 9, 9, 3, 1},
                  tensor::DType::f32,
                  geometry({15, 9}, {9, 9}, Mode::center),
                  img::Sample::nearest,
                  {{2, 1, 0}, {1, 2, 3}, {}, {}, 0}}},
                1,
                Next::none};
    EXPECT_NE(generate(r, Backend::torchvision).code.find("F.crop(x, 0, 3, 9, 9)"),
              std::string::npos);
    EXPECT_NE(generate(r, Backend::opencv).code.find("INTER_NEAREST_EXACT"), std::string::npos);
}

} // namespace didpix::apps::probe

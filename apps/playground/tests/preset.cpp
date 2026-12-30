#include <didpix/apps/playground/preset.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::playground {

TEST(Preset, ParseIndependentExampleAndPreserveSettings) {
    auto r = load("DPPLAY 1 11 8 2\n19 0 effect -1 blur 5 1.25\n20 1 pack 1 1 0 0.5 -1\n");
    EXPECT_EQ(r.version(), (data::Version{11, 8}));
    EXPECT_FALSE(r.steps()[0].enabled);
    auto &p = std::get<pipe::Packing>(r.steps()[1].operation);
    EXPECT_EQ(p.axes, img::Axes::chw);
    EXPECT_EQ(p.channels[0].bias, -1);
    EXPECT_EQ(save(r), "DPPLAY 1 11 8 2\n19 0 effect -1 blur 5 1.25\n20 1 pack 1 1 0 0.5 -1\n");
}

TEST(Preset, RejectUnknownAndTruncatedInputs) {
    EXPECT_THROW((void)load("DPPLAY 2 0 0 0"), std::invalid_argument);
    EXPECT_THROW((void)load("DPPLAY 1 0 0 1 1 1 effect -1 blur 3"), std::invalid_argument);
    EXPECT_THROW((void)load("DPPLAY 1 0 0 0 trailing"), std::invalid_argument);
    EXPECT_THROW((void)load("DPPLAY 1 0 0 9000000"), std::length_error);
    EXPECT_THROW((void)load("DPPLAY 1 0 0 1 1 0 pack 1 5"), std::invalid_argument);
    EXPECT_THROW((void)save(Recipe({}), 0), std::length_error);
}

TEST(Preset, PreservePerspectiveAndLookupTables) {
    Recipe r({UINT64_MAX, 2},
             {{1, Warp{pipe::Project{geo::Map2({1, 0, 2, 0, 1, 3, .01, 0, 1})}, 10, 12}},
              {2, Effect{pipe::Tone{{img::curve(.8)}}}}});
    auto text = save(r);
    EXPECT_EQ(save(load(text)), text);
}

TEST(Preset, GeometryAndEffectsRetainExplicitWireSettings) {
    Recipe r({9, 2},
             {{1, Warp{pipe::Crop{8, 5}, 106, 110}},
              {2, Warp{pipe::Reflect{true, false}, 106, 110}},
              {3, Warp{pipe::Orient{6}, 110, 106}},
              {4, Warp{pipe::Resize{}, 85, 70}},
              {5, Warp{pipe::Pad{3, 2}, 92, 76}},
              {6, Warp{pipe::Letterbox{}, 100, 100}},
              {7, Effect{pipe::Saturation{.5}}},
              {8, Effect{pipe::Color{}, img::Format::gray}},
              {9, Effect{pipe::Sharpen{5, .5}}},
              {10, Effect{pipe::Equalize{}}},
              {11, Effect{pipe::Canny{20, 55}}},
              {12, Effect{pipe::Morphology{img::Morph::close, 3, 3, img::Element::ellipse}}},
              {13, Effect{pipe::Threshold{img::Threshold::otsu}}}});
    auto text = save(r);
    for (auto token :
         {"crop 8 5", "flip 1 0", "orient 6", "resize", "pad 3 2", "letterbox", "saturation 0.5",
          "color", "sharpen 5 0.5", "equalize", "canny 20 55", "morph", "threshold"}) {
        EXPECT_NE(text.find(token), std::string::npos) << token;
    }
    auto restored = load(text);
    EXPECT_EQ(restored.steps().size(), 13u);
    EXPECT_EQ(save(restored), text);
}
} // namespace didpix::apps::playground

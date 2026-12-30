#include <didpix/apps/playground/plan.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::playground {

TEST(Plan, ResolveDisabledStepsAndWorkspace) {
    Recipe r({1, 1}, {{9, Effect{pipe::Color{}, img::Format::gray}},
                      {7, Effect{pipe::Canny{3, 5}}, false},
                      {4, Effect{pipe::Blur{5}}},
                      {1, pipe::Packing{img::Axes::chw, {{0, .5f}}}}});
    Plan p(r, {8, 4, img::Format::rgb}, 160);
    EXPECT_EQ(p.bytes(), 160u);
    EXPECT_EQ(p.stages().size(), 3u);
    EXPECT_EQ(p.stages()[1].halo, 2u);
    EXPECT_EQ(p.output().layout().shape, (tensor::Shape{1, 4, 8}));
    EXPECT_THROW((void)Plan(r, p.source(), 159), std::length_error);
    EXPECT_THROW((void)Plan(r.move(1, 0), p.source()), std::invalid_argument);
    EXPECT_EQ(Plan(r, p.source(), 32, 7).bytes(), 32u);
}

TEST(Plan, ValidateDependenciesBeforeProcessing) {
    Spec rgb{20, 10, img::Format::rgb};
    auto check = [&](Operation op) { return Plan(Recipe({1, 1}, {{1, std::move(op)}}), rgb); };
    EXPECT_THROW((void)check(Effect{pipe::Canny{0, 3}}), std::invalid_argument);
    EXPECT_THROW((void)check(Warp{pipe::Crop{18, 1}, 3, 2}), std::invalid_argument);
    EXPECT_THROW((void)check(Effect{pipe::Blur{4}}), std::invalid_argument);
    EXPECT_THROW((void)check(Effect{pipe::Color{}}), std::invalid_argument);
    auto p = check(Effect{pipe::Morphology{img::Morph::open, 5, 3, img::Element::rect, 2}});
    EXPECT_EQ(p.stages()[0].halo, 8u);
}

} // namespace didpix::apps::playground

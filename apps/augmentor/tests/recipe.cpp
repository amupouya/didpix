#include <didpix/apps/augmentor/recipe.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::augmentor {

TEST(Recipe, PreserveOrderAndValidateEveryAlternative) {
    Stage s{7, {{Crop{4, 5}, 2}, {Uniform{Parameter::sigma, 0, 2}, 1}}, .5};
    Recipe r({1, 3}, {s, {2, {{Effect{pipe::Equalize{}}}}, 0}});
    EXPECT_EQ(r.stages().front().id, 7u);
    EXPECT_EQ(r.stages().back().probability, 0);
    EXPECT_THROW((void)Recipe({}, {s, s}), std::invalid_argument);
    s.options[0].weight = -1;
    EXPECT_THROW((void)Recipe({}, {s}), std::invalid_argument);
    s.probability = 0;
    s.options = {{Uniform{Parameter::sigma, 0, 1, 2}}};
    EXPECT_THROW((void)Recipe({}, {s}), std::invalid_argument);
}

TEST(Recipe, RejectImpossibleInputsBeforeDrawing) {
    Stage s{1, {{Crop{3, 5, pipe::Window{0, 0, 2, 6}}}}};
    EXPECT_THROW((void)Recipe({}, {s}), std::invalid_argument);
    s.options = {{Crop{2, 2}, 0}};
    EXPECT_THROW((void)Recipe({}, {s}), std::invalid_argument);
    s.options = {{Effect{pipe::Color{}}}};
    EXPECT_THROW((void)Recipe({}, {s}), std::invalid_argument);
    EXPECT_THROW((void)Recipe({}, {s}, 0), std::length_error);
}

} // namespace didpix::apps::augmentor

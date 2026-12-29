#include <didpix/predict/prompt.hpp>
#include <gtest/gtest.h>

namespace didpix::predict {
TEST(Prompt, ClickPolarityAndBoxFollowCrop) {
    pipe::Path path({9, 2}, {10, 10}, {{1, pipe::crop_map({10, 10}, {6, 5}, 2, 3)}});
    Prompt p{{{{3, 4}, false}, {{5, 4}, true}}, geo::XYXY{2, 3, 8, 8}, "cat"};
    Supports caps{true, true, true};
    auto g = guide(p, path, caps);
    EXPECT_FALSE(g.clicks.at(0).positive);
    EXPECT_EQ(g.clicks[0].point, (geo::Point2{1, 1}));
    EXPECT_EQ(g.box, (geo::XYXY{0, 0, 6, 5}));
    EXPECT_THROW((void)guide(p, path, {}), std::invalid_argument);
    p.clicks.front().point = {1, 1};
    EXPECT_THROW((void)guide(p, path, caps), std::invalid_argument);
}

TEST(Prompt, ReuseRequiresAllThreeKeysAndFailedReplacementPreservesValue) {
    Embedding e(8);
    Key k{{2, 1}, "encoder", "prep"};
    auto t = std::make_shared<tensor::Tensor>(tensor::DType::f32, tensor::Shape{2}, 8);
    e.replace(k, t);
    EXPECT_EQ(e.lookup(k), t);
    EXPECT_FALSE(e.lookup({{2, 2}, "encoder", "prep"}));
    EXPECT_FALSE(e.lookup({{2, 1}, "encoder", "other"}));
    EXPECT_THROW(
        e.replace(k, std::make_shared<tensor::Tensor>(tensor::DType::f32, tensor::Shape{3}, 12)),
        std::length_error);
    EXPECT_EQ(e.lookup(k), t);
}
} // namespace didpix::predict

#include <didpix/apps/inspector/ports.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::inspector {

TEST(Ports, SharedSymbolBoundsAcrossDirections) {
    using D = model::Dim;
    model::Signature s({{"cloud", tensor::DType::f32, std::vector<D>{{1, 10, "P"}, D::fixed(3)}}},
                       {{"label", tensor::DType::u8, std::vector<D>{{2, 8, "P"}}}});
    auto x = ports(s, {{"P", 5}});
    EXPECT_EQ(x.bounds.at("P").min, 2u);
    EXPECT_EQ(x.bounds.at("P").max, 8u);
    EXPECT_EQ(x.inputs[0].bytes, 60);
    EXPECT_EQ(x.outputs[0].bytes, 5);
    EXPECT_TRUE(x.outputs[0].dynamic);
    EXPECT_THROW((void)ports(s, {{"P", 9}}), std::invalid_argument);
    EXPECT_THROW((void)ports(s, {{"Q", 1}}), std::invalid_argument);
}

TEST(Ports, ScalarUnknownAndEmptyAreDifferent) {
    model::Signature s(
        {{"scalar", tensor::DType::i32, std::vector<model::Dim>{}}, {"unknown", {}, {}}},
        {{"empty", tensor::DType::f32, std::vector{model::Dim::fixed(0)}}});
    auto x = ports(s);
    EXPECT_EQ(x.inputs[0].bytes, 4);
    EXPECT_FALSE(x.inputs[1].shape);
    EXPECT_EQ(x.outputs[0].bytes, 0);
}

} // namespace didpix::apps::inspector

#include <didpix/predict/contract.hpp>
#include <gtest/gtest.h>

#include <array>

namespace didpix::predict {
TEST(Contract, RequiresBothSidesAndRejectsConflictingLayouts) {
    using namespace model;
    Port x{"x", tensor::DType::f32, std::vector<Dim>(2), "NC"};
    Port y = x;
    y.name = "y";
    Signature s({x}, {y});
    std::array in{Meaning{"x", "features", "NC"}}, out{Meaning{"y", "scores", "NC"}};
    EXPECT_EQ(describe(s, in, out).outputs.at("y"), "scores");
    EXPECT_THROW((void)describe(s, in, {}), std::invalid_argument);
    out[0].axes = "CN";
    EXPECT_THROW((void)describe(s, in, out), std::invalid_argument);
}

TEST(Contract, DequantizesSeparateChannelsAndChecksCapacity) {
    std::array<uint8_t, 4> codes{1, 2, 3, 4};
    tensor::View src(std::as_bytes(std::span(codes)), tensor::DType::u8, tensor::Layout({2, 2}));
    std::array<double, 2> scale{.5, 2};
    std::array<float, 4> dst{};
    unpack(src, dst, tensor::Quant{scale, {}, 1});
    EXPECT_EQ(dst, (std::array<float, 4>{.5, 4, 1.5, 8}));
    EXPECT_THROW(unpack(src, {}), std::invalid_argument);
}

TEST(Contract, ResolveReorderedPortsWithinEachNamespaceOnly) {
    using namespace model;
    Port a{"a", tensor::DType::f32, std::vector<Dim>(2), "NC"};
    Port b{"b", tensor::DType::f32, std::vector<Dim>(1), "C"};
    Port c = b;
    c.name = "c";
    Signature s({a, b}, {c, a});
    std::array in{Meaning{"b", "blue", "C"}, Meaning{"a", "alpha", "NC"}};
    std::array out{Meaning{"a", "score", "NC"}, Meaning{"c", "red", "C"}};
    auto result = describe(s, in, out);
    EXPECT_EQ(result.inputs.at("a"), "alpha");
    EXPECT_EQ(result.outputs.at("a"), "score");
    out[1].name = "b";
    EXPECT_THROW((void)describe(s, in, out), std::invalid_argument);
    in[0].name = "c";
    EXPECT_THROW((void)describe(s, in, out), std::invalid_argument);
}

} // namespace didpix::predict

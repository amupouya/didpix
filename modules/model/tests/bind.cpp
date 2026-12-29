#include <didpix/model/bind.hpp>
#include <gtest/gtest.h>

namespace didpix::model {
namespace {
using tensor::DType;
const std::vector<Dim> dims{{1, 32, "batch"}, Dim::fixed(2)};
const Signature sig({{"a", DType::f32, dims}, {"b", DType::f32, dims}},
                    {{"x", DType::f32, dims}, {"y", DType::f32, dims}});
} // namespace

TEST(Bind, ReorderViewsAndPlanOnlyRequestedStorage) {
    tensor::Tensor a(DType::f32, {3, 2}, 24), b(DType::f32, {3, 2}, 24), y(DType::f32, {3, 2}, 24);
    std::array inputs{Input{"b", b.read()}, Input{"a", a.read()}};
    std::array outputs{Output{"y", {}, y.write()}, Output{"x"}};
    const auto result = prepare(sig, inputs, outputs);
    EXPECT_EQ(result.inputs.front().flat().data(), a.read().flat().data());
    EXPECT_EQ(result.outputs[0].index, 1u);
    EXPECT_EQ(result.outputs[1].shape, (tensor::Shape{3, 2}));
    EXPECT_EQ(result.owned_bytes, 24u);
    EXPECT_EQ(result.input_bytes, 48u);
    EXPECT_THROW((void)prepare(sig, inputs, outputs, {.outputs = 47}), std::length_error);
    EXPECT_THROW((void)prepare(sig, inputs, outputs, {.inputs = 47}), std::length_error);
}

TEST(Bind, NestedReadsAndOverlappingWriters) {
    tensor::Tensor a(DType::f32, {1, 2}, 8), b(DType::f32, {1, 2}, 8);
    std::array inputs{Input{"a", a.read()}, Input{"b", a.read()}};
    EXPECT_NO_THROW((void)prepare(sig, inputs));
    std::array outputs{Output{"x", {}, b.write()}, Output{"y", {}, b.write()}};
    EXPECT_THROW((void)prepare(sig, inputs, outputs), std::invalid_argument);
    outputs[1].storage = a.write();
    EXPECT_THROW((void)prepare(sig, inputs, outputs), std::invalid_argument);
    inputs[1].name = "a";
    EXPECT_THROW((void)prepare(sig, inputs), std::invalid_argument);
}

TEST(Bind, RejectImplicitPackingAndUnresolvedDimensions) {
    const Signature s({{"a", DType::f32, dims}}, {{"q", DType::i64, std::vector<Dim>{{}}}});
    tensor::Tensor a(DType::f32, {2, 3}, 24);
    const std::array strided{Input{"a", a.read().rebind(tensor::Layout({2, 2}, {3, 1}))}};
    EXPECT_THROW((void)prepare(s, strided), std::invalid_argument);
    const std::array inputs{Input{"a", a.read().rebind(tensor::Layout({2, 2}))}};
    EXPECT_THROW((void)prepare(s, inputs), std::invalid_argument);
    EXPECT_EQ(prepare(s, inputs, std::array{Output{"q", tensor::Shape{4}}}).owned_bytes, 32u);
}
} // namespace didpix::model

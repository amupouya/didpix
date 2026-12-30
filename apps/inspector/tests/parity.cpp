#include <didpix/apps/inspector/parity.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::inspector {

TEST(Parity, EarliestMeasuredMismatchUsesStageSpecificTolerance) {
    std::array<float, 2> x{1, 2}, y{1, 2.01f};
    auto view = [](auto &v) {
        return tensor::View(std::as_bytes(std::span(v)), tensor::DType::f32, tensor::Layout({2}));
    };
    model::Input ref[]{{"x", view(x)}}, actual[]{{"x", view(y)}};
    auto p = parity({actual, actual}, {ref, ref}, {.inputs = {.absolute = .02}});
    EXPECT_EQ(p.first, Stage::output);
    EXPECT_FALSE(p.incomplete);
    EXPECT_EQ(p.rows[1].values->first, 1u);
    EXPECT_EQ(parity({actual, actual}, {ref, ref}).first, Stage::input);
    EXPECT_TRUE(parity({actual, actual}, {ref, ref}, {{.02}, {.02}}).passed());
}

TEST(Parity, MissingNamesAndDuplicatePortsCannotPass) {
    std::array<std::byte, 2> data{};
    tensor::View v(data, tensor::DType::u8, tensor::Layout({2}));
    model::Input x[]{{"a", v}}, y[]{{"b", v}}, repeat[]{{"a", v}, {"a", v}};
    auto p = parity({x, x}, {y, x});
    EXPECT_TRUE(p.incomplete);
    EXPECT_FALSE(p.passed());
    EXPECT_FALSE(p.first);
    EXPECT_THROW((void)parity({repeat, x}, {x, x}), std::invalid_argument);
    EXPECT_THROW((void)parity({x, x}, {x, x}, {}, {.outputs = 3}), std::length_error);
    EXPECT_FALSE(parity({}, {}).passed());
}

TEST(Parity, DtypeChangeCanBeJudgedSeparatelyFromValues) {
    std::array data{std::byte{1}};
    model::Input a[]{{"a", {data, tensor::DType::u8, tensor::Layout({1})}}};
    model::Input b[]{{"a", {data, tensor::DType::i8, tensor::Layout({1})}}};
    auto p = parity({a, a}, {a, b}, {.require_dtype = false});
    EXPECT_TRUE(p.passed());
    EXPECT_TRUE(p.rows[1].dtype);
    EXPECT_EQ(parity({a, a}, {a, b}).first, Stage::output);
}

} // namespace didpix::apps::inspector

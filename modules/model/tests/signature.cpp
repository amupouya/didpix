#include <didpix/model/signature.hpp>
#include <gtest/gtest.h>

namespace didpix::model {
namespace {
using tensor::DType;
const Port points{"xyz",
                  DType::f32,
                  std::vector<Dim>{{0, 1000, "P"}, Dim::fixed(3)},
                  "PC",
                  "m",
                  {"x", "y", "z"},
                  {"left", "right"},
                  "rig"};
const Port output{"scores", DType::f32, std::vector<Dim>{{0, 1000, "P"}}};
} // namespace

TEST(Signature, SharedPointCountAndExplicitFrame) {
    Signature signature({points}, {output});
    EXPECT_EQ(signature.inputs()[signature.input("xyz")].frame, "rig");
    EXPECT_THROW((void)signature.output("xyz"), std::out_of_range);
    Symbols symbols;
    EXPECT_FALSE(resolve(output, symbols));
    match(points, DType::f32, {23, 3}, symbols);
    EXPECT_EQ(resolve(output, symbols), tensor::Shape{23});
    EXPECT_THROW(match(output, DType::f32, {24}, symbols), std::invalid_argument);
    EXPECT_THROW(match(points, DType::f32, {1001, 3}, symbols), std::invalid_argument);
}

TEST(Signature, UnknownRankIsDifferentFromScalarAndZero) {
    Port scalar{"s", DType::i64, std::vector<Dim>{}};
    Symbols axes;
    EXPECT_EQ(resolve(scalar, axes), tensor::Shape{});
    EXPECT_THROW(match(scalar, DType::i64, {1}, axes), std::invalid_argument);
    scalar.shape.reset();
    EXPECT_FALSE(resolve(scalar, axes));
    match(points, DType::f32, {0, 3}, axes);
    EXPECT_EQ(resolve(output, axes), tensor::Shape{0});
    EXPECT_THROW(match(points, DType::u8, {0, 3}, axes), std::invalid_argument);
}

TEST(Signature, RejectAmbiguousOrImpossibleInterfaces) {
    EXPECT_THROW((void)Signature({points, points}, {output}), std::invalid_argument);
    auto invalid = output;
    invalid.shape->front().min = 1001;
    invalid.shape->front().max = 2000;
    EXPECT_THROW((void)Signature({points}, {invalid}), std::invalid_argument);
    auto bad = points;
    bad.sensors = {"left", "left"};
    EXPECT_THROW((void)Signature({bad}, {output}), std::invalid_argument);
    Symbols axes;
    EXPECT_THROW(match(Port{"x", DType::f64, {}}, DType::f64, {SIZE_MAX, 3}, axes), std::exception);
}

TEST(Signature, IntersectionsAreOwnedAndLookupsSurviveCopy) {
    auto narrowed = output;
    narrowed.shape->front().min = 1000;
    narrowed.shape->front().max = 4000;
    Signature s({points}, {narrowed});
    auto copy = s;
    EXPECT_EQ(copy.bounds().size(), 1u);
    EXPECT_EQ(copy.bounds().at("P"), (Dim{1000, 1000, "P"}));
    EXPECT_EQ(copy.find_input("xyz"), &copy.inputs().front());
    EXPECT_EQ(copy.find_input("missing"), nullptr);
    EXPECT_NE(copy.find_input("xyz"), s.find_input("xyz"));
}
} // namespace didpix::model

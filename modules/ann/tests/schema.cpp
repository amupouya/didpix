#include <didpix/ann/schema.hpp>
#include <gtest/gtest.h>
#include <stdexcept>

namespace didpix::ann {

TEST(Schema, ExactNamesFieldsAndHierarchySurviveSourceDestruction) {
    auto copy = [] {
        Class car{
            UINT64_MAX, "car", {"auto", "vehicle.car"}, 0, std::array<std::uint8_t, 3>{0, 255, 1}};
        car.attributes = Attributes({{2, "doors", FieldType::u64, true}});
        car.required_parts = {10};
        const Schema original(9, {car, {0, "vehicle"}, {10, "wheel"}}, {1, 2});
        return Schema(original);
    }();
    ASSERT_NE(copy.resolve("auto"), nullptr);
    EXPECT_EQ(copy.resolve("vehicle.car"), copy.find(UINT64_MAX));
    EXPECT_EQ(copy.resolve("Car"), nullptr);
    EXPECT_EQ(copy.resolve("car")->rgb->at(1), 255);
    EXPECT_TRUE(copy.resolve("auto")->attributes.find(2)->required);
    EXPECT_TRUE(copy.is_a(UINT64_MAX, 0));
    EXPECT_TRUE(copy.is_a(10, 10));
    EXPECT_FALSE(copy.is_a(10, 0));
    EXPECT_THROW((void)copy.is_a(3, 0), std::out_of_range);
    EXPECT_EQ(copy.check(std::array<ClassId, 2>{10, 0}), LabelError::none);
    EXPECT_EQ(copy.check(std::array<ClassId, 2>{0, 0}), LabelError::duplicate);
    EXPECT_EQ(copy.check(std::array<ClassId, 1>{1}), LabelError::unknown);
    EXPECT_EQ(copy.check({}), LabelError::count);
}

TEST(Schema, RejectsCollisionsOrMissingAndCyclicLinks) {
    EXPECT_THROW(Schema(1, {{2, "a"}, {2, "b"}}), std::invalid_argument);
    EXPECT_THROW(Schema(1, {{2, "a", {"b"}}, {3, "b"}}), std::invalid_argument);
    EXPECT_THROW(Schema(1, {{2, "a", {""}}}), std::invalid_argument);
    EXPECT_THROW(Schema(1, {{2, "a", {}, 8}}), std::invalid_argument);
    EXPECT_THROW(Schema(1, {{2, "a", {}, 3}, {3, "b", {}, 2}}), std::invalid_argument);
    EXPECT_THROW(Schema(1, {{2, "a"}}, {2, 1}), std::invalid_argument);
    EXPECT_THROW(Schema(1, {{2, "a"}}, {1, 2}), std::invalid_argument);
    Class a{1, "a"}, b{2, "b"};
    a.required_parts = {2};
    EXPECT_THROW(Schema(1, {a}), std::invalid_argument);
    b.required_parts = {1};
    EXPECT_THROW(Schema(1, {a, b}), std::invalid_argument);
    b.required_parts.clear();
    a.required_parts = {2, 2};
    EXPECT_THROW(Schema(1, {a, b}), std::invalid_argument);
}

TEST(Schema, IndependentDeepForestAndCancellation) {
    std::vector<Class> classes;
    constexpr ClassId n = 16384;
    classes.reserve(n);
    for (ClassId i = 0; i < n; ++i) {
        Class c{i, std::to_string(i)};
        if (i > 1) {
            c.parent = i - 2;
        }
        classes.push_back(std::move(c));
    }
    Schema s(1, std::move(classes));
    for (ClassId i = 0; i < n; i += 31) {
        EXPECT_EQ(s.is_a(i, 0), i % 2 == 0);
        EXPECT_EQ(s.is_a(i, 101), i >= 101 && i % 2 == 1);
    }
    std::stop_source stop;
    stop.request_stop();
    EXPECT_THROW(Schema(1, {}, {0, 0}, stop.get_token()), std::runtime_error);
}

TEST(Schema, SkeletonFlipUsesSourceOrderAndReciprocalPairs) {
    const Skeleton s({{9, "left", 0, true}, {5, "nose"}, {0, "right", 9, true}}, {{9, 5}, {0, 5}});
    EXPECT_EQ(s.index(0), 2u);
    EXPECT_FALSE(s.index(8));
    EXPECT_EQ(s.flip()[0], 2u);
    EXPECT_EQ(s.flip()[1], 1u);
    EXPECT_EQ(s.flip()[2], 0u);
    EXPECT_TRUE(s.points()[2].required);
    EXPECT_THROW(Skeleton({{1, "a", 2}, {2, "b"}}), std::invalid_argument);
    EXPECT_THROW(Skeleton({{1, "a", 3}}), std::invalid_argument);
    EXPECT_THROW(Skeleton({{1, "a"}, {1, "b"}}), std::invalid_argument);
    EXPECT_THROW(Skeleton({{1, "a"}, {2, "a"}}), std::invalid_argument);
    EXPECT_THROW(Skeleton({{1, "a"}}, {{1, 2}}), std::invalid_argument);
    EXPECT_THROW(Skeleton({{1, "a"}}, {{1, 1}}), std::invalid_argument);
    EXPECT_THROW(Skeleton({{1, "a"}, {2, "b"}}, {{1, 2}, {2, 1}}), std::invalid_argument);
}

} // namespace didpix::ann

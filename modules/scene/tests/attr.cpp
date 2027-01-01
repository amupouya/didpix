#include <didpix/scene/attr.hpp>
#include <gtest/gtest.h>
#include <array>

namespace didpix::scene {

TEST(Attr, UnknownStridedFieldsAndStableIDs) {
    using tensor::DType;
    unsigned char data[]{1, 2, 99, 3, 4, 99, 5, 6};
    auto storage = std::as_bytes(std::span(data));
    Attributes attrs({8, 9, 10}, 3,
                     {{"custom", {storage, DType::u8, tensor::Layout({3, 2}, {3, -1}, 1)}}},
                     {7, 11, 45});
    EXPECT_EQ(attrs.ref(2), (Ref{{8, 9, 10}, 45}));
    tensor::Tensor output(DType::u8, {3, 2}, 6);
    attrs.gather("custom", std::array<std::size_t, 3>{2, 0, 2}, output.write());
    unsigned char expected[]{6, 5, 2, 1, 6, 5};
    for (int i = 0; i < 6; ++i) {
        EXPECT_EQ(output.read().flat()[i], std::byte(expected[i]));
    }
    EXPECT_THROW(attrs.gather("custom", std::array<std::size_t, 3>{0, 3, 1}, output.write()),
                 std::out_of_range);
    EXPECT_THROW((void)attrs.field("absent"), std::out_of_range);
}

TEST(Attr, ExactLargeClassAndIntensity) {
    using tensor::DType;
    constexpr Id id = Id{1} << 61;
    Id values[]{id, id + 1, id + 1};
    float intensities[]{.25f, .75f, .5f};
    Attributes attrs(
        {1, 3, 4}, 3,
        {{"instance", {std::as_bytes(std::span(values)), DType::u64, tensor::Layout({3})}},
         {"intensity",
          {std::as_bytes(std::span(intensities)), DType::f32, tensor::Layout({3}, {-1}, 2)}}});
    std::array<std::uint8_t, 3> flags{};
    attrs.where(std::array{Condition{"instance", id + 1}, Condition{"intensity", Band{.5, 1}}},
                flags);
    EXPECT_EQ(flags, (std::array<std::uint8_t, 3>{0, 1, 0}));
    EXPECT_THROW(attrs.where(std::array{Condition{"intensity", Id{1}}}, flags),
                 std::invalid_argument);
}

TEST(Attr, RejectMalformedColumnsAndAliasing) {
    std::array<std::byte, 4> data{};
    Field col{"x", {data, tensor::DType::u8, tensor::Layout({4})}};
    EXPECT_THROW(Attributes({}, 4, {col, col}), std::invalid_argument);
    EXPECT_THROW(Attributes({}, 2, {col}), std::invalid_argument);
    EXPECT_THROW(Attributes({}, 2, {}, {1, 1}), std::invalid_argument);
    Attributes attrs({}, 4, {col});
    tensor::Writable dest(data, tensor::DType::u8, tensor::Layout({1}));
    EXPECT_THROW(attrs.gather("x", std::array<std::size_t, 1>{1}, dest), std::invalid_argument);
}

TEST(Attr, FirstPredicateInitializesAndLaterPredicatesSkipRejectedRows) {
    std::int16_t ids[]{-1, 4, 4, 7};
    std::uint8_t flags[]{9, 0, 1, 9};
    Attributes a(
        {}, 4,
        {{"id", {std::as_bytes(std::span(ids)), tensor::DType::i16, tensor::Layout({4})}},
         {"ok", {std::as_bytes(std::span(flags)), tensor::DType::boolean, tensor::Layout({4})}}});
    std::array<std::uint8_t, 4> selected{};
    a.where(std::array{Condition{"id", Id{4}}, Condition{"ok", Id{1}}}, selected);
    EXPECT_EQ(selected, (std::array<std::uint8_t, 4>{0, 0, 1, 0}));
    a.where({}, selected);
    EXPECT_EQ(selected, (std::array<std::uint8_t, 4>{1, 1, 1, 1}));
    EXPECT_THROW(a.where(std::array{Condition{"ok", Id{1}}}, selected), std::invalid_argument);
}
} // namespace didpix::scene

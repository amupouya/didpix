#include <didpix/tensor/view.hpp>
#include <gtest/gtest.h>
#include <array>

namespace {

using namespace didpix::tensor;

template <class T>
concept CanBorrowTemporary = requires(T v) { std::move(v).read(); };

static_assert(!CanBorrowTemporary<Tensor>);

TEST(View, PitchedRowsFuseOnlyAcrossSharedDenseAxes) {
    constexpr size_t width = 3840 * 3;
    std::vector<std::byte> bytes(4 * (width + 64));
    const Shape shape{4, 3840, 1, 3};
    View a(bytes, DType::u8, Layout(shape, {width + 64, 3, -9, 1}));
    View b(bytes, DType::u8, Layout(shape, {width + 16, 3, 0, 1}));
    size_t rows = 0;
    blocks(a, b, [&](Block block) {
        ASSERT_EQ(block.count, width);
        EXPECT_EQ(block.first, rows * width);
        EXPECT_EQ(block.a, rows * (width + 64));
        EXPECT_EQ(block.b, rows * (width + 16));
        ++rows;
    });
    EXPECT_EQ(rows, 4u);
}

TEST(View, ReverseAndBroadcastCanShareASpanButNotCrossPadding) {
    std::array<std::byte, 20> data{};
    View a(data, DType::u8, Layout({2, 2, 3}, {10, -3, -1}, 5));
    View b(data, DType::u8, Layout({2, 2, 3}, {1, 0, 0}));
    size_t seen = 0;
    blocks(a, b, [&](Block v) {
        EXPECT_EQ(v.count, 6u);
        EXPECT_EQ(v.da, -1);
        EXPECT_EQ(v.db, 0);
        EXPECT_EQ(v.a, 5 + seen * 10);
        EXPECT_EQ(v.b, seen++);
    });
    EXPECT_EQ(seen, 2u);
}

TEST(View, DestinationGapsSplitLongInnerRunsWithoutCrossingPlanes) {
    constexpr size_t row = 6000 * 3;
    std::vector<std::byte> data(2 * (row + 8));
    View a(data, DType::u8, Layout({2, 6000, 3}));
    View b(data, DType::u8, Layout({2, 6000, 3}, {row + 8, 3, 1}));
    size_t calls = 0, seen = 0;
    blocks(a, b, [&](Block v) {
        EXPECT_EQ(v.count, calls % 2 == 0 ? 16384u : row - 16384);
        EXPECT_EQ(v.a, seen);
        EXPECT_EQ(v.b, seen + (seen / row) * 8);
        seen += v.count;
        ++calls;
    });
    EXPECT_EQ(calls, 4u);
    EXPECT_EQ(seen, row * 2);
}

TEST(View, OwnerCapacityAndAddress) {
    Tensor owner(DType::f32, {3, 4}, 48);
    auto view = owner.write();
    view.at(Shape{1, 2})[2] = std::byte{23};
    EXPECT_EQ(owner.read().flat()[26], std::byte{23});
    EXPECT_EQ(view.read().flat().data(), owner.read().flat().data());
    auto clone = owner;
    EXPECT_NE(clone.read().storage().data(), owner.read().storage().data());
    EXPECT_THROW((void)Tensor(DType::f32, {3, 4}, 47), std::length_error);
    Tensor scalar(DType::u8, {}, 1);
    EXPECT_EQ(scalar.write().flat().size(), 1u);
}

TEST(View, NegativeStrideBroadcastAndBadOutput) {
    std::array<std::byte, 26> data{};
    Writable out(data, DType::u16, Layout({2, 3}, {7, -2}, 5));
    EXPECT_EQ(out.footprint().data(), data.data() + 2);
    EXPECT_EQ(out.footprint().size(), 24u);
    EXPECT_EQ(out.at(Shape{1, 2}).data(), data.data() + 16);
    EXPECT_THROW((void)out.flat(), std::invalid_argument);
    EXPECT_THROW((void)out.rebind(Layout({2, 3}, {0, 1})), std::invalid_argument);
    EXPECT_THROW((void)out.rebind(Layout({2, 3}, {7, -2}, 3)), std::length_error);
    auto input = out.read().rebind(Layout({20, 3}, {0, 1}));
    EXPECT_EQ(input.footprint().size(), 6u);
    EXPECT_THROW(check_output(input, out), std::invalid_argument);
    EXPECT_THROW(check_output(out.read(), out), std::invalid_argument);
}

TEST(View, AllRankBucketsAndEmptyScalar) {
    std::array<std::byte, 6> data{};
    for (auto rank : {1, 4, 5, 8, 9, 16, 17, 64}) {
        Shape dims(rank, 1);
        dims.back() = 3;
        View input(data, DType::i16, Layout(dims));
        EXPECT_EQ(input.flat().size(), 6u);
        EXPECT_THROW((void)View(data, DType::i32, Layout(dims)), std::length_error);
    }
    View empty({}, DType::u16, Layout({4, 0}));
    blocks(empty, empty, [](Block) { FAIL(); });
    View scalar(data, DType::i16, Layout({}));
    unsigned calls = 0;
    blocks(scalar, scalar, [&](Block v) {
        ++calls;
        EXPECT_EQ(v.count, 1u);
    });
    EXPECT_EQ(calls, 1u);
}

TEST(View, BoundedTraversalAndCancellation) {
    std::array<std::byte, 6> data{};
    View a(data, DType::u8, Layout({2, 3, 20000, 1}, {3, -1, 0, 9}, 2));
    View b(data, DType::u8, Layout({2, 3, 20000, 1}, {-1, 2, 0, 0}, 1));
    std::size_t visited = 0;
    blocks(a, b, [&](Block v) {
        EXPECT_LE(v.count, 16384u);
        EXPECT_EQ(v.first, visited);
        EXPECT_EQ(v.a, 3 * (visited / 60000) + 2 - (visited / 20000) % 3);
        EXPECT_EQ(v.b, 1 - visited / 60000 + 2 * ((visited / 20000) % 3));
        visited += v.count;
    });
    EXPECT_EQ(visited, 120000u);
    std::stop_source stop;
    int calls = 0;
    EXPECT_THROW(blocks(
                     a, b,
                     [&](Block) {
                         ++calls;
                         stop.request_stop();
                     },
                     stop.get_token()),
                 std::runtime_error);
    EXPECT_EQ(calls, 1);
}

TEST(View, PitchedBroadcastStopsBeforeNextRow) {
    std::array<std::byte, 40> src{}, dst{};
    View a(src, DType::u8, Layout({4, 5}, {0, 1}, 3));
    Writable b(dst, DType::u8, Layout({4, 5}, {-9, 1}, 28));
    std::stop_source stop;
    std::size_t rows = 0;
    auto visit = [&](Block v) {
        EXPECT_EQ(v.first, 5 * rows);
        EXPECT_EQ(v.a, 3u);
        EXPECT_EQ(v.b, 28 - 9 * rows);
        EXPECT_EQ(v.count, 5u);
        if (++rows == 3) {
            stop.request_stop();
        }
    };
    EXPECT_THROW(blocks(a, b, visit, stop.get_token()), std::runtime_error);
    EXPECT_EQ(rows, 3u);
}

} // namespace

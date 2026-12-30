#include <didpix/mask/edit.hpp>
#include <gtest/gtest.h>

namespace {

using namespace didpix::mask;

TEST(Brush, DiskSphereAndClippedStampMatchSquaredDistance) {
    const Stamp stamps[]{{{5, 4, 3}, 3}, {{0, 0, 1}, 2}, {{5, 4, 3}, 3}, {{9, 8, 2}, 0}};
    for (auto kind : {Brush::disk, Brush::sphere}) {
        auto r = brush({10, 9, 7}, stamps, kind, 150);
        for (unsigned z = 0; z < 7; ++z) {
            for (unsigned y = 0; y < 9; ++y) {
                for (unsigned x = 0; x < 10; ++x) {
                    bool expected = false;
                    for (auto [p, radius] : stamps) {
                        int dx = int(p.x) - int(x), dy = int(p.y) - int(y), dz = int(p.z) - int(z);
                        expected |= (kind == Brush::sphere || dz == 0) &&
                                    dx * dx + dy * dy + dz * dz <= int(radius * radius);
                    }
                    EXPECT_EQ(r.occupied({x, y, z}), expected);
                }
            }
        }
    }
    EXPECT_THROW((void)brush({10, 9, 7}, stamps, Brush::sphere, 2), std::length_error);
}

TEST(Brush, HugeRadiusAndBinaryErase) {
    const Stamp stamp[]{{{1, 1}, UINT32_MAX}};
    auto r = brush({3, 2}, stamp, Brush::disk, 2);
    EXPECT_EQ(r, (Runs({3, 2}, {{0, 0, 0, 3}, {0, 1, 0, 3}})));
    std::uint8_t bytes[]{0, 1, 1}, marks[]{1, 1, 0}, out[3];
    edit(dense(bytes, {3, 1}), dense(marks, {3, 1}), Ink::erase, writable(out, {3, 1}));
    EXPECT_EQ(out[0], 0);
    EXPECT_EQ(out[1], 0);
    EXPECT_EQ(out[2], 1);
}

TEST(Brush, UnorderedOverlappingSlicesMatchIndependentCellRaster) {
    constexpr Shape s{47, 19, 5};
    std::vector<Stamp> stamps;
    for (unsigned i = 0; i < 173; ++i) {
        stamps.push_back({{(41 * i) % 47, (17 * i) % 19, (3 * i) % 5}, i % 5});
    }
    for (auto kind : {Brush::disk, Brush::sphere}) {
        std::vector<bool> expected(cells(s));
        std::size_t count = 0;
        for (const auto &[p, r] : stamps) {
            for (unsigned z = 0; z < s.depth; ++z) {
                if (kind == Brush::disk && z != p.z) {
                    continue;
                }
                for (unsigned y = 0; y < s.height; ++y) {
                    int dy = int(p.y) - int(y), dz = int(p.z) - int(z);
                    auto d = int(r * r) - dy * dy - dz * dz;
                    if (d < 0) {
                        continue;
                    }
                    ++count;
                    for (unsigned x = 0; x < s.width; ++x) {
                        int dx = int(p.x) - int(x);
                        if (dx * dx <= d) {
                            expected[(z * s.height + y) * s.width + x] = true;
                        }
                    }
                }
            }
        }
        const auto result = brush(s, stamps, kind, count);
        for (unsigned i = 0; i < expected.size(); ++i) {
            EXPECT_EQ(
                result.occupied({i % s.width, (i / s.width) % s.height, i / (s.width * s.height)}),
                expected[i]);
        }
        EXPECT_THROW((void)brush(s, stamps, kind, count - 1), std::length_error);
    }
}

TEST(Brush, SparseVolumeAndCancellation) {
    const Stamp stamps[]{{{1, UINT32_MAX - 1}, 0}, {{0, 0}, 0}};
    const auto result = brush({2, UINT32_MAX}, stamps, Brush::disk, 2);
    EXPECT_EQ(result, (Runs({2, UINT32_MAX}, {{0, 0, 0, 1}, {0, UINT32_MAX - 1, 1, 2}})));
    std::stop_source stop;
    stop.request_stop();
    EXPECT_THROW((void)brush({2, UINT32_MAX}, stamps, Brush::disk, 2, stop.get_token()),
                 std::runtime_error);
}

} // namespace

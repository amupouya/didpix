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

} // namespace

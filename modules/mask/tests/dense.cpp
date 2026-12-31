#include <didpix/mask/dense.hpp>
#include <gtest/gtest.h>
#include <array>
#include <vector>

namespace {

using namespace didpix::mask;

TEST(Domain, EmptyAndWideVolumes) {
    EXPECT_EQ(cells({65536, 65536, 2}), 1ULL << 33);
    EXPECT_EQ(cells({UINT32_MAX, UINT32_MAX, 0}), 0u);
    EXPECT_THROW((void)cells({UINT32_MAX, UINT32_MAX, 2}), std::overflow_error);
    EXPECT_THROW((void)extent({3, 4}, rect(3, 0, 1, 1)), std::invalid_argument);
    EXPECT_THROW((void)extent({3, 4}, rect(0, 0, 4, 1)), std::out_of_range);
    EXPECT_NO_THROW(validate(dense({}, {0, UINT32_MAX})));
}

TEST(Dense, SignedStridesBroadcastAndPadding) {
    std::uint8_t bytes[]{0, 1, 1, 99, 1, 0, 0};
    didpix::mask::Dense view(std::span{bytes}, {2, 2, 3}, {0, 4, -1}, 2);
    validate(view);
    std::vector<didpix::mask::Run> runs;
    scan(view, full(shape(view)), [&](didpix::mask::Run r) { runs.push_back(r); });
    EXPECT_EQ(runs, (std::vector<didpix::mask::Run>{
                        {0, 0, 0, 2}, {0, 1, 2, 3}, {1, 0, 0, 2}, {1, 1, 2, 3}}));
    std::array<std::uint8_t, 6> out{7, 7, 7, 7, 7, 7};
    read(view, {{1, 0, 1}, {3, 2, 2}}, Writable(std::span{out}, {1, 2, 2}, {0, -3, 1}, 3));
    EXPECT_EQ(out, (std::array<std::uint8_t, 6>{0, 1, 7, 1, 0, 7}));
}

TEST(Dense, WindowScopeAndFailures) {
    std::uint8_t data[]{9, 1, 0, 1}, out[2]{};
    auto in = dense(data, {4, 1});
    read(in, rect(1, 0, 3, 1), writable(out, {2, 1}));
    EXPECT_EQ(out[0], 1);
    EXPECT_EQ(out[1], 0);
    EXPECT_TRUE(occupied(in, {3, 0}));
    EXPECT_THROW(validate(in), std::invalid_argument);
    EXPECT_THROW((void)occupied(in, {4, 0}), std::out_of_range);
    EXPECT_THROW(read(in, rect(1, 0, 3, 1), writable(data, {2, 1})), std::invalid_argument);
    EXPECT_THROW(read(in, rect(1, 0, 2, 1), writable(out, {2, 1})), std::invalid_argument);
    std::stop_source cancel;
    cancel.request_stop();
    EXPECT_THROW(validate(in, cancel.get_token()), std::runtime_error);
}

TEST(Dense, CheckerboardStreamsWithoutMaterializingRuns) {
    constexpr unsigned n = 4096;
    std::vector<std::uint8_t> pixels(n * n);
    for (unsigned y = 0; y < n; ++y) {
        for (unsigned x = 0; x < n; ++x) {
            pixels[y * n + x] = (x + y) % 2;
        }
    }
    std::size_t count = 0;
    scan(dense(pixels, {n, n}), full({n, n}), [&](didpix::mask::Run r) { count += r.x1 - r.x0; });
    EXPECT_EQ(count, 8388608u);
}

} // namespace

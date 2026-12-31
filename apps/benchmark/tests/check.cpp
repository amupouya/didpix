#include <didpix/apps/benchmark/check.hpp>
#include <gtest/gtest.h>
#include <cmath>

namespace didpix::apps::benchmark {
TEST(Check, AppliesExplicitNaNPolicyAndTolerance) {
    float a[]{NAN, 1.1f, 2}, b[]{NAN, 1, 1};
    auto view = [](auto &v) {
        return tensor::View(std::as_bytes(std::span{v}), tensor::DType::f32, tensor::Layout({3}));
    };
    auto c = parity("ref", {0, .11, true});
    Sample s{1, 1, {3}};
    check(c, s, s, view(a), view(b));
    EXPECT_EQ(c.mismatches, 1);
    auto d = parity("ref");
    check(d, s, s, view(a), view(b));
    EXPECT_EQ(d.mismatches, 3);
    auto t = s;
    ++t.revision;
    EXPECT_THROW(check(c, t, s, view(a), view(b)), std::invalid_argument);
    EXPECT_EQ(c.samples, 1);
}

TEST(Check, RequiresFiniteLinkedEvaluation) {
    EXPECT_THROW((void)evaluation("", "IoU", 4, .3), std::invalid_argument);
    EXPECT_THROW((void)evaluation("val", "IoU", 4, NAN), std::invalid_argument);
    EXPECT_EQ(evaluation("val", "IoU", 4, .3).score, .3);
}
} // namespace didpix::apps::benchmark

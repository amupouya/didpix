#include <didpix/apps/probe/check.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::probe {

TEST(Check, FailDoubleScaleOnHeldInput) {
    std::array<float, 3> raw{0, 127.5f, 255}, y{0, .5f, 1};
    auto view = [](auto &v) {
        return tensor::View(std::as_bytes(std::span(v)), tensor::DType::f32, tensor::Layout({3}));
    };
    Capture c{view(y), Site::input};
    auto p = restore(freeze(view(raw), c, 3, {.absolute = 1e-5}));
    y[1] += 1e-6f;
    EXPECT_EQ(check(p, 3, view(raw), c).verdict, Verdict::pass);
    y = {0, .5f / 255, 1.f / 255};
    auto result = check(p, 3, view(raw), c);
    EXPECT_EQ(result.verdict, Verdict::changed);
    ASSERT_TRUE(result.delta);
    EXPECT_TRUE(result.delta->extra_divide_255);
}

TEST(Check, RejectUnrelatedSourceStaleProfileAndPredictionOnly) {
    std::array data{std::byte{1}};
    tensor::View v(data, tensor::DType::u8, tensor::Layout({1}));
    auto p = restore(freeze(v, {v, Site::input}, 1));
    EXPECT_EQ(check(p, 2, v, {}).verdict, Verdict::wrong_revision);
    EXPECT_EQ(check(p, 1, v, Capture{v, Site::prediction}).verdict, Verdict::missing);
    EXPECT_EQ(check(p, 1, v, {}).verdict, Verdict::missing);
    tensor::View signed_view(data, tensor::DType::i8, tensor::Layout({1}));
    EXPECT_EQ(check(p, 1, v, Capture{signed_view, Site::input}).verdict, Verdict::changed);
    data[0] = std::byte{3};
    EXPECT_EQ(check(p, 1, v, Capture{v, Site::input}).verdict, Verdict::wrong_source);
}

} // namespace didpix::apps::probe

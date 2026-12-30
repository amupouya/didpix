#include <didpix/apps/debugger/diff.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::debugger {

TEST(Diff, ToleranceAndFirstLogicalMismatch) {
    Capture c(Session({}, {}), {{.mode = pipe::TraceMode::all, .capture_bytes = 32}});
    float a[]{1, 3, 2}, b[]{1, 2, 2};
    c.record({1, {}, 0},
             tensor::View(std::as_bytes(std::span(a)), tensor::DType::f32, tensor::Layout({3})));
    c.record({2, {}, 0},
             tensor::View(std::as_bytes(std::span(b)), tensor::DType::f32, tensor::Layout({3})));
    Timeline t(std::move(c));
    auto d = diff(t, {1}, t, {2});
    ASSERT_TRUE(d.values);
    EXPECT_EQ(d.values->first, 1u);
    EXPECT_EQ(d.values->max_abs, 1);
    EXPECT_EQ(diff(t, {1}, t, {2}, {.relative = .5}).result, Match::equal);
    EXPECT_EQ(diff(t, {1}, t, {4}).result, Match::unknown);
}

TEST(Diff, SameObjectCountDifferentGeometryAndRedaction) {
    Capture c(Session({}, {{5, {{1, 2}, 3}}}), {{.mode = pipe::TraceMode::all}});
    Label a{{2, 3}, 5, {1, {7, 1}, 2, {2}, geo::XYXY{0, 0, 2, 2}}};
    c.record({1, {}, 0}, {}, {.labels = std::vector{a}});
    std::get<geo::XYXY>(a.shape.geometry).x2 = 3;
    c.record({2, {}, 0}, {}, {.labels = std::vector{a}});
    c.record({3, {}, 0}, {}, {}, pipe::Capture::redacted);
    Timeline t(std::move(c));
    EXPECT_TRUE(diff(t, {1}, t, {2}).labels);
    EXPECT_EQ(diff(t, {1}, t, {1}).result, Match::equal);
    EXPECT_EQ(diff(t, {3}, t, {3}).result, Match::unknown);
}

} // namespace didpix::apps::debugger

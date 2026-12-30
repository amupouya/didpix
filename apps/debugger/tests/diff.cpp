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

TEST(Diff, MissingPayloadMetadataDoesNotProveAChange) {
    Capture c(Session({}, {}), {{.mode = pipe::TraceMode::all, .capture_bytes = 4}});
    std::array bytes{std::byte{1}};
    c.record({1, {}, 0}, tensor::View(bytes, tensor::DType::u8, tensor::Layout({1})),
             {.axes = "C"});
    c.record({2, {}, 0}, {}, {}, pipe::Capture::missing);
    Timeline t(std::move(c));
    EXPECT_EQ(diff(t, {1}, t, {2}).result, Match::unknown);
}

TEST(Diff, MissingDecisionDoesNotProveObjectLoss) {
    Capture c(Session({}, {{0, {{1, 2}, 3}}}),
              {{.mode = pipe::TraceMode::all, .capture_bytes = 4}});
    std::array bytes{std::byte{1}};
    tensor::View value(bytes, tensor::DType::u8, tensor::Layout({1}));
    c.record({1, {}, 0, {{{}, 0}}, {}, {{{{2, 3}, 7}, pipe::Change::dropped}}}, value);
    c.record({2, {}, 0, {{{}, 0}}}, value);
    Timeline t(std::move(c));
    auto d = diff(t, {1}, t, {2});
    EXPECT_EQ(d.result, Match::unknown);
    EXPECT_TRUE(d.incomplete);
    EXPECT_FALSE(d.decisions);
}

TEST(Diff, UnknownDecisionIsNotAConfirmedMismatch) {
    Capture c(Session({}, {{0, {{1, 2}, 3}}}),
              {{.mode = pipe::TraceMode::all, .capture_bytes = 4}});
    std::array bytes{std::byte{1}};
    tensor::View value(bytes, tensor::DType::u8, tensor::Layout({1}));
    pipe::Element car{{2, 3}, 7};
    c.record({1, {}, 0, {{{}, 0}}, {}, {{car, pipe::Change::dropped, .5}}}, value);
    c.record({2, {}, 0, {{{}, 0}}, {}, {{car, pipe::Change::unknown}}}, value);
    c.record({3, {}, 0, {{{}, 0}}, {}, {{car, pipe::Change::unchanged}}}, value);
    Timeline t(std::move(c));
    EXPECT_EQ(diff(t, {1}, t, {2}).result, Match::unknown);
    EXPECT_EQ(diff(t, {2}, t, {2}).result, Match::unknown);
    auto difference = diff(t, {1}, t, {3});
    EXPECT_TRUE(difference.incomplete);
    EXPECT_TRUE(difference.decisions);
    EXPECT_EQ(difference.result, Match::different);
}

TEST(Diff, EqualOutputSizesDoNotHideDifferentSourceCrops) {
    Capture c(Session({}, {{5, {{1, 2}, 1}}}), {{.mode = pipe::TraceMode::all}});
    c.record({1, {}, 0, {{{}, 5}}, {}, {}, pipe::crop_map({8, 6}, {4, 3}, 2, 1)});
    c.record({2, {}, 0, {{{}, 5}}, {}, {}, pipe::crop_map({8, 6}, {4, 3}, 3, 1)});
    c.record({3, {}, 0, {{{}, 5}}});
    Timeline t(std::move(c));
    EXPECT_FALSE(diff(t, {1}, t, {1}).coordinates);
    auto result = diff(t, {1}, t, {2});
    EXPECT_TRUE(result.coordinates);
    EXPECT_EQ(result.result, Match::different);
    EXPECT_EQ(diff(t, {1}, t, {3}).result, Match::unknown);
}
} // namespace didpix::apps::debugger

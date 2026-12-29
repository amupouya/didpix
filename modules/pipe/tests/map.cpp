#include <didpix/pipe/map.hpp>
#include <gtest/gtest.h>
#include <array>
#include <system_error>

namespace didpix::pipe {

TEST(Map, OddLetterboxHasNoSourceInPadding) {
    const geo::Extent2 source{4, 2}, target{6, 6};
    const auto padding = geo::letterbox(source, target);
    Path path({3, 4}, source, {{9, padded_map(source, target, padding)}});
    EXPECT_EQ(path.forward({1, 1}), (geo::Point2{1.5, 2.5}));
    EXPECT_FALSE(path.backward({2, .5}));
    EXPECT_FALSE(path.backward({2, 4}));
    EXPECT_FALSE(path.backward({2, 5.5}));
    EXPECT_FALSE(path.lossless());
    auto bad = padding;
    ++bad.bottom;
    EXPECT_THROW((void)padded_map(source, target, bad), std::invalid_argument);
}

TEST(Map, ReflectionAndCropKeepIntermediateSupport) {
    const geo::Extent2 input{10, 8}, crop{4, 5};
    Path path({2, 1}, input,
              {{0, crop_map(input, crop, 2, 1)}, {1, {crop, crop, geo::flip(crop, true, false)}}});
    EXPECT_EQ(path.forward({2.5, 3.5}), (geo::Point2{3.5, 2.5}));
    EXPECT_EQ(path.backward({.5, .5}), (geo::Point2{5.5, 1.5}));
    EXPECT_FALSE(path.forward({6, 3}));
    EXPECT_FALSE(path.forward({1.5, 3}));
    EXPECT_FALSE(path.backward({4, 2}));
    EXPECT_EQ(geo::map_point(path.combined(), {4.5, 4}).point, (geo::Point2{1.5, 3}));
    EXPECT_THROW((void)crop_map(input, crop, UINT32_MAX, 0), std::invalid_argument);
    EXPECT_THROW((void)Path({}, crop, {{0, crop_map(input, crop, 1, 2)}}), std::invalid_argument);
}

TEST(Map, PositionDoesNotReconstructQuantizedPixels) {
    const geo::Extent2 size{20, 10};
    const Path path({}, size, {{1, {size, size, {}, {}, {}, Loss::quantization}}});
    EXPECT_FALSE(path.lossless());
    EXPECT_EQ(path.backward({1, 3}), (geo::Point2{1, 3}));
    EXPECT_TRUE(Path({}, size, {}).lossless());
}

TEST(Map, PhysicalFramesAndUnitsMustAgree) {
    const geo::Frame mm{2, .001}, meters{3}, world{4};
    const std::array steps{PoseStep{1, {3, 1}, {mm, meters, {}, {1, 0, 0}}},
                           PoseStep{2, {4, 1}, {meters, world, {}, {0, 2, 0}}}};
    const auto pose = compose(mm, steps);
    EXPECT_EQ(pose.apply({1000, 2000, 0}), (geo::Point3{2, 4, 0}));
    EXPECT_THROW((void)compose({2, 1}, steps), std::invalid_argument);
}

TEST(Map, SparseContributorsKeepSourceAndRevision) {
    const Element first{{5, 0}, 0}, second{{6, 0}, 0}, result{{1, 3}, UINT64_MAX};
    const std::array links{Contribution{result, second}, Contribution{first, second},
                           Contribution{result, first}};
    const Correspondence table(links);
    auto group = table.sources(result);
    ASSERT_EQ(group.size(), 2u);
    EXPECT_EQ(group[0], second);
    EXPECT_EQ(group[1], first);
    EXPECT_TRUE(table.sources({{1, 4}, UINT64_MAX}).empty());
    EXPECT_THROW((void)Correspondence(links, 2), std::length_error);
    std::stop_source stop;
    stop.request_stop();
    EXPECT_THROW((void)Correspondence(links, 3, stop.get_token()), std::system_error);
}

TEST(Map, DroppedTimeLinkCannotBeTraversed) {
    const Element observation{{1, 0}, 4};
    const std::array links{TimeLink{observation, {2, -5}, Tick{3, 8}},
                           TimeLink{observation, {3, 8}, {}}};
    EXPECT_FALSE(follow(observation, {2, -5}, links));
    EXPECT_EQ(follow(observation, {2, -5}, std::span(links).first(1)), (Tick{3, 8}));
    EXPECT_THROW((void)follow({{1, 0}, 5}, {2, -5}, links), std::invalid_argument);
}

} // namespace didpix::pipe

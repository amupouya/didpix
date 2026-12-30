#include <didpix/apps/converter/detect.hpp>
#include <gtest/gtest.h>
#include "fixture.hpp"
#include <algorithm>

namespace didpix::apps::converter {

TEST(ConverterDetect, MeasureOccupiedCellsInsteadOfTrustingTheBox) {
    auto preview = test::prepare();
    ASSERT_EQ(preview.boxes().size(), 1u);
    EXPECT_EQ(preview.boxes()[0], (geo::XYXY{1, 1, 3, 3}));
    EXPECT_EQ(preview.identity().file, "img/a.png");
    EXPECT_EQ(preview.identity().rows[0], (Link{{85, 7}, 91, 91, 1}));
    auto facts = preview.findings();
    ASSERT_EQ(facts.size(), 3u);
    EXPECT_EQ(facts[0].field.path, "mask");
    EXPECT_EQ(std::get<std::string>(facts[0].after), "1 1 3 3");
    EXPECT_EQ(facts[1].field.path, "bbox");
    EXPECT_EQ(facts[2].recovery, (data::Version{6, 1}));
}

TEST(ConverterDetect, RejectStaleSelectionsAndInvalidDestinationNames) {
    auto request = test::request();
    ++request.key.source.revision;
    EXPECT_THROW((void)detect(test::source(), test::mapping(), request), std::invalid_argument);
    request = test::request();
    request.path = "../input.txt";
    EXPECT_THROW((void)detect(test::source(), test::mapping(), request), std::invalid_argument);
    EXPECT_THROW(
        (void)detect(test::source(), test::mapping(), test::request(), {.limits = {.bytes = 1}}),
        std::length_error);
}

TEST(ConverterDetect, PreserveFieldLossesAndRejectEmptyRegions) {
    constexpr std::string_view text =
        R"({"images":[{"id":13,"file_name":"a.png","width":4,"height":4}],
    "categories":[{"id":91,"name":"part"}],"annotations":[
    {"id":1,"image_id":13,"category_id":91,"bbox":[0,0,3,3],"area":3,"iscrowd":0,"other":17,
    "segmentation":[[0,0,1,0,0,1],[2,2,3,2,2,3]]},
    {"id":2,"image_id":13,"category_id":91,"bbox":[1,1,1,1],"segmentation":{"size":[4,4],"counts":[16]}}]})";
    auto preview = detect(test::source(text), test::mapping(), test::request());
    EXPECT_EQ(preview.boxes()[0], (geo::XYXY{0, 0, 3, 3}));
    for (auto path : {"area", "crowd", "extra.other", "polygon", "mask"}) {
        EXPECT_TRUE(
            std::ranges::any_of(preview.findings(), [&](auto &f) { return f.field.path == path; }));
    }
    EXPECT_EQ(std::ranges::count_if(preview.findings(),
                                    [](auto &f) { return f.severity() == fmt::Severity::blocker; }),
              1);
}

TEST(ConverterDetect, CombineSchemaAndMaskEvidenceForTheSameObject) {
    ann::Schema from(1, {{11, "van"}, {91, "car"}});
    ann::Schema to(2, {{9, "vehicle"}});
    ann::ClassMap links[] = {{11, 9}, {91, 9}};
    Mapping mapping({3, 1}, {9}, from, to, links);
    auto preview = detect(test::source(), mapping, test::request());
    auto facts = preview.findings();
    ASSERT_EQ(facts.size(), 4u);
    EXPECT_EQ(facts[0].field.path, "class");
    EXPECT_EQ(facts[0].severity(), fmt::Severity::decision);
    EXPECT_EQ(facts[1].field.path, "mask");
    EXPECT_EQ(preview.identity().rows[0], (Link{{85, 7}, 91, 9, 0}));
    std::stop_source stop;
    stop.request_stop();
    EXPECT_THROW((void)detect(test::source(), mapping, test::request(),
                              {.mask = {.stop = stop.get_token()}}),
                 data::Cancelled);
}

TEST(ConverterDetect, SplitChoicesBindToPhysicalAnnotationOrder) {
    ann::Schema from(1, {{91, "vehicle"}}), to(2, {{3, "car"}, {8, "truck"}});
    ann::ClassMap links[]{{91, 3}, {91, 8}};
    Mapping map({3, 1}, {3, 8}, from, to, links);
    std::optional<ann::ClassId> choices[]{8, 3};
    auto request = test::request(14);
    auto source = test::source();
    EXPECT_THROW((void)detect(source, map, request, {.choices = choices}), std::invalid_argument);
    auto result = detect(source, map, request, {.choices = {choices, 1}});
    ASSERT_EQ(result.identity().rows.size(), 1u);
    EXPECT_EQ(result.identity().rows[0], (Link{{12, 7}, 91, 8, 1}));
}
} // namespace didpix::apps::converter

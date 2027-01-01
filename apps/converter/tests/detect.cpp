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

TEST(ConverterDetect, ScatterInterleavedAnnotationsAndPreserveNegativeImages) {
    constexpr auto text = R"({"annotations":[
        {"id":92,"image_id":70,"category_id":91,"bbox":[0,0,2,1]},
        {"id":13,"image_id":2,"category_id":91,"bbox":[2,1,1,2]},
        {"id":11,"image_id":70,"category_id":91,"bbox":[1,1,2,2]}],
        "categories":[{"id":91,"name":"part"}],"images":[
        {"id":70,"file_name":"a.jpg","width":4,"height":4},
        {"id":9,"file_name":"empty.jpg","width":4,"height":4},
        {"id":2,"file_name":"b.jpg","width":4,"height":4}]})";
    std::vector<uint64_t> calls;
    auto src = test::source(text);
    ann::Schema from(1, {{91, "vehicle"}}), to(2, {{3, "car"}, {8, "truck"}});
    ann::ClassMap links[]{{91, 3}, {91, 8}};
    Mapping map({3, 1}, {3, 8}, from, to, links);
    std::optional<ann::ClassId> choices[]{8, 8, 3};
    std::vector<Detection> out;
    detect_all(
        src, map,
        [&](const auto &image) {
            calls.push_back(image.id);
            return test::request(image.id);
        },
        [&](Detection d) { out.push_back(std::move(d)); }, {.choices = choices});
    EXPECT_EQ(calls, (std::vector<uint64_t>{2, 9, 70}));
    ASSERT_EQ(out.size(), 3u);
    EXPECT_EQ(out[0].identity().rows.at(0), (Link{{13, 7}, 91, 8, 1}));
    EXPECT_EQ(out[0].boxes()[0], (geo::XYXY{2, 1, 3, 3}));
    EXPECT_EQ(out[1].identity().file, "empty.jpg");
    EXPECT_TRUE(out[1].boxes().empty());
    EXPECT_EQ(out[2].identity().rows.at(0), (Link{{92, 7}, 91, 8, 1}));
    EXPECT_EQ(out[2].identity().rows.at(1), (Link{{11, 7}, 91, 3, 0}));
    EXPECT_EQ(out[2].boxes()[1], (geo::XYXY{1, 1, 3, 3}));
}

TEST(ConverterDetect, WholeSelectionRespectsIdentityBudgetsAndCancellation) {
    auto src = test::source();
    auto map = test::mapping();
    auto select = [](const auto &image) { return test::request(image.id); };
    size_t seen = 0;
    auto receive = [&](Detection d) {
        if (seen++ == 0) {
            EXPECT_EQ(d.boxes()[0], (geo::XYXY{1, 1, 3, 3}));
        }
    };
    detect_all(src, map, select, receive);
    EXPECT_EQ(seen, 3u);
    EXPECT_THROW(detect_all(src, map, {}, receive), std::invalid_argument);
    EXPECT_THROW(detect_all(src, map, select, {}), std::invalid_argument);
    EXPECT_THROW(detect_all(
                     src, map, [](const auto &) { return test::request(13); }, receive),
                 std::invalid_argument);
    EXPECT_THROW(detect_all(src, map, select, receive, {.limits = {.rows = 2}}), std::length_error);
    EXPECT_THROW(detect_all(src, map, select, receive, {.limits = {.bytes = 16}}),
                 std::length_error);
    EXPECT_THROW(detect_all(src, map, select, receive, {.bounds = static_cast<Bounds>(33)}),
                 std::invalid_argument);
    std::stop_source stop;
    EXPECT_THROW(detect_all(src, map,
                            [&](const auto &image) {
                                stop.request_stop();
                                return select(image);
                            },
                            receive, {.limits = {.stop = stop.get_token()}}),
                 data::Cancelled);
    std::stop_source delivery;
    size_t emitted = 0;
    EXPECT_THROW(detect_all(src, map, select,
                            [&](Detection) {
                                ++emitted;
                                delivery.request_stop();
                            },
                            {.limits = {.stop = delivery.get_token()}}),
                 data::Cancelled);
    EXPECT_EQ(emitted, 1u);
}

} // namespace didpix::apps::converter

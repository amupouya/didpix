#include <didpix/fmt/nus.hpp>
#include <gtest/gtest.h>

namespace didpix::fmt::nus {

namespace {

Table source(Kind kind, std::string_view text) {
    return {kind, {1, 1}, io::Reader(std::as_bytes(std::span(text)))};
}

} // namespace

TEST(NuScenesLinks, AnnotationCenterAxesAndOptionalVisibility) {
    using K = Kind;
    std::array input{
        source(K::sample_annotation,
               R"([{"token":"car","sample_token":"f","instance_token":"i",)"
               R"("attribute_tokens":["a"],"visibility_token":"","rotation":[1,0,0,0],)"
               R"("translation":[1,2,3],"size":[2,6,4],"num_lidar_pts":5,"num_radar_pts":0,)"
               R"("prev":"","next":""}])"),
        source(K::attribute, R"([{"token":"a","name":"moving"}])"),
        source(K::instance,
               R"([{"token":"i","first_annotation_token":"car",)"
               R"("last_annotation_token":"car","category_token":"c","nbr_annotations":1}])"),
        source(K::category, R"([{"token":"c","name":"car"}])"),
        source(K::sample,
               R"([{"token":"f","scene_token":"s","timestamp":123,"prev":"","next":""}])"),
        source(K::scene, R"([{"token":"s","name":"road","log_token":"l","first_sample_token":"f",)"
                         R"("last_sample_token":"f","nbr_samples":1}])"),
        source(K::log, R"([{"token":"l","location":"x"}])"),
        source(K::map, R"([{"token":"m","log_tokens":["l"],"filename":"map.png"}])")};
    Dataset d({3, 9}, input);
    auto &a = std::get<Annotation>(d.rows()[0].payload);
    EXPECT_EQ(a.box.center, (geo::Point3{1, 2, 3}));
    EXPECT_EQ(a.box.size, (geo::Vec3{6, 2, 4}));
    EXPECT_TRUE(a.visibility.empty());
    EXPECT_EQ(a.attributes[0], "a");
    auto closure = d.close(std::array<size_t, 1>{0});
    EXPECT_EQ(closure.rows.size(), 7u);
    input[1] = source(K::attribute, "[]");
    EXPECT_THROW((void)Dataset({3, 9}, input), Invalid);
}

TEST(NuScenesLinks, LargeTableAndInvalidRecords) {
    auto json = std::string("[");
    for (size_t i = 0; i < 3000; ++i) {
        if (i) {
            json += ",";
        }
        json += "{\"token\":\"" + std::to_string(i) + "\",\"name\":\"same\"}";
    }
    json += "]";
    std::array input{source(Kind::attribute, json)};
    Dataset d({2, 9}, input);
    EXPECT_EQ(d.find(Kind::attribute, "2999"), 2999u);
    EXPECT_THROW((void)read(source(Kind::attribute, R"([{"token":"a","name":"x"},])")), Invalid);
    EXPECT_THROW((void)read(source(Kind::category, R"([{"token":"a","token":"a","name":"x"}])")),
                 std::invalid_argument);
    std::stop_source stop;
    stop.request_stop();
    EXPECT_THROW((void)read(input[0], {.stop = stop.get_token()}), std::system_error);
}

} // namespace didpix::fmt::nus

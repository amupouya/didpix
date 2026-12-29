#include <didpix/apps/converter/source.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::converter {

namespace {
constexpr std::string_view input =
    R"({"images":[{"id":30,"file_name":"nested/a.png","width":10,"height":3},{"id":1,"file_name":"b.png","width":5,"height":7}],
"categories":[{"id":99,"name":"nut"}],"annotations":[
{"id":72,"image_id":30,"category_id":99,"bbox":[3,1,1,1]},
{"id":3,"image_id":30,"category_id":99,"bbox":[4,0,1,2],"weather":"fog"}]})";
}

TEST(ConverterSource, ImageOrderIsIndependentOfPhysicalRows) {
    Source source(io::Reader(std::as_bytes(std::span(input))), {7, 9});
    EXPECT_EQ(source.size(), 2u);
    EXPECT_EQ(source.image(30).file, "nested/a.png");
    EXPECT_EQ(source.image(1).shape.width, 5u);
    EXPECT_TRUE(source.rows(1).empty());
    EXPECT_THROW((void)source.rows(2), std::out_of_range);
    std::vector<uint64_t> ids;
    source.scan(
        30,
        [&](auto batch) {
            ASSERT_EQ(batch.size(), 1u);
            auto &a = std::get<fmt::coco::Annotation>(batch.front().record);
            ids.push_back(*a.id);
            if (*a.id == 3) {
                EXPECT_EQ(a.extra.at(0).name, "weather");
            }
        },
        1);
    EXPECT_EQ(ids, (std::vector<uint64_t>{72, 3}));
}

TEST(ConverterSource, NoUnboundedOrCancelledDelivery) {
    Source source(io::Reader(std::as_bytes(std::span(input))), {7, 9});
    size_t calls = 0;
    auto count = [&](auto) { ++calls; };
    EXPECT_THROW(source.scan(30, count, 0), std::invalid_argument);
    std::stop_source stop;
    stop.request_stop();
    EXPECT_ANY_THROW(source.scan(30, count, 1, stop.get_token()));
    EXPECT_EQ(calls, 0u);
    EXPECT_THROW((void)Source(io::Reader(std::as_bytes(std::span(input))), {7, 9}, {.rows = 1}),
                 std::length_error);
}
} // namespace didpix::apps::converter

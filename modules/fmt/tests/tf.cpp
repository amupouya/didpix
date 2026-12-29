#include <didpix/fmt/tf.hpp>
#include <gtest/gtest.h>
#include <algorithm>

namespace didpix::fmt::tf {

using namespace std::string_view_literals;

namespace {

record::Bytes bytes(std::string_view input) {
    return std::as_bytes(std::span(input));
}

/// Generated independently by protoc 31.1 using tensorflow/core/example
/// from TensorFlow v2.19.0. Keys "a" and "z" exercise packed integers
/// and a binary string containing an embedded NUL.
constexpr uint8_t golden[] = {0x0a, 0x1c, 0x0a, 0x0c, 0x0a, 0x01, 0x61, 0x12, 0x07, 0x1a,
                              0x05, 0x0a, 0x03, 0x01, 0xac, 0x02, 0x0a, 0x0c, 0x0a, 0x01,
                              0x7a, 0x12, 0x07, 0x0a, 0x05, 0x0a, 0x03, 0x78, 0x00, 0x79};
constexpr uint8_t temporal[] = {0x12, 0x15, 0x0a, 0x13, 0x0a, 0x01, 0x76, 0x12,
                                0x0e, 0x0a, 0x08, 0x12, 0x06, 0x0a, 0x04, 0x00,
                                0x00, 0x00, 0x3f, 0x0a, 0x02, 0x12, 0x00};
const std::string binary("a\0b", 3);

Example detection() {
    return {Kind::example,
            {{"image/encoded", Bytes{binary}},
             {"image/height", Integers{40}},
             {"image/width", Integers{100}},
             {"image/object/class/label", Integers{91, 3}},
             {"image/object/bbox/xmin", Floats{0, 0.5f}},
             {"image/object/bbox/xmax", Floats{0.25f, 1}},
             {"image/object/bbox/ymin", Floats{0, 0.25f}},
             {"image/object/bbox/ymax", Floats{1, 0.5f}},
             {"unknown", Integers{-5, INT64_MIN, INT64_MAX}}}};
}

const auto schema = standard(Kind::example, Task::detection, {3, 4});
const ExportKey key{profile(schema).key, {1, 2}, {2, 3}, {3, 4}, {4, 5}, {5, 6}, "detection v1"};

} // namespace

TEST(TensorFlowWire, IndependentExampleAndSequence) {
    auto data = std::as_bytes(std::span(golden));
    auto e = read(data, Kind::example);
    EXPECT_EQ(std::get<Integers>(e.context.at("a")), (Integers{1, 300}));
    EXPECT_EQ(std::get<Bytes>(e.context.at("z")), Bytes{std::string("x\0y", 3)});
    auto encoded = encode(e);
    EXPECT_TRUE(std::ranges::equal(bytes(encoded), data));
    auto sequence = read(std::as_bytes(std::span(temporal)), Kind::sequence);
    auto &list = sequence.lists.at("v");
    ASSERT_EQ(list.size(), 2u);
    EXPECT_EQ(std::get<Floats>(list[0]), Floats{0.5f});
    EXPECT_TRUE(std::get<Floats>(list[1]).empty());
    EXPECT_THROW((void)read(std::as_bytes(std::span(temporal)), Kind::example), Invalid);
    EXPECT_THROW((void)tf::bind(e, schema), Invalid);
}

TEST(TensorFlowWire, DuplicateKeysLengthsAndOneof) {
    auto data = std::as_bytes(std::span(golden));
    for (size_t n = 1; n < data.size(); ++n) {
        EXPECT_THROW((void)read(data.first(n), Kind::example), Invalid);
    }
    auto copy = std::to_array(golden);
    copy[20] = 'a';
    EXPECT_THROW((void)read(std::as_bytes(std::span(copy)), Kind::example), Invalid);
    EXPECT_THROW((void)read(data, Kind::example, {.keys = 1}), std::length_error);
    EXPECT_THROW((void)read(data, Kind::example, {.values = 2}), std::length_error);
    EXPECT_THROW((void)encode(detection(), {.shard = {.payload = 12}}), std::length_error);
    auto mixed = bytes("\x0a\x0b\x0a\x09\x0a\x01k\x12\x04\x0a\x00\x12\x00"sv);
    EXPECT_THROW((void)read(mixed, Kind::example), Invalid);
    auto unpacked = bytes("\x0a\x0d\x0a\x0b\x0a\x01k\x12\x06\x1a\x04\x08\x07\x08\x03"sv);
    auto decoded = read(unpacked, Kind::example);
    EXPECT_EQ(std::get<Integers>(decoded.context.at("k")), (Integers{7, 3}));
}

TEST(TensorFlowWire, EmptyAbsentUnknownAndSignedValues) {
    auto row = detection();
    row.context["unset"] = {};
    row.context["empty"] = Bytes{};
    auto payload = encode(row);
    auto actual = read(bytes(payload), Kind::example);
    EXPECT_EQ(actual, row);
    EXPECT_FALSE(actual.context.contains("absent"));
    EXPECT_EQ(actual.context.at("unset").index(), 0u);
    EXPECT_EQ(actual.context.at("empty").index(), 1u);
    EXPECT_EQ(std::get<Integers>(actual.context["unknown"])[1], INT64_MIN);
    EXPECT_EQ(read({}, Kind::example).context.size(), 0u);
}

TEST(TensorFlowSchema, NormalizedBoxesAndOptionalDimensions) {
    auto row = detection();
    auto frames = tf::bind(row, schema);
    ASSERT_EQ(frames.size(), 1u);
    EXPECT_EQ(frames[0].encoded, binary);
    EXPECT_EQ(frames[0].classes[0], 91);
    EXPECT_EQ(pixels(frames[0]), (std::vector<geo::XYXY>{{0, 0, 25, 40}, {50, 10, 100, 20}}));
    row.context.erase("image/height");
    EXPECT_THROW((void)tf::bind(row, schema), Invalid);
    row.context.erase("image/width");
    auto normalized = tf::bind(row, schema);
    EXPECT_THROW((void)pixels(normalized[0]), Invalid);
    row.context["image/object/bbox/xmax"] = Floats{1};
    EXPECT_THROW((void)tf::bind(row, schema), Invalid);
    row.context["image/object/bbox/xmax"] = Integers{1, 1};
    EXPECT_THROW((void)tf::bind(row, schema), Invalid);
}

TEST(TensorFlowSchema, MaskAndKeypointCardinality) {
    auto row = detection();
    auto masks = standard(Kind::example, Task::masks, {1, 2});
    row.context["image/object/mask"] = Bytes{binary, "mask2"};
    auto data = tf::bind(row, masks);
    EXPECT_EQ(data[0].masks[0], binary);
    row.context["image/object/mask"] = Bytes{"one"};
    EXPECT_THROW((void)tf::bind(row, masks), Invalid);
    auto pose = standard(Kind::example, Task::keypoints, {1, 2}, 2);
    row.context["image/object/keypoint/x"] = Floats{0, 1, 1, 0};
    row.context["image/object/keypoint/y"] = Floats{0, 0, 1, 1};
    row.context["image/object/keypoint/visibility"] = Integers{0, 1, 2, 2};
    auto frames = tf::bind(row, pose);
    EXPECT_EQ(frames[0].points[3], (geo::Point2{0, 1}));
    EXPECT_EQ(frames[0].visibility[1], 1);
    row.context["image/object/keypoint/visibility"] = Integers{2};
    EXPECT_THROW((void)tf::bind(row, pose), Invalid);
}

TEST(TensorFlowSchema, ExplicitDefaultsOnlyWhenAbsent) {
    auto s = standard(Kind::example, Task::classification, {7, 9});
    for (auto &f : s.fields) {
        if (f.role == Role::dtype) {
            f.fallback = Bytes{"uint8"};
        }
    }
    Example e{Kind::example,
              {{"image/filename", Bytes{"a.png"}}, {"image/class/label", Integers{0, 8}}}};
    auto frames = tf::bind(e, s);
    EXPECT_EQ(frames[0].defaulted, (std::vector<Role>{Role::dtype}));
    EXPECT_EQ(frames[0].dtype, "uint8");
    e.context["image/dtype"] = Bytes{};
    EXPECT_THROW((void)tf::bind(e, s), Invalid);
    e.context["image/dtype"] = Bytes{"float32"};
    e.context["image/filename"] = Bytes{"../outside.png"};
    EXPECT_THROW((void)tf::bind(e, s), Invalid);
}

TEST(TensorFlowSchema, TemporalFeaturesRespectTicksAndAlignment) {
    auto s = standard(Kind::sequence, Task::classification, {7, 9});
    Example row{Kind::sequence,
                {{"image/channels", Integers{3}}},
                {{"image/timestamp", {Integers{-8}, Integers{43}}},
                 {"image/encoded", {Bytes{binary}, Bytes{"b"}}},
                 {"image/class/label", {Integers{9}, Integers{}}},
                 {"extra", {Floats{7}}}}};
    auto decoded = read(bytes(encode(row)), Kind::sequence);
    auto frames = tf::bind(decoded, s);
    ASSERT_EQ(frames.size(), 2u);
    EXPECT_EQ(frames[1].time, 43);
    EXPECT_EQ(frames[0].time, -8);
    EXPECT_EQ(frames[1].channels, 3);
    EXPECT_EQ(frames[1].classes.size(), 0u);
    row.lists.at("image/timestamp")[1] = Integers{-8};
    EXPECT_THROW((void)tf::bind(row, s), Invalid);
    row.lists.at("image/timestamp").pop_back();
    EXPECT_THROW((void)tf::bind(row, s), Invalid);
}

TEST(TensorFlowShard, CheckedCompressionAndPartialDelivery) {
    for (auto codec :
         {record::Compression::none, record::Compression::gzip, record::Compression::zlib}) {
        auto e = check(std::vector<Example>(128, detection()), schema, codec, key, {}, {},
                       {.chunk = 37});
        std::string bytes_out;
        auto info = e.write(key, [&](auto v) {
            EXPECT_LE(v.size(), 37u);
            bytes_out.append(reinterpret_cast<const char *>(v.data()), v.size());
        });
        EXPECT_EQ(info.records, 128u);
        EXPECT_EQ(bytes_out.size(), info.encoded);
        auto result =
            scan(io::Reader(bytes(bytes_out)), codec, Kind::example, [](auto &f, Example &&row) {
                EXPECT_LT(f.ordinal, 128u);
                EXPECT_EQ(std::get<Bytes>(row.context.at("image/encoded"))[0], binary);
            });
        EXPECT_EQ(result.records, 128u);
        uint64_t accepted = 9;
        auto changed = key;
        ++changed.mapping.revision;
        EXPECT_THROW((void)e.write(changed, [](auto) { FAIL(); }, &accepted), std::exception);
        EXPECT_EQ(accepted, 0u);
        EXPECT_THROW((void)e.write(
                         key,
                         [&](auto) {
                             if (accepted) {
                                 throw std::runtime_error("full");
                             }
                         },
                         &accepted),
                     std::runtime_error);
        EXPECT_GT(accepted, 0u);
    }
    std::stop_source stop;
    stop.request_stop();
    EXPECT_THROW((void)encode(detection(), {.shard = {.stop = stop.get_token()}}),
                 std::system_error);
}

} // namespace didpix::fmt::tf

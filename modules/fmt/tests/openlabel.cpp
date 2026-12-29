#include <didpix/fmt/openlabel.hpp>
#include <gtest/gtest.h>

namespace didpix::fmt::openlabel {

namespace {

io::Reader source(Text text) {
    return io::Reader(std::as_bytes(std::span(text)));
}

const ExportKey key{profile().key, {1, 2}, {2, 3}, {3, 4}, {4, 5}, {5, 6}, "OpenLABEL exact JSON"};
constexpr Text sample = R"({"openlabel":{"metadata":{"schema_version":"1.0.0","annotator":"A"},)"
                        "\n"
                        R"("ontologies":{"1":"local.owl"},"resources":{"2":"external.json"},)"
                        R"("streams":{"camera":{"type":"camera","uri":"a.mp4"}},)"
                        "\n"
                        R"("objects":{"1":{"name":"first","type":"car","ontology_uid":"1",)"
                        R"("resource_uid":{"2":"source-id"},)"
                        "\n"
                        R"("object_data":{"bbox":[{"name":"rect","val":[10,8,4,6]}]}},)"
                        R"("2":{"name":"second","type":"car"}},)"
                        "\n"
                        R"("actions":{"1":{"name":"move","type":"moving"}},)"
                        R"("events":{"1":{"name":"arrival","type":"arrived"}},)"
                        "\n"
                        R"("contexts":{"1":{"name":"day","type":"clear"}},)"
                        R"("tags":{"1":{"type":"free"}},)"
                        "\n"
                        R"("relations":{"1":{"name":"r1","type":"near","rdf_subjects":[{"uid":"1",)"
                        R"("type":"object"}],"rdf_objects":[{"uid":"2","type":"object"}]},)"
                        "\n"
                        R"("2":{"name":"r2","type":"near","rdf_subjects":[{"uid":"2",)"
                        R"("type":"object"}],"rdf_objects":[{"uid":"1","type":"object"}]}}}})";
constexpr Text timed =
    R"({"openlabel":{"metadata":{"schema_version":"1.0.0"},)"
    R"("frame_intervals":[{"frame_start":2,"frame_end":4}],)"
    "\n"
    R"("objects":{"0":{"name":"person","type":"pedestrian",)"
    R"("frame_intervals":[{"frame_start":3,"frame_end":4}]}},)"
    "\n"
    R"("frames":{"4":{"objects":{"0":{"object_data":{"point2d":[{"name":"joint",)"
    R"("val":[1,0]}]}}}}}}})";

} // namespace

TEST(OpenLabel, StaticElementsAndDirectedRelationCycle) {
    auto doc = read(source(sample));
    auto &e = doc.evidence();
    ASSERT_EQ(e.elements.size(), 8u);
    ASSERT_EQ(e.ontologies.size(), 1u);
    EXPECT_EQ(e.streams[0].name, "camera");
    EXPECT_EQ(e.resources[0].name, "2");
    auto &first = e.elements.at(doc.find({Kind::object, "1"}).value());
    EXPECT_EQ(first.ontology, "1");
    EXPECT_EQ(first.resources[0].name, "2");
    EXPECT_EQ(e.elements.at(doc.find({Kind::tag, "1"}).value()).binding, Binding::evidence);
    auto &r = e.elements.at(doc.find({Kind::relation, "2"}).value());
    EXPECT_EQ(r.subjects.at(0).id, "2");
    EXPECT_EQ(r.objects.at(0).id, "1");
    EXPECT_EQ(std::get<geo::XYXY>(e.data.at(0).geometry), (geo::XYXY{8, 5, 12, 11}));
    EXPECT_EQ(doc.json(), sample);
    EXPECT_THROW(
        (void)edit(doc, std::array{Edit{"/openlabel/relations/1/rdf_objects/0/uid", R"("77")"}}),
        Invalid);
}

TEST(OpenLabel, ClosedIntervalsAndFrameMembership) {
    auto doc = read(source(timed));
    auto &e = doc.evidence();
    EXPECT_EQ(e.intervals.at(0).half_open(), (std::pair<Id, Id>{2, 5}));
    EXPECT_EQ(e.frames.at(0).index, 4u);
    EXPECT_EQ(e.data[0].frame, 4u);
    EXPECT_EQ(std::get<geo::Point2>(e.data[0].geometry), (geo::Point2{1, 0}));
    EXPECT_THROW((void)(Interval{0, UINT64_MAX}.half_open()), std::overflow_error);
    EXPECT_THROW(
        (void)edit(doc, std::array{Edit{"/openlabel/objects/0/frame_intervals/0/frame_end", "3"}}),
        Invalid);
    auto v = std::string(timed);
    v.insert(v.find(R"("name":"person")"),
             R"("object_data":{"point2d":[{"name":"joint","val":[7,8]}]},)");
    EXPECT_THROW((void)read(source(v)), Invalid);
}

TEST(OpenLabel, SchemaAndResourceLimits) {
    EXPECT_THROW((void)read(source(R"({"openlabel":{"metadata":{"schema_version":"2.0.0"}}})")),
                 Invalid);
    EXPECT_THROW((void)read(source(R"({"openlabel":{"metadata":{"schema_version":"1.0.0"},)"
                                   R"("objects":{"0":{"name":"missing_type"}}}})")),
                 Invalid);
    EXPECT_THROW(
        (void)read(source(
            R"({"openlabel":{"metadata":{"schema_version":"1.0.0","schema_version":"1.0.0"}}})")),
        std::invalid_argument);
    EXPECT_THROW((void)read(source(sample), {.bytes = 9}), std::length_error);
    EXPECT_THROW((void)read(source(sample), {.items = 2}), std::length_error);
    EXPECT_THROW((void)read(source(sample), {.depth = 3}), std::length_error);
    std::stop_source stop;
    stop.request_stop();
    EXPECT_THROW((void)read(source(sample), {.stop = stop.get_token()}), std::system_error);
}

TEST(OpenLabel, ValidatedEditsAndCheckedChunks) {
    auto doc = read(source(sample));
    auto updated =
        edit(doc, std::array{Edit{"/openlabel/objects/1/object_data/bbox/0/val", "[1,2,4,6]"}});
    EXPECT_EQ(doc.json(), sample);
    auto e = check(updated, key, {}, {}, {.chunk = 13});
    std::string bytes;
    auto n = e.write(key, [&](auto v) {
        EXPECT_LE(v.size(), 13u);
        bytes.append(reinterpret_cast<const char *>(v.data()), v.size());
    });
    EXPECT_EQ(n, bytes.size());
    auto replay = read(source(bytes));
    EXPECT_EQ(std::get<geo::XYXY>(replay.evidence().data[0].geometry), (geo::XYXY{-1, -1, 3, 5}));
    EXPECT_THROW(
        (void)edit(doc, std::array{Edit{"/openlabel/objects/1/object_data/bbox/0/val", "[1,2]"}}),
        Invalid);
    uint64_t accepted = 5;
    auto stale = key;
    ++stale.source.revision;
    EXPECT_THROW((void)e.write(stale, [](auto) { FAIL(); }, &accepted), std::exception);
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
    EXPECT_EQ(accepted, 13u);
}

TEST(OpenLabel, RepresentativeFrameBatch) {
    std::string s = R"({"openlabel":{"metadata":{"schema_version":"1.0.0"},"frames":{)";
    for (int i = 1023; i >= 0; --i) {
        if (i != 1023) {
            s += ",";
        }
        s += "\"" + std::to_string(i) + "\":{}";
    }
    s += "}}}";
    auto d = read(source(s));
    ASSERT_EQ(d.evidence().frames.size(), 1024u);
    EXPECT_EQ(d.evidence().frames[25].index, 25u);
}

} // namespace didpix::fmt::openlabel

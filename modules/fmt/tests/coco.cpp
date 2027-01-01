#include <didpix/fmt/coco.hpp>
#include <gtest/gtest.h>
#include <algorithm>
#include <fstream>

namespace didpix::fmt::coco {

TEST(CocoRgb, KnownRgbIdsAndShuffledDescriptors) {
    Segment segs[] = {{197121, 5, 2, {0, 0, 2, 1}, false}, {7, 11, 1, {2, 1, 1, 1}, true}};
    const uint8_t rgb[][9] = {{1, 2, 3, 1, 2, 3, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 7, 0, 0}};
    auto masks =
        decode({3, 2}, segs, [&](auto y, auto row) { std::ranges::copy(rgb[y], row.begin()); });
    EXPECT_EQ(masks.at(0), mask::Runs({3, 2}, {{0, 0, 0, 2}}));
    EXPECT_EQ(masks.at(1), mask::Runs({3, 2}, {{0, 1, 2, 3}}));
    size_t calls = 0;
    encode({3, 2}, segs, masks, [&](auto y, auto row) {
        EXPECT_EQ(y, calls++);
        EXPECT_TRUE(std::ranges::equal(rgb[y], row));
    });
    EXPECT_EQ(calls, 2u);
    EXPECT_THROW((void)decode({3, 2}, segs,
                              [&](auto y, auto row) { std::ranges::copy(rgb[y], row.begin()); },
                              {.runs = 1}),
                 std::length_error);
}

TEST(CocoRgb, RejectInvalidDescriptionsBeforeEmission) {
    Segment segs[] = {{1, 2, 1, {0, 0, 1, 1}, false}, {2, 2, 1, {0, 0, 1, 1}, false}};
    mask::Runs masks[] = {mask::Runs({2, 1}, {{0, 0, 0, 1}}), mask::Runs({2, 1}, {{0, 0, 0, 1}})};
    auto fails = [&](Fault expected) {
        size_t calls = 0;
        try {
            encode({2, 1}, segs, masks, [&](auto, auto) { ++calls; });
            FAIL();
        } catch (const Invalid &e) {
            EXPECT_EQ(e.fault, expected);
        }
        EXPECT_EQ(calls, 0u);
    };
    fails(Fault::overlap);
    segs[1].id = 1;
    fails(Fault::duplicate);
    segs[1].id = 0x1000000;
    fails(Fault::range);
    segs[1].id = 2;
    segs[1].area = 2;
    fails(Fault::area);
    segs[1].area = 1;
    segs[1].box.x = 1;
    fails(Fault::bounds);
    masks[1] = mask::Runs({2, 1});
    fails(Fault::empty_segment);
    try {
        (void)decode({2, 1}, segs, [](auto, auto row) { row[0] = 6; });
        FAIL();
    } catch (const Invalid &e) {
        EXPECT_EQ(e.fault, Fault::unknown_segment);
        EXPECT_EQ(e.entity, 6u);
    }
}

namespace {

io::Reader source(std::string_view text) {
    return io::Reader(std::as_bytes(std::span(text)));
}

constexpr ResourceKey file{1, 7};
constexpr auto example =
    R"({"annotations":[{"id":9007199254740993,"category_id":91,"image_id":0,)"
    R"("area":4,"iscrowd":1,"bbox":[0,0,1,1],"segmentation":{"counts":"02100",)"
    R"("size":[2,3]},"note":{"rev":2}}],"info":{"year":2017},)"
    R"("images":[{"license":1,"id":0,"width":3,"height":2,)"
    R"("file_name":"img/ر.png"}],"categories":[{"name":"plate","id":91}],)"
    R"("licenses":[{"id":1,"name":"license","url":"https://example.org"}]})";

} // namespace

TEST(CocoProfile, WireNamesAndExternalInputs) {
    struct Case {
        Task task;
        const char *name;
        const char *version;
        const char *dialect;
        std::vector<std::string> required;
    };

    const Case cases[] = {
        {Task::instances, "instances", "2017", "dataset", {}},
        {Task::keypoints, "keypoints", "2017", "dataset", {}},
        {Task::panoptic, "panoptic", "2018", "dataset", {"RGB rows"}},
        {Task::boxes, "bbox", "2017", "results", {"catalog"}},
        {Task::masks, "segmentation", "2017", "results", {"catalog"}},
        {Task::poses, "keypoint", "2017", "results", {"catalog"}},
    };
    for (const auto &expected : cases) {
        SCOPED_TRACE(expected.name);
        const auto actual = profile(expected.task);
        EXPECT_EQ(actual.key,
                  (ProfileKey{"coco", expected.version, expected.dialect, "image", expected.name}));
        std::vector<std::string> fields{"image_id", "category_id"};
        if (actual.key.dialect == "results") {
            fields.push_back("score");
        }
        for (const auto &support : actual.operations) {
            EXPECT_EQ(support.status, Status::partial);
            EXPECT_EQ(support.fields, fields);
            EXPECT_EQ(support.required, expected.required);
        }
    }
    EXPECT_THROW((void)profile(static_cast<Task>(99)), std::invalid_argument);
}

TEST(CocoProbe, OnlyDirectFieldsCanConfirmATask) {
    constexpr auto prediction = R"([{"image_id":1,"category_id":2,"score":0.9,
        "bbox":[1,2,3,4],"extra":{"segments_info":[],"keypoints":[]}}])";
    const auto evidence = probe(source(prediction), file, {.chunk = 1});
    ASSERT_EQ(evidence.size(), 6u);
    EXPECT_EQ(evidence[0].signal, Signal::contradicts);
    EXPECT_EQ(evidence[3].signal, Signal::structure);
    EXPECT_EQ(evidence[4].signal, Signal::missing);
    EXPECT_EQ(evidence[5].signal, Signal::missing);

    const auto prefix = probe(source(prediction), file, {.bytes = 1});
    ASSERT_EQ(prefix.size(), 6u);
    EXPECT_EQ(prefix[0].signal, Signal::contradicts);
    EXPECT_EQ(prefix[3].signal, Signal::missing);
}

TEST(CocoDocument, BoundedFileAndMemorySelectionsUseTheSamePhysicalRows) {
    // Use this literal as a real file window. The unselected prefix and suffix
    // are invalid JSON, so a cursor or origin mistake cannot pass silently.
    constexpr std::string_view text =
        R"({"images":[{"id":99,"file_name":"z.jpg","width":4,"height":3},{"id":1,"file_name":"a.jpg","width":4,"height":3}],"categories":[{"id":4,"name":"cat"}],"annotations":[{"id":7,"image_id":99,"category_id":4,"bbox":[0,0,1,1]},{"id":8,"image_id":1,"category_id":4,"bbox":[1,1,2,2]}]})";
    std::ifstream stream(__FILE__, std::ios::binary);
    std::string bytes(std::istreambuf_iterator<char>{stream}, {});
    const auto offset = bytes.find(text);
    ASSERT_NE(offset, std::string::npos);
    io::Reader file_input{io::File(__FILE__)};
    auto input = file_input.window({offset - 1, text.size() + 1});
    input.seek(1);

    auto check = [](const Document &doc) {
        const auto &index = doc.index();
        EXPECT_EQ(index.image_row(99), 0u);
        EXPECT_EQ(index.image_row(1), 1u);
        EXPECT_THROW((void)index.image_row(5), std::out_of_range);
        EXPECT_EQ(std::get<Image>(doc.read(index.image_row(1))).file, "a.jpg");
        const size_t order[]{4, 3, 4};
        std::vector<Id> seen;
        doc.scan(order, 2, [&](auto items) {
            for (const auto &item : items) {
                seen.push_back(*std::get<Annotation>(item.record).id);
            }
        });
        EXPECT_EQ(seen, (std::vector<Id>{8, 7, 8}));
        seen.clear();
        doc.scan_table(Table::annotations, 1, [&](auto items) {
            ASSERT_EQ(items.size(), 1u);
            EXPECT_EQ(items.front().row, 3 + seen.size());
            seen.push_back(*std::get<Annotation>(items.front().record).id);
        });
        EXPECT_EQ(seen, (std::vector<Id>{7, 8}));
        doc.scan_table(Table::licenses, 1, [](auto) { FAIL(); });
        std::stop_source stop;
        EXPECT_THROW(doc.scan_table(
                         Table::images, 1, [&](auto) { stop.request_stop(); }, stop.get_token()),
                     std::system_error);
        EXPECT_THROW(doc.scan(order, 1, [](auto) { FAIL(); }, stop.get_token()), std::system_error);
    };
    const Document borrowed(source(text), file, Task::instances);
    EXPECT_EQ(borrowed.retained_bytes(), 0u);
    EXPECT_TRUE(borrowed.resident());
    check(borrowed);
    const Document streamed(input, file, Task::instances, nullptr, {.chunk = 7}, text.size() - 1);
    EXPECT_EQ(streamed.retained_bytes(), 0u);
    EXPECT_FALSE(streamed.resident());
    check(streamed);
    // The second annotation starts inside the first window and ends outside it.
    check(Document(input, file, Task::instances, nullptr, {.chunk = 80}, 0));
    const auto copy = [&] {
        const Document pinned(input, file, Task::instances, nullptr, {}, text.size());
        return Document(pinned);
    }();
    EXPECT_EQ(copy.retained_bytes(), text.size());
    EXPECT_TRUE(copy.resident());
    check(copy);
    EXPECT_EQ(input.tell(), 1u);
    EXPECT_THROW(Document(input, file, Task::instances, nullptr, {.bytes = text.size() - 1}),
                 std::length_error);
}

TEST(CocoDocument, TableSelectionSkipsOtherPayloadsAndEnforcesLimits) {
    constexpr auto malformed = R"({"images":[{"id":1,"file_name":"a","width":3,"height":2}],
        "categories":[{"id":7,"name":"x"}],
        "annotations":[{"id":2,"image_id":1,"category_id":7,"bbox":[1]}]})";
    const Document doc(source(malformed), file, Task::instances);
    size_t calls = 0;
    doc.scan_table(Table::images, 1, [&](auto items) {
        ++calls;
        EXPECT_EQ(std::get<Image>(items.front().record).file, "a");
    });
    EXPECT_EQ(calls, 1u);
    EXPECT_THROW(doc.scan_table(Table::annotations, 1, [](auto) { FAIL(); }), Invalid);
    EXPECT_THROW(doc.scan_table(Table::images, 0, [](auto) {}), std::invalid_argument);
    EXPECT_THROW(doc.scan_table(static_cast<Table>(99), 1, [](auto) {}), std::invalid_argument);
    const Document small(source(malformed), file, Task::instances, nullptr, {.batch = 4});
    EXPECT_THROW(small.scan_table(Table::images, 1, [](auto) { FAIL(); }), std::length_error);
}

TEST(CocoIndex, ShuffledTablesExactIdsAndSingleByteChunks) {
    std::string text = std::string("skip") + example;
    auto r = source(text);
    r.seek(4);
    Index idx(r, file, Task::instances, nullptr, {.chunk = 1});
    ASSERT_EQ(idx.rows().size(), 5u);
    EXPECT_EQ(idx.select(0).size(), 1u);
    EXPECT_TRUE(idx.select(4).empty());
    EXPECT_EQ(idx.rows().front().id, 9007199254740993ULL);
    EXPECT_EQ(idx.rows()[1].name, "info");
    EXPECT_EQ(idx.image(0).shape, (mask::Shape{3, 2}));
    EXPECT_EQ(idx.category(91).id, 91u);
    auto range = idx.rows()[1].range;
    EXPECT_EQ(text.substr(4 + range.offset(), range.size()), R"({"year":2017})");
    EXPECT_EQ(r.tell(), 4u);
}

TEST(CocoIndex, LimitsDuplicateFieldsReferencesAndMalformedDocuments) {
    for (auto raw : {R"({"images":[],"categories":[],"annotations":[{"image_id":1,"category_id":2,)"
                     R"("id":4}]})",
                     R"({"images":[],"images":[],"categories":[],"annotations":[]})",
                     R"({"images":[],"categories":[{"id":1},{"id":1}],"annotations":[]})",
                     R"({"images":[],"categories":[{"id":1.0}],"annotations":[]})",
                     R"({"meta":{"k":1,"k":2}})", R"({"images":[null]})", "{}", "[]", "{", "4"}) {
        EXPECT_THROW(Index(source(raw), file, Task::instances), Invalid) << raw;
    }
    for (auto l : {Limits{.rows = 1}, Limits{.index = 4}, Limits{.record = 80}, Limits{.token = 5},
                   Limits{.depth = 3}, Limits{.values = 6}, Limits{.extensions = 3}}) {
        EXPECT_THROW(Index(source(example), file, Task::instances, nullptr, l), std::length_error);
    }
    std::string nul = example;
    nul.push_back(0);
    EXPECT_THROW(Index(source(nul), file, Task::instances), Invalid);
    EXPECT_THROW(Index(source("[]"), file, Task::boxes), std::invalid_argument);
    Catalog cat{{0, 3}, {{1, {6, 6}}}, {{7, 0}}};
    Index index(source(R"([{"image_id":1,"category_id":7,"score":0.2,"bbox":[1,1,2,2]}])"), file,
                Task::boxes, &cat);
    EXPECT_THROW((void)index.image_row(1), std::out_of_range);
    EXPECT_EQ(index.catalog().revision, cat.revision);
    EXPECT_EQ(index.select(1).size(), 1u);
}

TEST(CocoRead, IndependentBoxesMasksExtensionsAndSelection) {
    auto r = source(example);
    Index idx(r, file, Task::instances);
    auto a = std::get<Annotation>(read(idx, r, file, 0));
    EXPECT_EQ(a.category, 91u);
    EXPECT_TRUE(a.crowd.value());
    EXPECT_EQ(a.area, 4);
    EXPECT_EQ(a.box, (geo::XYWH{0, 0, 1, 1}));
    auto m = unpack(std::get<Rle>(a.segmentation));
    EXPECT_EQ(m, mask::Runs({3, 2}, {{0, 0, 0, 1}, {0, 0, 2, 3}, {0, 1, 0, 2}}));
    EXPECT_EQ(a.extra.at(0), (Field{"note", R"({"rev":2})"}));
    std::vector<size_t> visited;
    scan(idx, r, file, 2, [&](auto batch) {
        ASSERT_LE(batch.size(), 2u);
        for (auto &item : batch) {
            visited.push_back(item.row);
        }
    });
    EXPECT_EQ(visited, (std::vector<size_t>{0, 1, 2, 3, 4}));
    EXPECT_EQ(std::get<Image>(read(idx, r, file, 2)).file, "img/ر.png");
    EXPECT_EQ(std::get<License>(read(idx, r, file, 4)).id, 1u);
    visited.clear();
    scan(idx, r, file, idx.select(0), 100,
         [&](auto items) { visited.push_back(items.front().row); });
    EXPECT_EQ(visited, (std::vector<size_t>{0}));
    EXPECT_THROW((void)read(idx, r, {1, 8}, 0), std::invalid_argument);
    EXPECT_THROW(scan(idx, r, file, 1, [](auto) {}, {.batch = 12}), std::length_error);
    std::stop_source stop;
    size_t calls = 0;
    EXPECT_THROW(scan(idx, r, file, 1,
                      [&](auto) {
                          ++calls;
                          stop.request_stop();
                      },
                      {.stop = stop.get_token()}),
                 std::system_error);
    EXPECT_EQ(calls, 1u);
    EXPECT_EQ(probe(r, file)[0].signal, Signal::structure);
    EXPECT_EQ(probe(r, file, {.bytes = 18})[0].signal, Signal::missing);
    EXPECT_EQ(probe(source("[]"), file)[3].signal, Signal::missing);
}

namespace {

constexpr auto pose = R"({"images":[{"id":2,"width":100,"height":80,"file_name":"a.png"}],)"
                      R"("categories":[{"id":7,"name":"person","keypoints":["a","b"],)"
                      R"("skeleton":[[1,2]]}],"annotations":[{"id":0,"image_id":2,"category_id":7,)"
                      R"("bbox":[40,20,20,40],"keypoints":[0,0,0,0,0,2],"num_keypoints":1,)"
                      R"("segmentation":[[1,1,4,1,4,4],[12,12,16,12,16,16]]}]})";
constexpr auto pan = R"({"images":[{"id":2,"width":3,"height":2,"file_name":"a.png"}],)"
                     R"("categories":[{"id":7,"name":"road","isthing":0}],)"
                     R"("annotations":[{"image_id":2,"file_name":"mask.png",)"
                     R"("segments_info":[{"id":197121,"area":2,"category_id":7,"bbox":[0,0,2,1],)"
                     R"("iscrowd":0}]}]})";

} // namespace

TEST(CocoRead, KeypointsAndPanopticLinks) {
    auto r = source(pose);
    Index idx(r, file, Task::keypoints);
    auto c = std::get<Category>(read(idx, r, file, 1));
    EXPECT_EQ(c.landmarks.size(), 2u);
    EXPECT_EQ(c.skeleton.at(0)[1], 2u);
    auto a = std::get<Annotation>(read(idx, r, file, 2));
    EXPECT_EQ(a.points.at(0).third, 0);
    EXPECT_EQ(a.points.at(1).third, 2);
    EXPECT_EQ(std::get<Parts>(a.segmentation).size(), 2u);
    auto input = source(pan);
    Index pi(input, file, Task::panoptic);
    auto p = std::get<Panoptic>(read(pi, input, file, 2));
    EXPECT_EQ(p.segments.at(0).id, 197121u);
    EXPECT_EQ(p.file, "mask.png");
    std::string bad = pan;
    bad[bad.find("category_id\":7") + 13] = '9';
    EXPECT_THROW(Index(source(bad), file, Task::panoptic), Invalid);
}

TEST(CocoRead, ResultFamiliesAndBadLengths) {
    Catalog catalog{{2, 1}, {{9, {3, 2}}}, {{7, 2}}};
    auto get = [&](Task t, std::string_view fields) {
        auto s = std::string(R"([{"image_id":9,"category_id":7,"score":0.8,)") +
                 std::string(fields) + "}]";
        Index idx(source(s), file, t, &catalog);
        return std::get<Annotation>(read(idx, source(s), file, 0));
    };
    EXPECT_EQ(get(Task::boxes, R"("bbox":[0,1,2,1])").score, .8);
    auto m = get(Task::masks, R"("segmentation":{"counts":[0,2,1,2,1],"size":[2,3]})");
    EXPECT_EQ(mask::count(unpack(std::get<Rle>(m.segmentation))), 4u);
    EXPECT_EQ(get(Task::poses, R"("keypoints":[1,1,0.8,2,1,0.5])").points[1].third, .5);
    EXPECT_THROW((void)get(Task::poses, R"("keypoints":[1,1,0.8])"), Invalid);
    EXPECT_THROW((void)get(Task::masks, R"("segmentation":{"counts":[1,2],"size":[2,3]})"),
                 Invalid);
    EXPECT_THROW((void)get(Task::boxes, R"("bbox":[1,1,-1,1])"), Invalid);
}

TEST(CocoIndex, LargeSelectionKeepsOriginalOrderAndRejectsLateFailures) {
    std::string text = "[";
    for (size_t i = 0; i < 4097; ++i) {
        if (i) {
            text += ',';
        }
        text += R"({"category_id":91,"image_id":)" + std::to_string(i % 3) + R"(,"bbox":[)" +
                std::to_string(i) + R"(,1,1,2],"score":0.4})";
    }
    text += ']';
    Catalog cat{{0, 3}, {{1, {4098, 6}}, {0, {4098, 6}}, {2, {4098, 6}}}, {{91, 0}}};
    Index index(source(text), file, Task::boxes, &cat, {.chunk = 37});
    size_t seen = 0;
    scan(index, source(text), file, index.select(1), 19,
         [&](auto items) {
             ASSERT_LE(items.size(), 19u);
             for (auto &item : items) {
                 auto &a = std::get<Annotation>(item.record);
                 ASSERT_EQ(a.image, 1u);
                 EXPECT_EQ(a.box->x, 1 + 3 * seen++);
             }
         },
         {.batch = 460});
    EXPECT_EQ(seen, 1366u);
    std::array<size_t, 2> bad{1, 9999};
    size_t calls = 0;
    EXPECT_THROW(scan(index, source(text), file, bad, 1, [&](auto) { ++calls; }),
                 std::out_of_range);
    EXPECT_EQ(calls, 0u);
    std::string malformed =
        R"([{"image_id":1,"category_id":91,"score":1,"bbox":[0,0,1,1]},{"image_id":1,)"
        R"("category_id":91,"score":0.5,"bbox":[0]}])";
    Index partial(source(malformed), file, Task::boxes, &cat);
    EXPECT_THROW(scan(partial, source(malformed), file, 1, [&](auto) { ++calls; }), Invalid);
    EXPECT_EQ(calls, 1u);
}

TEST(CocoIndex, MalformedIdentifiersAndInvalidUtf8) {
    Catalog catalog{{1, 2}, {{1, {20, 10}}}, {{7, 0}}};
    EXPECT_THROW(
        Index(source(R"([{"image_id":1,"id":{},"category_id":7,"score":1,"bbox":[0,0,1,2]}])"),
              file, Task::boxes, &catalog),
        Invalid);
    auto utf = std::string(example);
    utf[utf.find("img/") + 4] = char(0xff);
    EXPECT_THROW(Index(source(utf), file, Task::instances), Invalid);
    auto altered = std::string(pan);
    altered.replace(altered.find("[0,0,2,1]"), 9, "[0.5,0,2,1]");
    Index i(source(altered), file, Task::panoptic);
    EXPECT_THROW((void)read(i, source(altered), file, 2), Invalid);
}

} // namespace didpix::fmt::coco

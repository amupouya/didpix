#include <didpix/fmt/custom.hpp>
#include <gtest/gtest.h>

namespace didpix::fmt::custom {

namespace {

io::Reader source(Text text) {
    return io::Reader(std::as_bytes(std::span(text)));
}

ExportKey key(const Mapping &m) {
    return {profile(m).key, {1, 2}, {2, 3}, m.spec().revision, {4, 5}, {5, 6}, "mapping v1"};
}

std::string emit(const Mapping &m, std::vector<Row> rows, size_t columns = Limits{}.columns) {
    auto e = check(std::move(rows), m, key(m), {}, {}, {.columns = columns, .chunk = 8});
    std::string text;
    auto n = e.write(key(m), [&](auto v) {
        EXPECT_LE(v.size(), 8u);
        text.append(reinterpret_cast<const char *>(v.data()), v.size());
    });
    EXPECT_EQ(n, text.size());
    return text;
}

} // namespace

TEST(CustomCSV, QuotedHeadersAndDistinctPresence) {
    Spec s{"labels",
           {3, 4},
           Format::csv,
           {{"id", "sample", Type::text, Role::sample, true, {}, "source"},
            {"tag", "title", Type::text},
            {"n", "count", Type::integer},
            {"blank", "optional", Type::text},
            {"status", "review", Type::text}}};
    Mapping m(s);
    auto text = "sample,count,review,title,vendor\r\n0009,0,\\U,\"one, "
                "two\nthree\",x\r\n007,\\N,yes,\"\",y";
    auto rows = read(source(text), m, {.chunk = 1});
    ASSERT_EQ(rows.size(), 2u);
    EXPECT_EQ(std::get<std::string>(rows[0].cells[0]), "0009");
    EXPECT_EQ(std::get<int64_t>(rows[0].cells[2]), 0);
    EXPECT_EQ(std::get<Presence>(rows[0].cells[3]), Presence::absent);
    EXPECT_EQ(std::get<Presence>(rows[0].cells[4]), Presence::unknown);
    EXPECT_EQ(std::get<Presence>(rows[1].cells[2]), Presence::null);
    EXPECT_EQ(std::get<std::string>(rows[1].cells[1]), "");
    EXPECT_EQ(std::get<std::string>(rows[0].cells[1]), "one, two\nthree");
    auto output = emit(m, rows);
    EXPECT_NE(output.find("sample,title,count,optional,review,vendor"), output.npos);
    auto again = read(source(output), m);
    EXPECT_EQ(again[1].extra, rows[1].extra);
    EXPECT_EQ(again[0].cells, rows[0].cells);
    rows[0].cells[1] = std::string("\\N");
    EXPECT_THROW((void)check(rows, m, key(m)), Invalid);
    EXPECT_THROW((void)read(source("sample,sample\nx,y"), m), Invalid);
}

TEST(CustomCSV, TabAndExplicitEscapeDialect) {
    Spec s{"tags",
           {2, 3},
           Format::tsv,
           {{"title", "name", Type::text}, {"tags", "tags", Type::labels, Role::label}}};
    s.quote = '\'';
    Mapping m(s);
    auto rows = read(source("name\ttags\n'it''s\there'\t[\"bird\",\"tree\"]"), m);
    EXPECT_EQ(std::get<std::string>(rows[0].cells[0]), "it's\there");
    EXPECT_EQ(std::get<Strings>(rows[0].cells[1]), (Strings{"bird", "tree"}));
    EXPECT_NE(emit(m, rows).find("'it''s\there'"), Text::npos);
    s.delimiter = '|';
    s.fields[0].output = "caption";
    Mapping other(s);
    EXPECT_TRUE(emit(other, rows).starts_with("caption|tags\n"));
}

TEST(CustomJSON, NestedObjectsArraysAndExtensions) {
    Spec s{"views",
           {3, 9},
           Format::json,
           {{"id", "/id", Type::id, Role::sample, true, {}, "dataset"},
            {"region", "/views/1/box", Type::numbers, Role::geometry, true, "px", "camera",
             Order::xywh},
            {"tags", "/tags", Type::labels, Role::label},
            {"n", "/a~1b", Type::real},
            {"value", "/null", Type::text},
            {"other", "/missing", Type::text}},
           {},
           {{"vehicle"}, {"car", "vehicle"}, {"bike", "vehicle"}}};
    Mapping m(s);
    auto data = R"([{"id":9007199254740993,"views":[{"note":"keep"},{"box":[4,8,2,3]}],)"
                R"("tags":["car","bike"],"a/b":0,"null":null,"extra":{"x":7}}])";
    auto rows = read(source(data), m);
    EXPECT_EQ(std::get<uint64_t>(rows[0].cells[0]), 9007199254740993ull);
    EXPECT_EQ(box(rows[0], m, "region"), (geo::XYXY{4, 8, 6, 11}));
    EXPECT_EQ(std::get<double>(rows[0].cells[3]), 0);
    EXPECT_EQ(std::get<Presence>(rows[0].cells[4]), Presence::null);
    EXPECT_EQ(std::get<Presence>(rows[0].cells[5]), Presence::absent);
    rows[0].cells[1] = Numbers{3, 5, 8, 2};
    auto output = emit(m, rows);
    EXPECT_NE(output.find(R"("note":"keep")"), output.npos);
    EXPECT_NE(output.find(R"("extra":{"x":7})"), output.npos);
    EXPECT_EQ(read(source(output), m)[0].cells, rows[0].cells);
    rows[0].cells[2] = Strings{"bad"};
    EXPECT_THROW((void)check(rows, m, key(m)), Invalid);
    s.vocabulary[0].parent = "bike";
    EXPECT_THROW((void)Mapping(s), Invalid);
}

TEST(CustomJSON, LineBoundariesLimitsAndCancellation) {
    Mapping m({"events",
               {8, 2},
               Format::jsonl,
               {{"n", "/n", Type::integer, Role::frame, true, "ticks"},
                {"state", "/state", Type::text}}});
    std::string text;
    for (int i = 0; i < 1024; ++i) {
        text += "{\"n\":" + std::to_string(i) + ",\"state\":\"\\\\U\"}\r\n";
    }
    size_t seen = 0;
    EXPECT_EQ(scan(source(text), m,
                   [&](size_t i, Row &&row) {
                       EXPECT_EQ(std::get<int64_t>(row.cells[0]), int64_t(i));
                       EXPECT_EQ(row.cells[1], Cell{Presence::unknown});
                       ++seen;
                   },
                   {.chunk = 3}),
              1024u);
    EXPECT_EQ(seen, 1024u);
    std::stop_source stop;
    EXPECT_THROW((void)scan(source(text), m,
                            [&](size_t i, Row &&) {
                                if (i == 2) {
                                    stop.request_stop();
                                }
                            },
                            {.stop = stop.get_token()}),
                 std::system_error);
    EXPECT_THROW((void)read(source(text), m, {.rows = 10}), std::length_error);
    EXPECT_THROW((void)read(source(text), m, {.document = 5}), std::length_error);
    EXPECT_THROW((void)read(source(R"({"n":1,"n":2})"), m), std::invalid_argument);
    EXPECT_THROW((void)read(source(R"({"n":"7"})"), m), Invalid);
    EXPECT_THROW((void)read(source(R"({"n":1,"a":{"b":[]}})"), m, {.depth = 2}), std::length_error);
}

TEST(CustomJSON, WriterConflictsAndApproval) {
    Spec s{"reverse", {3, 8}, Format::jsonl, {{"x", "/a", Type::integer}, {"y", "/b", Type::text}}};
    s.fields[0].output = "/b";
    EXPECT_THROW((void)Mapping(s), Invalid);
    s.fields[0].output = "/b/nested";
    EXPECT_THROW((void)Mapping(s), Invalid);
    s.fields[0].output = "/array/0";
    s.fields[1].output = "/array/name";
    EXPECT_THROW((void)Mapping(s), Invalid);
    s.fields[1].output.reset();
    s.fields[0].output = "/array/1000000000";
    EXPECT_THROW((void)Mapping(s), std::length_error);
    s.fields[0].output = "/array/*";
    EXPECT_THROW((void)Mapping(s), Invalid);
    s.fields[0].output = "";
    Mapping readonly(s);
    EXPECT_FALSE(readonly.invertible());
    auto rows = read(source(R"({"a":3,"b":"ok"})"), readonly);
    EXPECT_THROW((void)check(rows, readonly, key(readonly)), Invalid);
    s.fields[0].output = "/nested/value";
    Mapping m(s);
    auto text = emit(m, rows);
    EXPECT_NE(text.find(R"("nested":{"value":3})"), text.npos);
    EXPECT_EQ(text.find(R"("a":3)"), text.npos);
    auto e = check(rows, m, key(m), {}, {}, {.chunk = 3});
    auto stale = key(m);
    ++stale.selection.revision;
    uint64_t accepted = 9;
    EXPECT_THROW((void)e.write(stale, [](auto) { FAIL(); }, &accepted), std::exception);
    EXPECT_EQ(accepted, 0u);
    EXPECT_THROW((void)e.write(
                     key(m),
                     [&](auto) {
                         if (accepted) {
                             throw std::runtime_error("full");
                         }
                     },
                     &accepted),
                 std::runtime_error);
    EXPECT_EQ(accepted, 3u);
}

TEST(CustomCSV, WideExtensionsRetainOrderAndCannotShadowOutputNames) {
    Spec spec{"labels",
              {3, 4},
              Format::csv,
              {{"id", "sample", Type::text, Role::sample, true, {}, "source"}}};
    Mapping mapping(spec);
    auto rows = read(source("sample\nx\n"), mapping);
    ASSERT_EQ(rows.size(), 1u);
    std::string header = "sample";
    for (size_t i = 0; i < 512; ++i) {
        auto name = "aux" + std::to_string(i);
        header += "," + name;
        rows.front().extra.emplace_back(name, "ok");
    }
    EXPECT_THROW(emit(mapping, rows), std::length_error);
    EXPECT_TRUE(emit(mapping, rows, 513).starts_with(header));
    for (auto invalid : {"sample", "aux0", ""}) {
        rows.front().extra.back().first = invalid;
        EXPECT_THROW(emit(mapping, rows, 513), Invalid);
    }
}

} // namespace didpix::fmt::custom

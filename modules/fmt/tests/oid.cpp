#include <didpix/fmt/oid.hpp>
#include <gtest/gtest.h>

namespace didpix::fmt::oid {

namespace {

io::Reader source(Text text) {
    return io::Reader(std::as_bytes(std::span(text)));
}

const std::string images = "ImageID,Subset,Title,Author\r\n000a,train,\"Hill, sea\nand sky\",\"A "
                           "\"\"B\"\"\"\r\n0a,test,,C";
const std::string classes = "/a,\"Bird, green\"\n/b,Boat\n/color,Red\n";
const std::string labels = "ImageID,Source,LabelName,Confidence\n000a,verification,/"
                           "a,0\n0a,machine,/a,0.63\n000a,crowdsource-verification,/b,1";
const std::string boxes =
    "ImageID,Source,LabelName,Confidence,XMin,XMax,YMin,YMax,IsOccluded,IsTruncated,IsGroupOf,"
    "IsDepiction,IsInside,XClick1X\n000a,xclick,/"
    "a,1,0.1,0.8,0.25,1,-1,0,1,0,1,0.1\n000a,activemil,/b,1,0,1,0,1,0,1,0,1,-1,-1";
const std::string masks = "MaskPath,ImageID,LabelName,BoxID,BoxXMin,BoxXMax,BoxYMin,BoxYMax,"
                          "PredictedIoU,Clicks\nimg/m.png,000a,/a,00001,0.1,0.8,0.25,1,,\"1,2\"\n";
const std::string relations =
    "ImageID,LabelName1,LabelName2,XMin1,XMax1,YMin1,YMax1,XMin2,XMax2,YMin2,YMax2,"
    "RelationLabel\n000a,/a,/b,0.1,0.8,0.25,1,0,1,0,1,on\n000a,/a,/"
    "color,0.1,0.8,0.25,1,0.1,0.8,0.25,1,is";
const std::string points = "ImageId,X,Y,Label,EstimatedYesNo,Source,YesVotes,NoVotes,UnsureVotes,"
                           "TextLabel\n000a,0,1,/a,unsure,ih,2,1,0,\"long, label\"";

ExportKey key(Kind k) {
    return {profile(k).key, {1, 2}, {2, 3}, {3, 4}, {4, 5}, {5, 6}, "Open Images CSV"};
}

} // namespace

TEST(OpenImages, QuotedRowsAcrossSingleByteChunks) {
    auto t = read(source(images), {Kind::images}, {.chunk = 1});
    ASSERT_EQ(t.rows.size(), 2u);
    EXPECT_EQ(t.rows[0][0], "000a");
    EXPECT_EQ(t.rows[0][2], "Hill, sea\nand sky");
    EXPECT_EQ(t.rows[0][3], "A \"B\"");
    EXPECT_TRUE(t.rows[1][2].empty());
    auto e = check(t, key(t.kind), {}, {}, {.chunk = 5});
    std::string bytes;
    auto n = e.write(key(t.kind), [&](auto v) {
        EXPECT_LE(v.size(), 5u);
        bytes.append(reinterpret_cast<const char *>(v.data()), v.size());
    });
    EXPECT_EQ(n, bytes.size());
    EXPECT_NE(bytes.find("\"A \"\"B\"\"\""), bytes.npos);
    EXPECT_EQ(read(source(bytes), {Kind::images}).rows, t.rows);
    EXPECT_EQ(probe(source(images), Kind::images, {7, 1}).signal, Signal::structure);
    EXPECT_EQ(probe(source(images), Kind::labels, {7, 1}).signal, Signal::contradicts);
    auto names = read(source(classes), {Kind::classes, false});
    EXPECT_EQ(names.rows.at(0)[1], "Bird, green");
    EXPECT_EQ(read(source("00000001\n00000002"), {Kind::images, false}).rows.size(), 2u);
}

TEST(OpenImages, VerificationIsScopedAndMachineScoresAreNotCoverage) {
    const Scope samples{"oid", 1, 7, Entity::sample}, cats{"oid", 1, 8, Entity::category};
    const Ids ids({{samples, std::string("000a"), 5},
                   {samples, std::string("0a"), 6},
                   {cats, std::string("/a"), 14},
                   {cats, std::string("/b"), 20}});
    auto t = read(source(labels), {Kind::labels});
    Columns c(t.kind, t.columns);
    auto get = [&](size_t i) {
        return coverage(std::get<Label>(c.parse(t.rows[i])), ids, samples, cats);
    };
    auto negative = get(0);
    ASSERT_TRUE(negative);
    EXPECT_EQ(negative->scope.sample, 5u);
    EXPECT_EQ(negative->scope.classes, (std::vector<ann::ClassId>{14}));
    EXPECT_EQ(negative->state, ann::Examination::negative);
    EXPECT_FALSE(get(1));
    EXPECT_EQ(get(2)->state, ann::Examination::partial);
    t.rows[0][3] = "0.4";
    EXPECT_THROW((void)c.parse(t.rows[0]), Invalid);
}

TEST(OpenImages, AllFlagsAndPointVotes) {
    auto t = read(source(boxes), {Kind::boxes});
    auto b = std::get<Box>(Columns(t.kind, t.columns).parse(t.rows[0]));
    EXPECT_EQ(b.occluded, Flag::unknown);
    EXPECT_EQ(b.truncated, Flag::no);
    EXPECT_EQ(b.group, Flag::yes);
    EXPECT_EQ(b.depiction, Flag::no);
    EXPECT_EQ(b.inside, Flag::yes);
    EXPECT_EQ(pixels(b, {100, 20}), (geo::XYXY{10, 5, 80, 20}));
    EXPECT_EQ(t.rows[0].back(), "0.1");
    auto p = read(source(points), {Kind::points});
    auto observation = std::get<Point>(Columns(p.kind, p.columns).parse(p.rows[0]));
    EXPECT_EQ(observation.answer, Flag::unknown);
    EXPECT_EQ(observation.at, (geo::Point2{0, 1}));
    EXPECT_EQ(observation.votes, (std::array<uint64_t, 3>{2, 1, 0}));
    EXPECT_EQ(observation.text, "long, label");
    t.rows[0][8] = "2";
    EXPECT_THROW((void)check(t, key(t.kind)), Invalid);
    t.rows[0][8] = "1";
    t.rows[0][4] = "0.9";
    EXPECT_THROW((void)check(t, key(t.kind)), Invalid);
}

TEST(OpenImages, ShuffledTablesAndMaskFiles) {
    std::array t{read(source(masks), {Kind::masks}), read(source(relations), {Kind::relations}),
                 read(source(classes), {Kind::classes, false}), read(source(boxes), {Kind::boxes}),
                 read(source(images), {Kind::images})};
    Layout files({{{15, 6}, "img/m.png", 37}});
    auto links = join(t, &files);
    EXPECT_EQ(links[0].mask, (ResourceKey{15, 6}));
    EXPECT_EQ(links[0].first_box.target, (Position{3, 0}));
    EXPECT_EQ(links[0].label.target, (Position{2, 0}));
    EXPECT_EQ(links[0].image.target, (Position{4, 0}));
    EXPECT_EQ(links[1].second_box.target, (Position{3, 1}));
    EXPECT_EQ(links[2].second_box.state, Match::unused);
    auto m = std::get<Mask>(Columns(t[0].kind, t[0].columns).parse(t[0].rows[0]));
    EXPECT_EQ(m.box, "00001");
    EXPECT_FALSE(m.quality);
    EXPECT_EQ(m.clicks, "1,2");
    t[3].rows.push_back(t[3].rows[0]);
    t[4].rows.erase(t[4].rows.begin());
    links = join(t);
    EXPECT_EQ(links[0].first_box.state, Match::ambiguous);
    EXPECT_FALSE(links[1].first_box.target);
    EXPECT_EQ(links[0].file, Match::missing);
    EXPECT_EQ(links[0].image.state, Match::missing);
}

TEST(OpenImages, HierarchyPreservesRepeatedClassesAcrossBranches) {
    auto text = R"({"Part":[{"LabelName":"/wheel"}],"LabelName":"/root",)"
                R"("Subcategory":[{"LabelName":"/car","Part":[{"LabelName":"/wheel"}]}]})";
    auto tree = hierarchy(source(text));
    ASSERT_EQ(tree.size(), 4u);
    EXPECT_EQ(tree[1].edge, Edge::part);
    EXPECT_EQ(tree[3].parent, 2u);
    EXPECT_EQ(tree[2].edge, Edge::subcategory);
    EXPECT_THROW((void)hierarchy(source(text), {.depth = 2}), std::length_error);
    EXPECT_THROW((void)hierarchy(source(R"({"LabelName":"a","Subcategory":[{"LabelName":"a"}]})")),
                 Invalid);
    EXPECT_THROW((void)hierarchy(source(R"({"LabelName":"a","LabelName":"b"})")), Invalid);
}

TEST(OpenImages, BoundedScanAndWriterFailures) {
    auto csv = std::string("ImageID\n");
    for (int i = 0; i < 4096; ++i) {
        csv += "00" + std::to_string(i) + "\n";
    }
    auto s = scan(source(csv), {Kind::images}, [](size_t i, const Fact &f, auto) {
        EXPECT_EQ(std::get<Image>(f).id, "00" + std::to_string(i));
    });
    EXPECT_EQ(s.rows, 4096u);
    std::stop_source stop;
    size_t seen = 0;
    EXPECT_THROW((void)scan(source(csv), {Kind::images},
                            [&](size_t, const Fact &, auto) {
                                if (++seen == 13) {
                                    stop.request_stop();
                                }
                            },
                            {.stop = stop.get_token()}),
                 std::system_error);
    EXPECT_EQ(seen, 13u);
    EXPECT_THROW((void)scan(source(csv), {Kind::images}, {}, {.rows = 10}), std::length_error);
    EXPECT_THROW((void)scan(source("ImageID\n\"unfinished"), {Kind::images}),
                 std::invalid_argument);
    EXPECT_THROW(
        (void)scan(source("ImageID\n0123456789"), {Kind::images}, {}, {.field = 7, .chunk = 1}),
        std::length_error);
    EXPECT_THROW((void)scan(source("ImageID,ImageID\n1,2"), {Kind::images}), Invalid);
    auto e = check(read(source(images), {Kind::images}), key(Kind::images), {}, {}, {.chunk = 7});
    uint64_t accepted = 8;
    EXPECT_THROW((void)e.write(key(Kind::labels), [](auto) { FAIL(); }, &accepted), std::exception);
    EXPECT_EQ(accepted, 0u);
    EXPECT_THROW((void)e.write(
                     key(Kind::images),
                     [&](auto) {
                         if (accepted) {
                             throw std::runtime_error("full");
                         }
                     },
                     &accepted),
                 std::runtime_error);
    EXPECT_EQ(accepted, 7u);
}

TEST(OpenImages, PointIdUsesCanonicalNameThenAliasInAnyColumn) {
    auto t = read(source(points), {Kind::points});
    t.columns.front() = "ImageID";
    t.columns.pop_back();
    auto &row = t.rows.at(0);
    row.pop_back();
    Columns alias(Kind::points, t.columns);
    auto point = std::get<Point>(alias.parse(row));
    EXPECT_EQ(point.image, "000a");
    EXPECT_TRUE(point.text.empty());
    t.columns.push_back("ImageId");
    row.push_back("000b");
    Columns both(Kind::points, t.columns);
    EXPECT_EQ(std::get<Point>(both.parse(row)).image, "000b");
    t.columns.push_back("ImageID");
    EXPECT_THROW((void)Columns(Kind::points, t.columns), Invalid);
}

} // namespace didpix::fmt::oid

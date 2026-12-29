#include <didpix/fmt/yolo_txt.hpp>
#include <gtest/gtest.h>

namespace didpix::fmt::yolo_txt {

namespace {

io::Reader source(std::string_view s) {
    return io::Reader(std::as_bytes(std::span(s)));
}

} // namespace

TEST(YoloText, NonSquarePixelsAndIndependentBounds) {
    auto b = read(source("0 0.5 0.5 2e-1 .5\r\n0 .95 .5 .4 .2"));
    auto result = pixels(b, {100, 80});
    ASSERT_EQ(result.size(), 2u);
    EXPECT_EQ(result[0], (geo::XYXY{40, 20, 60, 60}));
    EXPECT_EQ(result[1], (geo::XYXY{75, 32, 115, 48}));
    auto stats = inspect(b);
    ASSERT_EQ(stats.invalid, 1u);
    EXPECT_EQ(stats.examples[0].fault, Fault::outside);
    size_t writes = 0;
    EXPECT_THROW((void)write(b, [&](auto) { ++writes; }), Invalid);
    EXPECT_EQ(writes, 0u);
}

TEST(YoloText, DiagnosticRecoveryAndBytePositions) {
    std::string text = "0 .5 .5 .1 .1\nbad 2\n1 .3 .4 .2 .2\n";
    auto off = text.find("bad");
    try {
        (void)read(source(text));
        FAIL();
    } catch (const Invalid &e) {
        EXPECT_EQ(e.issue.position, (Position{2, off, 5}));
        EXPECT_EQ(e.issue.fault, Fault::category);
    }
    std::vector<uint64_t> ids;
    auto report = scan(source(text), {}, 1, [&](auto &b) { ids.push_back(b.rows.at(0).category); });
    EXPECT_EQ(report.accepted, 2u);
    EXPECT_EQ(report.rejected, 1u);
    EXPECT_EQ(ids, (std::vector<uint64_t>{0, 1}));
    EXPECT_EQ(report.examples.front().position.offset, off);
    EXPECT_TRUE(read(source(" \n\t \r\n")).rows.empty());
}

TEST(YoloText, ExplicitQuadAndPoseGrammars) {
    auto s = source("3 0 0 1 0 1 1 0 1");
    EXPECT_EQ(read(s, {Task::obb}).points.size(), 4u);
    EXPECT_EQ(read(s, {Task::segment}).points.size(), 4u);
    EXPECT_THROW((void)read(s), Invalid);
    EXPECT_THROW((void)read(s, {Task::pose}), std::invalid_argument);
    auto p = read(source("7 .5 .5 .2 .4 0 0 0 1 1 2"), {Task::pose, 2, 3});
    EXPECT_EQ(p.third, (std::vector<double>{0, 2}));
    p.third[1] = .9;
    EXPECT_EQ(inspect(p).examples.at(0).fault, Fault::visibility);
    auto scored = read(source("7 .5 .5 .2 .4 0 0 .6 .75"), {Task::pose, 1, 3, true});
    EXPECT_EQ(scored.scores.at(0), .75);
    EXPECT_EQ(inspect(scored).invalid, 0u);
}

TEST(YoloText, ChunkBoundariesShortestDecimalsAndLimits) {
    std::string s = "\xef\xbb\xbf";
    s.append(32760, ' ');
    s += "9007199254740993 .5 .5 .25 .75";
    auto b = read(source(s));
    EXPECT_EQ(b.rows.at(0).category, 9007199254740993ULL);
    std::string text;
    auto n = write(b, [&](auto part) {
        text.append(reinterpret_cast<const char *>(part.data()), part.size());
    });
    EXPECT_EQ(text, "9007199254740993 0.5 0.5 0.25 0.75\n");
    EXPECT_EQ(n, text.size());
    EXPECT_THROW((void)read(source(s), {}, {.allow_bom = false}), Invalid);
    EXPECT_THROW((void)read(source(s), {}, {.line = 32768}), std::length_error);
    for (auto bad :
         {"-1 .5 .5 .2 .2", "0 inf 0 1 1", "0 .5 NaN .2 .3", "0 1e5000 1 1 1", "0 .5 .5 .2 .3 1"}) {
        EXPECT_THROW((void)read(source(bad)), Invalid);
    }
}

TEST(YoloText, FirstIssueIsIndependentOfBatchSizeAndStopIsObserved) {
    for (size_t batch : {1, 100}) {
        auto stats = scan(source("0 1 1 .8 .6\n-1 0 0 0 0\n"), {}, batch, {}, {.examples = 1});
        ASSERT_EQ(stats.examples.size(), 1u);
        EXPECT_EQ(stats.examples[0].position.line, 1u);
        EXPECT_EQ(stats.examples[0].fault, Fault::outside);
        EXPECT_EQ(stats.rejected, 1u);
    }
    std::stop_source stop;
    size_t calls = 0;
    EXPECT_THROW((void)scan(source("0 .5 .5 .2 .2\n0 .5 .5 .2 .2\n"), {}, 1,
                            [&](const Batch &) {
                                ++calls;
                                stop.request_stop();
                            },
                            {.stop = stop.get_token()}),
                 std::system_error);
    EXPECT_EQ(calls, 1u);
}

} // namespace didpix::fmt::yolo_txt

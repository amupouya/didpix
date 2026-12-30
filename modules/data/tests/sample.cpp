#include <didpix/data/sample.hpp>
#include <gtest/gtest.h>
#include <array>

namespace didpix::data {

TEST(Sample, PreservesQualifiedAliasesSlotsAndEvidenceAfterInputExpires) {
    auto create = [] {
        std::string alias("00\0a", 4);
        Slot left{.role = 1,
                  .state = Availability::available,
                  .asset = Version{4, 5},
                  .frame = 0,
                  .source = scene::Source{9, 1, 7}};
        Slot right{.role = 2, .state = Availability::missing, .source = scene::Source{9, 2, 7}};
        Slot slots[]{left, right};
        Document docs[]{{{0, 1}, 2}};
        Coverage cover[]{{0, ann::LabelFile::empty, ann::Examination::unseen},
                         {0, ann::LabelFile::present, ann::Examination::negative, Version{2, 3}}};
        Sample r{.ref = {{0, UINT64_MAX}, 0},
                 .alias = Alias{"camera", alias},
                 .locator = "clip",
                 .slots = slots,
                 .documents = docs,
                 .coverage = cover};
        Sample rows[]{r, r, r};
        rows[1].ref.key.id = 0;
        rows[2].ref.key.dataset = 1;
        slots[0].frame = 1;
        return Samples(rows);
    };
    auto batch = create();
    EXPECT_EQ(batch.rows()[0].ref.key.id, UINT64_MAX);
    EXPECT_EQ(batch.find({0, 0})->role(2)->state, Availability::missing);
    EXPECT_EQ(batch.find({0, 0})->role(1)->source->sample, 7u);
    EXPECT_EQ(batch.find({0, 0})->coverage[0].state, ann::Examination::unseen);
    EXPECT_EQ(batch.find({0, 0})->coverage[1].state, ann::Examination::negative);
    EXPECT_EQ(batch.resolve(0, {"camera", std::string_view("00\0a", 4)}),
              (std::vector<Key>{{0, 0}, {0, UINT64_MAX}}));
    EXPECT_TRUE(batch.resolve(0, {"camera", "a"}).empty());
    EXPECT_FALSE(batch.find({1, 0}));
}

TEST(Sample, BadMiddleRowsAndBoundedDiagnostics) {
    Slot bad{.role = 0, .extent = Extent{2, 0}};
    Label label{{1, {0, 0}}, 0};
    Sample rows[]{{{{1, 0}, 0}},
                  {.ref = {{1, 1}, 0}, .slots = {&bad, 1}},
                  {.ref = {{1, 2}, 1}, .labels = {&label, 1}},
                  {{{1, 0}, 4}}};
    auto r = inspect(rows, {.output = 2});
    EXPECT_EQ(r.examined, 4u);
    EXPECT_EQ(r.invalid, 3u);
    EXPECT_EQ(r.issues.size(), 2u);
    EXPECT_EQ(inspect(rows).issues[0].fault, Fault::extent);
    EXPECT_EQ(inspect(rows).issues[1].fault, Fault::label);
    EXPECT_EQ(inspect(rows).issues[2].fault, Fault::duplicate);
    EXPECT_THROW((void)Samples(rows), std::invalid_argument);
    EXPECT_THROW(validate_offsets(std::array<std::size_t, 4>{0, 4, 3, 5}, 5),
                 std::invalid_argument);
    EXPECT_NO_THROW(validate_offsets(std::array<std::size_t, 1>{0}, 0));
}

TEST(Sample, BoundsAndCancellation) {
    std::vector<Sample> rows(4096);
    for (std::size_t i = 0; i < rows.size(); ++i) {
        rows[i].ref = {{3, i}, 0};
    }
    Samples s(rows);
    EXPECT_EQ(s.find({3, 4095})->ref.revision, 0u);
    EXPECT_THROW(Samples(rows, Limits{.bytes = s.bytes() - 1}), std::length_error);
    std::stop_source stop;
    stop.request_stop();
    EXPECT_THROW((void)inspect(rows, {.stop = stop.get_token()}), Cancelled);
    std::size_t bytes = 0;
    EXPECT_THROW(Limits{}.charge(bytes, SIZE_MAX, 2), std::overflow_error);
    EXPECT_TRUE(inspect({}).valid());
}

TEST(Sample, TypedColumnsRejectStaleScopeAndWrongTypes) {
    Cell cells[]{{Subject{{{5, 3}, 2}}, Id{42}}};
    Column scores{{1, 4}, 0, {5, 9}, 2, cells};
    scores.validate({5, 9});
    EXPECT_EQ(std::get<Id>(scores.lookup(Subject{{{5, 3}, 2}})), 42u);
    EXPECT_EQ(scores.lookup(Subject{{{5, 3}, 1}}).index(), 0u);
    EXPECT_THROW(scores.validate({5, 10}), std::invalid_argument);
    cells[0].value = true;
    EXPECT_THROW(scores.validate({5, 9}), std::invalid_argument);
}

TEST(Sample, StreamingInspectionAndDistinctFrames) {
    Slot a{.role = 1, .asset = Version{8, 1}, .frame = 0}, b = a;
    b.frame = 1;
    Sample rows[]{{.ref = {{1, 2}, 1}, .slots = {&a, 1}}, {.ref = {{1, 3}, 1}, .slots = {&b, 1}}};
    EXPECT_TRUE(inspect(rows, {}, false).valid());
    Samples packed(rows);
    EXPECT_EQ(packed.rows()[1].slots[0].frame, 1u);
    b.interval = Window{1, 1};
    EXPECT_EQ(inspect(rows, {}, false).issues.front().row, 1u);
}

TEST(Sample, MillionKeysFitBoundedStreamingInspection) {
    constexpr std::size_t chunk = 2048, total = 1000000;
    std::vector<Sample> batch(chunk);
    std::size_t visited = 0, peak = 0;
    while (visited < total) {
        auto n = std::min(chunk, total - visited);
        for (std::size_t i = 0; i < n; ++i) {
            batch[i].ref = {{7, visited + i}, 1};
        }
        auto part = std::span<const Sample>(batch).first(n);
        auto report = inspect(part, {.rows = chunk, .bytes = 0, .output = 0}, false);
        ASSERT_TRUE(report.valid());
        ASSERT_EQ(report.examined, n);
        peak = std::max(peak, part.size_bytes());
        visited += n;
    }
    EXPECT_EQ(visited, total);
    EXPECT_EQ(peak, chunk * sizeof(Sample));
}

TEST(Sample, SortedInspectionNeedsNoPermutationAndKeepsDuplicateOrdinal) {
    const Sample rows[]{{{{1, 1}, 1}}, {{{1, 1}, 2}}, {{{1, 2}, 1}}, {{{1, 3}, 1}}};
    const auto checked = inspect(rows, {.bytes = sizeof(Issue)});
    ASSERT_EQ(checked.issues.size(), 1u);
    EXPECT_EQ(checked.issues.front().row, 1u);
    EXPECT_TRUE(inspect(rows, {.bytes = 0}, false).valid());
    const Sample mixed[]{rows[2], rows[0], rows[1], rows[3]};
    const auto reordered = inspect(mixed);
    ASSERT_EQ(reordered.issues.size(), 1u);
    EXPECT_EQ(reordered.issues.front().row, 2u);
}

} // namespace didpix::data

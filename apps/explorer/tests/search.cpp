#include <didpix/apps/explorer/search.hpp>
#include <didpix/media/image.hpp>
#include <gtest/gtest.h>
#include <algorithm>

namespace didpix::apps::explorer {

TEST(Search, ClassCountsDoNotDuplicateMultilabelObjects) {
    data::Document doc{{1, 1}, 2};
    data::Label labels[]{{{1, {3, 1}}, 5}, {{1, {6, 1}}, 5}, {{1, {3, 1}}, 7}};
    data::Coverage coverage{1, ann::LabelFile::present, ann::Examination::complete};
    data::Sample rows[]{{.ref = {{1, 1}, 1},
                         .documents = {&doc, 1},
                         .labels = labels,
                         .coverage = {&coverage, 1},
                         .labels_complete = true},
                        {{{1, 2}, 1}}};
    data::Snapshot s({{1, 1}}, rows);
    auto p = page(s, {.objects = {{2, 3}}, .label = 7});
    EXPECT_EQ(p.items.size(), 1u);
    EXPECT_EQ(p.unknown, 1u);
    auto all = gallery(page(s));
    EXPECT_EQ(all.objects.items().size(), 2u);
    EXPECT_EQ(all.distribution.occurrences, 3u);
    EXPECT_EQ(all.distribution.classes.at(0).samples, 1u);
    EXPECT_EQ(all.distribution.classes.at(0).objects, 2u);
    EXPECT_EQ(all.distribution.unknown, 1u);
    EXPECT_EQ(all.distribution.examinations[2], 1u);
    auto filtered = gallery(p, 7);
    ASSERT_EQ(filtered.objects.items().size(), 1u);
    EXPECT_EQ(filtered.objects.items().front().object->object.id, 3u);
}

TEST(Search, InvalidateOnlyChangedViewsAcrossRevisions) {
    data::Slot slots[]{
        {.role = 2, .state = data::Availability::available, .asset = data::Version{2, 1}},
        {.role = 4, .state = data::Availability::available, .asset = data::Version{4, 1}}};
    data::Sample row{.ref = {{1, 1}, 1}, .locator = "a", .slots = slots};
    data::Snapshot before({{1, 1}}, {&row, 1});
    row.locator = "b";
    row.ref.revision++;
    data::Snapshot rename({{1, 2}}, {&row, 1});
    EXPECT_TRUE(changes(before, rename).expired.empty());
    ++slots[1].asset->revision;
    ++row.ref.revision;
    auto delta = changes(rename, data::Snapshot({{1, 3}}, {&row, 1}));
    ASSERT_EQ(delta.expired.size(), 1u);
    EXPECT_EQ(delta.expired[0].role, 4u);
    EXPECT_EQ(delta.expired[0].sample.revision, 2u);
    EXPECT_TRUE(delta.differences.rows.at(0).differs(data::Aspect::asset));
}

TEST(Search, StableBoundedRankingAgreesWithFullSort) {
    std::vector<data::Subject> subjects;
    std::vector<Signature> rows;
    std::vector<Neighbor> reference;
    for (unsigned i = 512; i > 0; --i) {
        data::Subject s{{{1, i}, 1}};
        subjects.push_back(s);
        rows.push_back({s, {3, 1}, i});
        int bits = 0;
        for (auto x = i; x; x >>= 1) {
            bits += x & 1;
        }
        if (i != 1 && i != 2 && bits <= 5) {
            reference.push_back({bits, s});
        }
    }
    rows[0].hash = 0;
    reference.front().distance = 0;
    rows[510].hash.reset();
    std::ranges::sort(reference);
    reference.resize(23);
    data::Selection scope({1, 3}, data::Level::sample, subjects);
    Signature example{subjects.back(), {3, 1}, 0};
    auto result = similar(scope, example, rows, 23, 5, {.bytes = 23 * sizeof(Neighbor)});
    EXPECT_EQ(result.missing, 1u);
    EXPECT_EQ(result.candidates, reference);
    EXPECT_EQ(result.candidates.front().distance, 0);
    rows[200].profile.revision++;
    EXPECT_THROW((void)similar(scope, example, rows), std::invalid_argument);
    rows[200].profile = example.profile;
    rows[200].subject.sample.revision++;
    EXPECT_THROW((void)similar(scope, example, rows), std::invalid_argument);
}

TEST(Search, ConstantGrayImageHasZeroPerceptualHash) {
    media::Image input{{32, 32, img::Format::gray, img::DType::u8},
                       {img::DType::u8, {32, 32}, 1024}};
    std::ranges::fill(input.pixels.write().flat(), std::byte{0});
    EXPECT_EQ(signature({{{1, 1}, 1}}, {3, 1}, input.view()).hash, 0u);
}

} // namespace didpix::apps::explorer

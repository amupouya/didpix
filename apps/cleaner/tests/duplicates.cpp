#include <didpix/apps/cleaner/duplicates.hpp>
#include <gtest/gtest.h>
#include <algorithm>

namespace didpix::apps::cleaner {

TEST(Duplicates, BandSearchMatchesExhaustiveReference) {
    std::vector<Print> input;
    for (unsigned i = 0; i < 80; i++) {
        input.push_back({{{1, i}, 1}, (img::Hash(i) << 53) ^ (i * 31)});
    }
    auto hits = candidates(input, 7);
    size_t index = 0;
    for (auto &a : input) {
        for (auto &b : input) {
            if (a.ref >= b.ref || std::popcount(a.hash ^ b.hash) > 7) {
                continue;
            }
            ASSERT_LT(index, hits.size());
            EXPECT_EQ(hits[index].first, a.ref);
            EXPECT_EQ(hits[index++].second, b.ref);
        }
    }
    EXPECT_EQ(hits.size(), index);
    EXPECT_GT(index, 0u);
}

TEST(Duplicates, IndexedBandsPreserveOrderingAndChargeEveryCollision) {
    std::vector<Print> input;
    for (unsigned i = 0; i < 512; ++i) {
        input.push_back({{{1, 511 - i}, 1}, img::Hash(i / 2) * 0x9e3779b97f4a7c15ULL});
    }
    auto hits = candidates(input, 7);
    std::reverse(input.begin(), input.end());
    size_t expected = 0;
    for (auto &a : input) {
        for (auto &b : input) {
            int distance = std::popcount(a.hash ^ b.hash);
            if (a.ref >= b.ref || distance > 7) {
                continue;
            }
            ASSERT_LT(expected, hits.size());
            EXPECT_EQ(hits[expected].first, a.ref);
            EXPECT_EQ(hits[expected].second, b.ref);
            EXPECT_EQ(hits[expected++].distance, distance);
        }
    }
    EXPECT_EQ(expected, hits.size());
    EXPECT_THROW((void)candidates(input, 7, 256), std::length_error);
    input.back().ref.key = input.front().ref.key;
    EXPECT_THROW((void)candidates(input, 7), std::invalid_argument);
}

TEST(Duplicates, HashCollisionNeedsPixelVerification) {
    unsigned char p[]{0, 0, 1, 255};
    auto view = [&](int i) {
        return img::View(
            {std::as_bytes(std::span(p + i, 1)), img::DType::u8, tensor::Layout({1, 1})},
            img::Format::gray);
    };
    std::vector<Print> prints;
    std::vector<data::Ref> refs;
    for (unsigned i = 0; i < 4; i++) {
        refs.push_back({{1, i}, 1});
        prints.push_back(fingerprint(refs.back(), view(i)));
    }
    auto pairs = candidates(prints, 0);
    ASSERT_EQ(pairs.size(), 6u);
    std::vector<Comparison> evidence;
    for (auto p : pairs) {
        evidence.push_back(compare(p, view(p.first.key.id), view(p.second.key.id)));
    }
    EXPECT_EQ(evidence[0].match, Match::exact);
    EXPECT_EQ(evidence[1].match, Match::near);
    EXPECT_EQ(evidence[2].match, Match::different);
    EXPECT_EQ(groups(refs, evidence).leader(refs[2]), refs[2]);
    EXPECT_EQ(groups(refs, evidence, true).leader(refs[2]), refs[0]);
    EXPECT_THROW((void)candidates(prints, 0, 2), std::length_error);
    EXPECT_THROW((void)candidates(prints, 64), std::invalid_argument);
    prints[1].ref = refs[0];
    EXPECT_THROW((void)candidates(prints), std::invalid_argument);
}

} // namespace didpix::apps::cleaner

#include <didpix/ann/policy.hpp>
#include <gtest/gtest.h>
#include <array>
#include <stdexcept>

namespace didpix::ann {

TEST(Policy, ReplayTwelveBoxCropAgainstTwoVersions) {
    const Schema schema(1, {{2, "car"}});
    Policy a(7, schema, {{2, Action::drop, .5}}), b(8, schema, {{2, Action::drop, .25}});
    std::vector<Measurement> batch;
    batch.reserve(12);
    for (std::uint64_t i = 0; i < 12; ++i) {
        batch.push_back({100 + i, 2, i % 3 == 0 ? .25 : .5});
    }
    auto results = a.evaluate(1, batch, 12);
    std::vector<std::uint64_t> removed;
    for (auto &d : results) {
        if (d.action == Action::drop) {
            removed.push_back(d.object);
        }
    }
    EXPECT_EQ(removed, (std::vector<std::uint64_t>{100, 103, 106, 109}));
    for (auto &d : b.evaluate(1, batch, 12)) {
        EXPECT_EQ(d.action, Action::keep);
    }
    EXPECT_EQ(a.decide({1, 2}).action, Action::review);
    EXPECT_THROW((void)b.evaluate(2, batch, 12), std::invalid_argument);
    EXPECT_THROW((void)b.evaluate(1, batch, 11), std::length_error);
    EXPECT_THROW((void)a.decide({1, 2, 1.5}), std::invalid_argument);
}

TEST(Policy, PartsNeighborsAndMissingEvidence) {
    Class car{1, "car"};
    car.required_parts = {2};
    const Policy p(5, Schema(1, {car, {2, "wheel"}, {3, "driver"}}),
                   {{1, Action::ignore, {}, 2., .4, true, {3}}});
    const ClassId parts[]{2}, neighbors[]{3};
    Measurement m{9, 1, {}, 2., .4};
    EXPECT_EQ(p.decide(m).reason, Reason::missing);
    m.parts = std::span<const ClassId>{};
    m.neighbors = std::span<const ClassId>{};
    EXPECT_EQ(p.decide(m).related, 2u);
    m.parts = parts;
    EXPECT_EQ(p.decide(m).reason, Reason::cooccurrence);
    m.neighbors = neighbors;
    EXPECT_EQ(p.decide(m).action, Action::keep);
    m.overlap = .41;
    EXPECT_EQ(p.decide(m).reason, Reason::overlap);
    m.size = 0.;
    EXPECT_EQ(p.decide(m).reason, Reason::size);
}

TEST(Policy, MirrorSparseLandmarks) {
    Skeleton s({{9, "left", 1}, {1, "right", 9}, {4, "middle"}});
    EXPECT_EQ(mirror(s, std::array<LandmarkId, 2>{4, 1}), (std::vector<LandmarkId>{4, 9}));
}

} // namespace didpix::ann

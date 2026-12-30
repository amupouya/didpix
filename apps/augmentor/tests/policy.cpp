#include <didpix/apps/augmentor/policy.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::augmentor {

TEST(Policy, FourMissingObjectsAndTwoRecoveriesWithoutResampling) {
    std::array<std::byte, 12000> pixels{};
    Original o{{{1, 5}, 3},
               img::View({pixels, img::DType::u8, tensor::Layout({120, 100})}, img::Format::gray)};
    Recipe recipe({1, 7}, {{13, {{Crop{30, 120, pipe::Window{0, 0, 30, 120}}}}}});
    Sample sample(recipe, o.source(), {42});
    Workspace w;
    auto image = w.render(Replay(sample, o.source()), o);
    std::vector<ann::Attachment> objects;
    double left[]{2, 4, 6, 8, 10, 12, 14, 16, 24, 26, 28, 30};
    for (size_t i = 0; i < 12; ++i) {
        objects.push_back(
            {i + 1, {i + 1, 3}, 4, {5}, geo::XYXY{left[i], 10. * i, left[i] + 10, 10. * i + 10}});
    }
    std::vector<pipe::Label> input;
    for (auto &object : objects) {
        input.push_back({{5, 3}, object, 2});
    }
    auto evidence = labels(image, input);
    ann::Schema schema(1, {{2, "car"}});
    auto dropped = [&](double min, unsigned version) {
        auto a = assess(evidence, 1, ann::Policy(version, schema, {{2, ann::Action::drop, min}}));
        std::vector<data::Id> ids;
        for (auto &row : a.rows) {
            if (row.dropped()) {
                ids.push_back(row.witness.object.id);
                EXPECT_EQ(row.stage, 13);
            }
        }
        EXPECT_TRUE(a.rows.back().lost);
        EXPECT_EQ(a.stages, (std::vector<data::Id>{13}));
        EXPECT_EQ(a.rows[10].decision.reason, ann::Reason::visibility);
        return ids;
    };
    EXPECT_EQ(dropped(.7, 1), (std::vector<data::Id>{9, 10, 11, 12}));
    EXPECT_EQ(dropped(.4, 2), (std::vector<data::Id>{11, 12}));
    EXPECT_EQ(evidence.events[9].visibility, .4);
    EXPECT_EQ(evidence.events[9].box, (geo::XYXY{26, 90, 30, 100}));
    EXPECT_EQ(sample.record().choices()[0].draws.size(), 3u);
}

TEST(Policy, MissingEvidenceAndStaleSchema) {
    ann::Schema schema(1, {{2, "car"}});
    ann::Policy p(7, schema, {{2, ann::Action::drop, .5}});
    Evidence e{{{}, 10, 10, img::Format::gray},
               {},
               {},
               {{}},
               {{{{{}, {8, 1}, 2, 1, 2, {}}}, geo::XYXY{1, 1, 3, 3}}},
               {{7, 0, false, {}, {}, {}}}};
    auto a = assess(e, 1, p);
    EXPECT_EQ(a.rows[0].decision.action, ann::Action::review);
    EXPECT_THROW((void)assess(e, 2, p), std::invalid_argument);
    EXPECT_THROW((void)assess(e, 1, p, {.output = 0}), std::length_error);
}

TEST(Policy, StrongerLaterActionWinsAndCannotBeUndoneByARecovery) {
    ann::Schema schema(1, {{2, "car"}});
    Evidence e{{{}, 10, 10, img::Format::gray},
               {},
               {},
               {{}},
               {{{{{}, {8, 1}, 2, 1, 2, {}}}, geo::XYXY{1, 1, 3, 3}}},
               {{1, 0, false, 1., 4., {}},
                {2, 0, false, .25, 1., {}},
                {3, 0, false, {}, 1., {}},
                {4, 0, false, 1., 4., {}}}};
    auto ignored = assess(e, 1, ann::Policy(1, schema, {{2, ann::Action::ignore, .5}}));
    EXPECT_EQ(ignored.rows.at(0).stage, 3u);
    EXPECT_EQ(ignored.rows.at(0).decision.action, ann::Action::review);
    auto dropped = assess(e, 1, ann::Policy(2, schema, {{2, ann::Action::drop, .5}}));
    EXPECT_EQ(dropped.rows.at(0).stage, 2u);
    EXPECT_TRUE(dropped.rows.at(0).dropped());
    auto reviewed = assess(e, 1, ann::Policy(3, schema, {{2, ann::Action::review, .5}}));
    EXPECT_EQ(reviewed.rows.at(0).stage, 2u);
}
} // namespace didpix::apps::augmentor

#include <didpix/apps/debugger/object.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::debugger {

TEST(Object, FirstChangeOnEachBranchAndSeparateFirstDrop) {
    pipe::Element id{{3, 1}, 7};
    Capture c(Session({}, {{5, {{9, 3}, 1}}}));
    c.record({1, {}, 0, {{{}, 5}}, {}, {{id, pipe::Change::unchanged}}});
    c.record({2, {}, 0, {{1, 0}}, {}, {{id, pipe::Change::moved}}});
    c.record({3, {}, 0, {{1, 0}}, {}, {{id, pipe::Change::clipped, .5}}});
    c.record({4,
              {},
              0,
              {{2, 0}, {3, 0}},
              {},
              {{id, pipe::Change::dropped, .2, 9, "minimum visibility"}}});
    Timeline t(std::move(c));
    auto h = history(t, id);
    ASSERT_EQ(h.observations.size(), 4u);
    EXPECT_FALSE(h.incomplete);
    EXPECT_TRUE(h.observations[1].first);
    EXPECT_TRUE(h.observations[2].first);
    EXPECT_FALSE(h.observations[3].first);
    auto drop = history(t, id, Port{4}, pipe::Change::dropped);
    EXPECT_TRUE(drop.observations.back().first);
    EXPECT_EQ(drop.source.key.dataset, 9u);
}

TEST(Object, MissingPredecessorCannotEstablishCause) {
    pipe::Element id{{3, 1}, 7};
    Capture c(Session({}, {{5, {{9, 3}, 1}}}));
    c.record({4, {}, 0, {{2, 0}}, {}, {{id, pipe::Change::dropped}}});
    Timeline t(std::move(c));
    auto h = history(t, id);
    EXPECT_TRUE(h.incomplete);
    EXPECT_TRUE(h.observations[0].uncertain);
    EXPECT_TRUE(history(t, {{3, 1}, 99}).incomplete);
    EXPECT_THROW((void)history(t, {{3, 2}, 7}), std::invalid_argument);
}

TEST(Object, OrphanedFinalRecordIsNotAProvenFirstCause) {
    pipe::Element id{{3, 1}, 7};
    Capture c(Session({}, {{5, {{9, 3}, 1}}}));
    c.record({4, {}, 0, {}, {}, {{id, pipe::Change::dropped}}});
    auto h = history(Timeline(std::move(c)), id);
    ASSERT_TRUE(h.incomplete);
    EXPECT_TRUE(h.observations.front().uncertain);
}

TEST(Object, SourceOnAnotherInputDoesNotEstablishCause) {
    pipe::Element id{{3, 1}, 7};
    Capture c(Session({}, {{5, {{9, 3}, 1}}, {6, {{9, 4}, 1}}}));
    c.record({4, {}, 0, {{{}, 6}}, {}, {{id, pipe::Change::dropped}}});
    auto h = history(Timeline(std::move(c)), id);
    ASSERT_TRUE(h.incomplete);
    EXPECT_TRUE(h.observations.at(0).uncertain);
}

} // namespace didpix::apps::debugger

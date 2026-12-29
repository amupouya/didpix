#include <didpix/fmt/profile.hpp>
#include <gtest/gtest.h>
#include <algorithm>
#include <system_error>

namespace didpix::fmt {

namespace {

Profile example(std::string task) {
    return {{"example.lab", "1", "rows", "image", std::move(task)}, "normalized", "edges"};
}

const auto polygon = example("polygon"), box = example("obb");

} // namespace

TEST(Profile, IndependentDirectionsAndUnavailableCodec) {
    auto p = example("new-task");
    p.available = false;
    p.operations[1] = {Status::verified, {}, "fixture-v1", {"class", "points"}, {"shape"}};
    p.operations[2] = {Status::partial, "no holes", "fixture-v1"};
    Profiles index({p});
    auto found = index.find(p.key);
    ASSERT_NE(found, nullptr);
    EXPECT_EQ(found->describe(Operation::read).fields.size(), 2u);
    EXPECT_EQ(found->describe(Operation::write).status, Status::partial);
    EXPECT_EQ(found->describe(Operation::round_trip).status, Status::untested);
    Evidence fact{p.key, Signal::structure, 1, 7, "marker"};
    auto result = index.match({&fact, 1}, true);
    EXPECT_EQ(result.state, Resolution::unique);
    EXPECT_FALSE(result.candidates.at(0).available);
    EXPECT_EQ(result.witnesses.at(0), 0u);
}

TEST(Profile, AmbiguousQuadNeedsContext) {
    Profiles index({polygon, box});
    Evidence facts[]{{box.key, Signal::structure, 1, 0, "four corners"},
                     {polygon.key, Signal::structure, 1, 0, "four vertices"}};
    auto both = index.match(facts, true);
    EXPECT_EQ(both.state, Resolution::ambiguous);
    std::ranges::reverse(facts);
    EXPECT_EQ(both.candidates, index.match(facts, true).candidates);
    EXPECT_EQ(index.match(facts, true, box.key).state, Resolution::unique);
    EXPECT_EQ(index.match(facts, false, box.key).state, Resolution::insufficient);
    facts[0].signal = Signal::contradicts;
    auto only = index.match(facts, true);
    EXPECT_EQ(only.state, Resolution::unique);
    EXPECT_EQ(only.candidates.at(0).key, box.key);
    EXPECT_EQ(index.match(facts, true, polygon.key).state, Resolution::conflicting);
}

TEST(Profile, WeakMissingAndConflictingVersions) {
    auto newer = box;
    newer.key.version = "2";
    Profiles index({box, newer});
    EXPECT_EQ(index.match({}, true).state, Resolution::unknown);
    EXPECT_EQ(index.match({}, false).state, Resolution::insufficient);
    Evidence facts[]{{box.key, Signal::hint, 4, 0, ".txt"},
                     {box.key, Signal::missing, 4, 0, "task"},
                     {newer.key, Signal::contradicts, 4, 2, "version"}};
    EXPECT_EQ(index.match(facts, true).state, Resolution::insufficient);
    facts[0].signal = Signal::structure;
    EXPECT_EQ(index.match(facts, true).state, Resolution::insufficient);
    facts[1].signal = Signal::contradicts;
    EXPECT_EQ(index.match(facts, true).state, Resolution::conflicting);
}

TEST(Profile, InvalidDescriptorsAndProbeLimits) {
    EXPECT_THROW((void)Profiles({box, box}), std::invalid_argument);
    auto bad = box;
    bad.operations[2].status = Status::verified;
    EXPECT_THROW((void)Profiles({bad}), std::invalid_argument);
    bad.operations[2] = {Status::partial, "", "evidence"};
    EXPECT_THROW((void)Profiles({bad}), std::invalid_argument);
    Profiles index({box});
    std::vector<Evidence> facts(4097, {box.key, Signal::structure, 0, 0, "row"});
    EXPECT_EQ(index.match(facts, true).witnesses.size(), 4097u);
    EXPECT_THROW((void)index.match(facts, true, {}, {.observations = 4096}), std::length_error);
    EXPECT_THROW((void)index.match(facts, true, {}, {.candidates = 0}), std::length_error);
    std::stop_source stop;
    stop.request_stop();
    EXPECT_THROW((void)index.match(facts, true, {}, {.stop = stop.get_token()}), std::system_error);
}

} // namespace didpix::fmt

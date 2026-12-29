#include <didpix/pipe/replay.hpp>
#include <gtest/gtest.h>
#include <system_error>

namespace didpix::pipe {

namespace {

const RunKey key{4,
                 42,
                 17,
                 0,
                 false,
                 1,
                 "cpu",
                 0,
                 {{0, 5, 6, {120, 100}, {Kind::image, "HW", "u8"}, 3}},
                 {{9, {8, 1}, 11, {{0, DrawKind::crop}}}, {10, {5, 1}, 7, {{1, DrawKind::gate}}}}};

std::vector<Resolved> observations() {
    return {{9, false, {{scope(key, 9, 0), CropChoice{Window{0, 0, 30, 120}, 1, false}}}},
            {10, true, {{scope(key, 10, 1), false}}}};
}

} // namespace

TEST(Replay, ConcreteChoicesPermitPolicyOnlyChanges) {
    Recording record(key, observations());
    EXPECT_EQ(record.match(key).indices[0], 0u);
    EXPECT_THROW((void)record.match(key, ReplayMode::exact, {.draws = 1}), std::length_error);
    EXPECT_THROW((void)record.match(key, ReplayMode::policy, {.stages = 1}), std::length_error);
    auto next = key;
    ++next.policy;
    EXPECT_THROW((void)record.match(next), std::invalid_argument);
    auto matches = record.match(next, ReplayMode::policy);
    EXPECT_FALSE(matches.derived);
    const auto &crop = record.choices()[*matches.indices[0]].draws.front();
    EXPECT_EQ(std::get<CropChoice>(crop.value).window, (Window{0, 0, 30, 120}));
    EXPECT_TRUE(record.choices()[*matches.indices[1]].skipped);
}

TEST(Replay, ChangesToGeometryOrInputsRequireAFork) {
    const Recording recording(key, observations());
    auto next = key;
    ++next.stages[0].settings;
    EXPECT_THROW((void)recording.match(next, ReplayMode::policy), std::invalid_argument);
    ++next.recipe;
    auto fork = recording.match(next, ReplayMode::fork);
    EXPECT_TRUE(fork.derived);
    EXPECT_FALSE(fork.indices[0]);
    EXPECT_EQ(fork.indices[1], 1u);
    next = key;
    ++next.inputs[0].shape[1];
    EXPECT_THROW((void)recording.match(next), std::invalid_argument);
    const auto changed = recording.match(next, ReplayMode::fork);
    EXPECT_FALSE(changed.indices[1]);
    next = key;
    ++next.inputs[0].revision;
    EXPECT_THROW((void)recording.match(next), std::invalid_argument);
    next = key;
    next.inputs[0].calibration = 7;
    EXPECT_THROW((void)recording.match(next), std::invalid_argument);
    next = key;
    ++next.stages[1].operation.version;
    EXPECT_THROW((void)recording.match(next), std::invalid_argument);
    next = key;
    next.backend = "other";
    EXPECT_THROW((void)recording.match(next), std::invalid_argument);
}

TEST(Replay, RejectMissingWronglyTypedAndMisScopedEvidence) {
    auto observed = observations();
    observed[0].draws.clear();
    EXPECT_THROW((void)Recording(key, observed), std::invalid_argument);
    observed = observations();
    observed[0].draws[0].value = true;
    EXPECT_THROW((void)Recording(key, observed), std::invalid_argument);
    observed = observations();
    ++observed[1].draws[0].scope.subject;
    EXPECT_THROW((void)Recording(key, observed), std::invalid_argument);
    EXPECT_THROW((void)Recording(key, observations(), {.draws = 1}), std::length_error);
    std::stop_source stop;
    stop.request_stop();
    EXPECT_THROW((void)Recording(key, observations(), {.stop = stop.get_token()}),
                 std::system_error);
}

TEST(Replay, SelectedOrderMustMatchGraph) {
    const auto type = key.inputs[0].type;
    Graph graph({4,
                 {{0, "input", type}},
                 {{9, {8, 1}, {{0, type}}, {{0, type}}}, {10, {5, 1}, {{0, type}}, {{0, type}}}},
                 {{{{}, 0}, 9, 0}, {{9, 0}, 10, 0}},
                 {{0, "result", {10, 0}}}});
    const auto selected = graph.select(std::array<Id, 1>{0});
    EXPECT_NO_THROW(validate(graph, selected, key));
    auto changed = key;
    std::swap(changed.stages[0], changed.stages[1]);
    EXPECT_THROW(validate(graph, selected, changed), std::invalid_argument);
}

} // namespace didpix::pipe

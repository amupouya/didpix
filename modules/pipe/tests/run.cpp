#include <didpix/pipe/run.hpp>
#include <gtest/gtest.h>
#include <algorithm>
#include <cstring>

namespace didpix::pipe {

namespace {

const Type scalar{Kind::scalar, "", "u8"};
const Layout byte{{}, 1};
const std::array<Id, 1> wanted{0};
const RunKey key{1,
                 2,
                 3,
                 4,
                 false,
                 5,
                 "cpu",
                 0,
                 {{0, 3, 1, {}, scalar}},
                 {{0, {2, 1}, 1, {}}, {1, {2, 1}, 1, {}}, {2, {2, 1}, 1, {}}}};

Runner fork(Kernel first) {
    auto node = [](Id id) {
        return Node{id, {2, 1}, {{0, scalar}}, {{0, scalar}}, true, {{0, 0}}};
    };
    Graph graph({1,
                 {{0, "raw", scalar}},
                 {node(0), node(1), node(2), node(3)},
                 {{{{}, 0}, 0, 0}, {{0, 0}, 1, 0}, {{0, 0}, 2, 0}, {{0, 0}, 3, 0}},
                 {{0, "left", {1, 0}}, {1, "right", {2, 0}}, {2, "unrequested", {3, 0}}}});
    const std::array<Id, 2> outputs{0, 1};
    Plan plan(std::move(graph), {byte},
              {{0, {2, 1}, {byte}, 4}, {1, {2, 1}, {byte}}, {2, {2, 1}, {byte}}}, outputs);
    auto increment = [](Call call) {
        call.outputs[0].bytes[0] = std::byte(std::to_integer<int>(call.inputs[0].bytes[0]) + 1);
    };
    return Runner(
        std::move(plan),
        {{1, {2, 1}, 1, increment}, {0, {2, 1}, 1, std::move(first)}, {2, {2, 1}, 1, increment}});
}

} // namespace

TEST(Run, ReuseOnlyPrivateBlocksAcrossSuccessAndFailure) {
    Workspace workspace;
    const Recording record(key, {{0, false, {}}, {1, false, {}}, {2, false, {}}});
    const std::array input{std::byte{3}};
    const std::array feeds{Feed{0, {3, 1}, byte, input}};
    const std::byte *scratch = nullptr, *intermediate = nullptr;
    size_t calls = 0;
    auto runner = fork([&](Call call) {
        if (calls == 0) {
            scratch = call.scratch.data();
            intermediate = call.outputs[0].bytes.data();
        }
        EXPECT_EQ(call.scratch.data(), scratch);
        EXPECT_EQ(call.outputs[0].bytes.data(), intermediate);
        EXPECT_EQ(call.scratch[0], std::byte{});
        EXPECT_EQ(call.outputs[0].bytes[0], std::byte{});
        call.scratch[0] = std::byte{42};
        call.outputs[0].bytes[0] = std::byte(++calls);
        if (calls == 2) {
            throw std::runtime_error("Partial stage");
        }
    });
    const auto first = runner.run_with(workspace, feeds, key, record);
    EXPECT_THROW((void)runner.run_with(workspace, feeds, key, record), RunError);
    const auto last = runner.run_with(workspace, feeds, key, record);
    EXPECT_EQ(first.outputs[0].bytes()[0], std::byte{2});
    EXPECT_EQ(last.outputs[0].bytes()[0], std::byte{4});
    EXPECT_NE(first.outputs[0].storage, last.outputs[0].storage);
}

TEST(Run, ReentrantUseIsRejectedWithoutPoisoningTheWorker) {
    Workspace workspace;
    const Recording record(key, {{0, false, {}}, {1, false, {}}, {2, false, {}}});
    const std::array input{std::byte{3}};
    const std::array feeds{Feed{0, {3, 1}, byte, input}};
    const auto other = fork([](Call) { FAIL(); });
    const auto runner = fork([&](Call call) {
        EXPECT_THROW((void)other.run_with(workspace, feeds, key, record), std::logic_error);
        call.outputs[0].bytes[0] = std::byte{9};
    });
    for (int i = 0; i < 2; ++i) {
        auto result = runner.run_with(workspace, feeds, key, record);
        EXPECT_EQ(result.outputs[1].bytes()[0], std::byte{10});
    }
}

TEST(Run, SharedStageExecutesOnceAndSkippedBranchUsesExplicitBypass) {
    int calls = 0;
    auto runner = fork([&](Call call) {
        ++calls;
        EXPECT_EQ(call.scratch.size(), 4u);
        call.outputs[0].bytes[0] = std::byte{10};
    });
    const Recording record(key, {{0, false, {}}, {1, true, {}}, {2, false, {}}});
    std::array input{std::byte{3}};
    const std::array feeds{Feed{0, {3, 1}, byte, input}};
    auto result = runner.run(feeds, key, record, ReplayMode::exact,
                             {.mode = TraceMode::all, .capture_bytes = 3});
    EXPECT_EQ(calls, 1);
    EXPECT_EQ(result.outputs.size(), 2u);
    EXPECT_EQ(result.stages[1].status, Status::skipped);
    EXPECT_EQ(result.outputs[0].bytes()[0], std::byte{10});
    EXPECT_EQ(result.outputs[1].bytes()[0], std::byte{11});
    EXPECT_EQ(result.trace.entries().size(), 3u);
    EXPECT_EQ(result.trace.entries()[2].event.inputs[0], (Wire{0, 0}));
    EXPECT_EQ(result.trace.entries()[0].event.sources[0], (Origin{3, 1}));
}

TEST(Run, SamplingAndSkipPolicyAreNeverCalledDuringReplay) {
    auto runner = fork([](Call) { FAIL() << "Skipped stage ran"; });
    auto request = key;
    request.stages.front().draws = {{42, DrawKind::gate}};
    int samples = 0, checks = 0;
    auto recording = runner.resolve(
        request,
        [&](const StageKey &, DrawSpec spec, Sampler &rng) {
            ++samples;
            EXPECT_EQ(spec.id, 42u);
            return rng.gate(0);
        },
        [&](const StageKey &, std::span<const Draw> draws) {
            ++checks;
            return !draws.empty() && !std::get<bool>(draws.front().value);
        });
    const std::array data{std::byte{6}};
    const std::array feeds{Feed{0, {3, 1}, byte, data}};
    for (int i = 0; i < 2; ++i) {
        auto result = runner.run(feeds, request, recording);
        EXPECT_EQ(result.outputs[0].bytes()[0], std::byte{7});
    }
    EXPECT_EQ(samples, 1);
    EXPECT_EQ(checks, 3);
}

TEST(Run, BypassUsesPortIdentitiesAcrossDifferentDeclarationOrders) {
    const Node node{8,
                    {1, 2},
                    {{0, scalar}, {1, scalar}},
                    {{10, scalar}, {11, scalar}},
                    true,
                    {{11, 1}, {10, 0}}};
    Graph graph({3,
                 {{2, "first", scalar}, {3, "second", scalar}},
                 {node},
                 {{{{}, 3}, 8, 1}, {{{}, 2}, 8, 0}},
                 {{0, "first", {8, 10}}, {1, "second", {8, 11}}}});
    Plan plan(std::move(graph), {byte, byte}, {{8, {1, 2}, {byte, byte}}}, std::array<Id, 2>{0, 1});
    Runner runner(std::move(plan), {{8, {1, 2}, 0, [](Call) { FAIL(); }}});
    const RunKey request{3,
                         0,
                         0,
                         0,
                         false,
                         0,
                         "cpu",
                         0,
                         {{2, 8, 1, {}, scalar}, {3, 9, 1, {}, scalar}},
                         {{8, {1, 2}, 0, {}}}};
    const Recording record(request, {{8, true, {}}});
    const std::array a{std::byte{17}}, b{std::byte{31}};
    const std::array feeds{Feed{2, {8, 1}, byte, a}, Feed{3, {9, 1}, byte, b}};
    auto result = runner.run(feeds, request, record);
    EXPECT_EQ(result.outputs.at(0).bytes()[0], a[0]);
    EXPECT_EQ(result.outputs.at(1).bytes()[0], b[0]);
}

TEST(Run, TerminalStorageDoesNotPinTheLargestIntermediate) {
    auto node = [](Id id) { return Node{id, {2, 1}, {{0, scalar}}, {{0, scalar}}}; };
    Graph graph({1,
                 {{0, "source", scalar}},
                 {node(0), node(1), node(2)},
                 {{{{}, 0}, 0, 0}, {{0, 0}, 1, 0}, {{1, 0}, 2, 0}},
                 {{0, "score", {2, 0}}, {1, "alias", {2, 0}}}});
    constexpr size_t large = 1u << 20;
    const std::vector<Descriptor> stages{
        {0, {2, 1}, {{{large}, 1}}}, {1, {2, 1}, {byte}}, {2, {2, 1}, {byte}}};
    const std::array<Id, 2> names{0, 1};
    Plan plan(std::move(graph), {byte}, stages, names, {.bytes = large + 1, .retained = 1});
    EXPECT_EQ(plan.retained(), 1u);
    EXPECT_EQ(plan.reserved(), large + 1);
    auto write = [](Call call) {
        std::ranges::fill(call.outputs[0].bytes, call.inputs[0].bytes.front());
    };
    Runner runner(std::move(plan),
                  {{0, {2, 1}, 1, write}, {1, {2, 1}, 1, write}, {2, {2, 1}, 1, write}});
    const auto record = runner.resolve(key, {});
    Workspace workspace;
    std::vector<Result> retained;
    for (unsigned i = 0; i < 8; ++i) {
        const std::array input{std::byte(i + 1)};
        const std::array feeds{Feed{0, {3, 1}, byte, input}};
        retained.push_back(runner.run_with(workspace, feeds, key, record));
    }
    for (size_t i = 0; i < retained.size(); ++i) {
        const auto &outputs = retained[i].outputs;
        ASSERT_EQ(outputs.size(), 2u);
        EXPECT_EQ(outputs[0].storage, outputs[1].storage);
        EXPECT_EQ(outputs[0].bytes().front(), std::byte(i + 1));
        EXPECT_EQ(outputs[0].storage->capacity(), std::vector<std::byte>(1).capacity());
    }
}

TEST(Run, DynamicOutputsExposeOnlyTheProducedPrefix) {
    Graph graph({1,
                 {{0, "source", scalar}},
                 {{0, {2, 1}, {{0, scalar}}, {{0, scalar}}}},
                 {{{{}, 0}, 0, 0}},
                 {{0, "short", {0, 0}}}});
    Plan plan(std::move(graph), {byte}, {{0, {2, 1}, {{{16}, 1, true}}}}, wanted);
    Runner runner(std::move(plan), {{0, {2, 1}, 1, [](Call call) {
                                         call.outputs[0].layout = {{1}, 1};
                                         call.outputs[0].bytes[0] = std::byte{42};
                                     }}});
    auto request = key;
    request.stages.resize(1);
    const auto record = runner.resolve(request, {});
    const std::array data{std::byte{7}};
    const std::array feeds{Feed{0, {3, 1}, byte, data}};
    auto result = runner.run(feeds, request, record);
    auto &output = result.outputs.at(0);
    EXPECT_EQ(output.storage->size(), 1u);
    EXPECT_EQ(output.bytes()[0], std::byte{42});
    output.layout.shape[0] = 2;
    EXPECT_THROW((void)output.bytes(), std::invalid_argument);
}

TEST(Run, InputMismatchFailsBeforeAnyKernel) {
    int calls = 0;
    auto runner = fork([&](Call) { ++calls; });
    Recording record(key, {{0, false, {}}, {1, false, {}}, {2, false, {}}});
    std::array data{std::byte{1}};
    const std::array feeds{Feed{0, {3, 2}, byte, data}};
    EXPECT_THROW((void)runner.run(feeds, key, record), std::invalid_argument);
    EXPECT_EQ(calls, 0);
}

TEST(Run, FailureOrCancellationCannotPublishPartialResults) {
    const Recording record(key, {{0, false, {}}, {1, false, {}}, {2, false, {}}});
    std::array data{std::byte{1}};
    const std::array feeds{Feed{0, {3, 1}, byte, data}};
    for (bool cancel : {true, false}) {
        std::stop_source stop;
        auto runner = fork([&](Call call) {
            if (cancel) {
                stop.request_stop();
            } else {
                call.outputs.front().layout.shape = {2};
            }
        });
        try {
            (void)runner.run(feeds, key, record, ReplayMode::exact, {}, stop.get_token());
            FAIL();
        } catch (const RunError &error) {
            EXPECT_EQ(error.stages.at(0).status, cancel ? Status::cancelled : Status::failed);
            EXPECT_EQ(error.stages.at(1).status, Status::pending);
        }
    }
}

TEST(Run, DisabledNodeReturnsOwnedIdentity) {
    Node disabled{1, {5, 2}, {{0, scalar}}, {{0, scalar}}, false, {{0, 0}}};
    Graph graph(
        {1, {{0, "source", scalar}}, {disabled}, {{{{}, 0}, 1, 0}}, {{0, "identity", {1, 0}}}});
    Runner runner(Plan(std::move(graph), {byte}, {}, wanted), {});
    auto identity = key;
    identity.stages.clear();
    Recording record(identity, {});
    std::array bytes{std::byte{9}};
    auto result = runner.run(std::array{Feed{0, {3, 1}, byte, bytes}}, identity, record);
    bytes[0] = std::byte{0};
    EXPECT_EQ(result.outputs.front().bytes()[0], std::byte{9});
    EXPECT_TRUE(result.stages.empty());
}

TEST(Run, PackedPointsSupportUnalignedSources) {
    const Layout layout{{1, 3}, sizeof(double)};
    const geo::Point3 point{1, 2, 3};
    std::array<std::byte, sizeof(point) + 1> bytes;
    std::memcpy(bytes.data() + 1, &point, sizeof(point));
    std::array<std::byte, sizeof(point)> output;
    std::array read{Read{0, layout, std::span(bytes).subspan(1)}};
    std::array write{Write{0, layout, output}};
    point_kernel({Motion::reframe, {1, {1, 2}, geo::Pose({1}, {2}, {}, {4, 5, 6})}})(
        {read, write, {}, {0, false, {}}, {}});
    geo::Point3 result{};
    std::memcpy(&result, output.data(), sizeof(result));
    EXPECT_EQ(result, (geo::Point3{5, 7, 9}));
    read[0].bytes = read[0].bytes.first(1);
    auto move = point_kernel({Motion::reframe, {1, {1, 2}, geo::Pose({1}, {2})}});
    EXPECT_THROW(move({read, write, {}, {0, false, {}}, {}}), std::invalid_argument);
}

} // namespace didpix::pipe

#include <didpix/model/batch.hpp>
#include <gtest/gtest.h>
#include <algorithm>

namespace didpix::model {
namespace {
Artifact fixture(const char *name = "affine.onnx") {
    return Artifact(
        io::Reader(io::File(std::filesystem::path(__FILE__).parent_path() / "models" / name)));
}
} // namespace

namespace {
using tensor::DType;
const std::array<uint64_t, 5> ids{90, 1, 77, 5, 1000};
const std::array<float, 10> x{1, 2, -4, -1, 3, 7, 0, 9, 4, 0};
const std::array<float, 2> bias{1, 1};
const std::array inputs{
    Input{"bias", {std::as_bytes(std::span(bias)), DType::f32, tensor::Layout({2})}},
    Input{"x", {std::as_bytes(std::span(x)), DType::f32, tensor::Layout({5, 2})}}};
const Properties roles{{"positive", "raw"}, {"y", "raw"}};
} // namespace

TEST(Batch, FiveRowsUseThreeRealCallsAndASharedBias) {
    auto cpu = onnx_cpu();
    if (!cpu) {
        GTEST_SKIP();
    }
    auto artifact = fixture();
    Session session(*cpu, Graph(artifact), artifact, roles);
    const std::array<float, 10> expected{3, -1, -7, 2, 7, -6, 1, -8, 9, 1};
    size_t seen = 0;
    auto sink = [&](auto keys, Result &&result) {
        EXPECT_TRUE(std::ranges::equal(keys, std::span(ids).subspan(seen, keys.size())));
        ASSERT_EQ(result.outputs.size(), 1u);
        auto output = result.outputs[0].read();
        EXPECT_EQ(output.layout().shape(), (tensor::Shape{keys.size(), 2}));
        EXPECT_TRUE(std::ranges::equal(
            output.flat(), std::as_bytes(std::span(expected).subspan(2 * seen, 2 * keys.size()))));
        seen += keys.size();
    };
    const auto report =
        batch(session, inputs, ids, {{"x"}, 2, {"y"}, {.inputs = 24, .outputs = 16}}, sink);
    EXPECT_EQ(seen, 5u);
    EXPECT_EQ(report.calls, 3u);
    EXPECT_EQ(session.history().inferences, 3u);
    EXPECT_EQ(report.cancelled, 0u);
}

TEST(Batch, ZeroCopyRowWindowsAndCancellationAtDelivery) {
    size_t dispatched = 0;

    struct Probe : Kernel {
        size_t &count;

        explicit Probe(size_t &n) : count(n) {}

        void execute(std::span<const tensor::View> reads, std::span<const Destination>,
                     std::stop_token) override {
            EXPECT_EQ(reads[0].flat().data(), std::as_bytes(std::span(x)).data() + 16 * count);
            EXPECT_EQ(reads[1].flat().data(), std::as_bytes(std::span(bias)).data());
            ++count;
        }
    };

    Backend backend({"fake", "1", "cpu", 10, {{"", 17}}, {DType::f32}},
                    [&](const auto &, const auto &, const auto &, Options) {
                        return std::make_unique<Probe>(dispatched);
                    });
    auto artifact = fixture();
    Session session(backend, Graph(artifact), artifact, roles);
    std::stop_source stop;
    const Batch spec{{"x"}, 2, {}, {.stop = stop.get_token()}};
    const auto report = batch(session, inputs, ids, spec, [&](auto keys, Result &&) {
        if (keys.front() == 77) {
            stop.request_stop();
        }
    });
    EXPECT_EQ(report.delivered, 4u);
    EXPECT_EQ(report.cancelled, 1u);
    EXPECT_EQ(dispatched, 2u);
    EXPECT_EQ(batch(session, inputs, ids, spec, [](auto, Result &&) { FAIL(); }).cancelled,
              ids.size());
    EXPECT_EQ(dispatched, 2u);
}

TEST(Batch, RejectUnalignedIdentityBeforeDispatchAndPropagateSinkFailure) {
    auto cpu = onnx_cpu();
    if (!cpu) {
        GTEST_SKIP();
    }
    auto artifact = fixture();
    Session session(*cpu, Graph(artifact), artifact, roles);
    const auto never = [](auto, Result &&) { FAIL(); };
    EXPECT_EQ(batch(session, inputs, {}, {{"x"}, 2}, never).calls, 0u);
    EXPECT_THROW((void)batch(session, inputs, std::span(ids).first(4), {{"x"}, 2}, never),
                 std::invalid_argument);
    EXPECT_THROW((void)batch(session, inputs, ids, {{"x", "bias"}, 2}, never),
                 std::invalid_argument);
    EXPECT_THROW((void)batch(session, inputs, ids, {{"x"}, 2, {}, {.outputs = 31}}, never),
                 std::length_error);
    EXPECT_EQ(session.history().inferences, 0u);
    EXPECT_THROW((void)batch(session, inputs, ids, {{"x"}, 2},
                             [](auto, Result &&) { throw std::runtime_error("sink failed"); }),
                 std::runtime_error);
    EXPECT_EQ(session.history().inferences, 1u);
}

TEST(Batch, ReusesFullWindowsAndValidatesTailBeforeDelivery) {
    const auto cpu = onnx_cpu();
    if (!cpu) {
        GTEST_SKIP();
    }
    const auto source = fixture();
    Session session(*cpu, Graph(source), source, roles);
    constexpr size_t n = 65539, step = 128;
    std::vector<uint64_t> keys(n);
    std::vector<float> frames(n * 2);
    for (size_t i = 0; i < n; ++i) {
        keys[i] = 3 * i + 5;
        frames[2 * i] = float(i);
        frames[2 * i + 1] = -float(i);
    }
    const Input stream[]{
        {"bias", inputs[0].value},
        {"x", {std::as_bytes(std::span(frames)), DType::f32, tensor::Layout({n, 2})}}};
    size_t seen = 0;
    auto result = batch(session, stream, keys, {{"x"}, step, {"y"}}, [&](auto ids, Result &&r) {
        ASSERT_EQ(ids.size(), std::min(n - seen, step));
        const auto bytes = r.outputs.at(0).read().flat();
        ASSERT_EQ(bytes.size(), 8 * ids.size());
        for (size_t j = 0; j < ids.size(); ++j) {
            const auto i = seen + j;
            ASSERT_EQ(ids[j], 3 * i + 5);
            const std::array expected{float(2 * i + 1), float(i + 1)};
            ASSERT_TRUE(
                std::ranges::equal(bytes.subspan(8 * j, 8), std::as_bytes(std::span(expected))));
        }
        seen += ids.size();
    });
    EXPECT_EQ(result.delivered, n);
    EXPECT_EQ(result.calls, 513u);
    EXPECT_EQ(seen, n);
    EXPECT_EQ(session.history().inferences, 513u);
}

} // namespace didpix::model

#include <didpix/model/session.hpp>
#include <gtest/gtest.h>

namespace didpix::model {
namespace {
Artifact fixture(const char *name = "affine.onnx") {
    return Artifact(
        io::Reader(io::File(std::filesystem::path(__FILE__).parent_path() / "models" / name)));
}
} // namespace

namespace {
class Probe : public Kernel {
public:
    std::function<void()> call;

    void execute(std::span<const tensor::View>, std::span<const Destination>,
                 std::stop_token) override {
        call();
    }
};

const Properties roles{{"y", "raw"}, {"positive", "raw"}};
} // namespace

TEST(Session, CompileOnceSeparateWarmupAndRejectReentry) {
    int compiled = 0;
    Probe *probe = nullptr;
    Backend backend({"test", "1", "cpu", 10, {{"", 17}}, {tensor::DType::f32}},
                    [&](const auto &, const auto &, const auto &, Options) {
                        ++compiled;
                        auto kernel = std::make_unique<Probe>();
                        probe = kernel.get();
                        return kernel;
                    });
    auto artifact = fixture();
    Session session(backend, Graph(artifact), artifact, roles);
    probe->call = [&] {
        EXPECT_THROW((void)session.dispatch({}, {}, Phase::inference), std::logic_error);
    };
    EXPECT_TRUE(session.dispatch({}, {}, Phase::warmup));
    EXPECT_FALSE(session.dispatch({}, {}, Phase::inference));
    EXPECT_EQ(compiled, 1);
    EXPECT_EQ(session.history().warmups, 1u);
    EXPECT_EQ(session.history().inferences, 1u);
    EXPECT_EQ(session.identity().digest, artifact.digest());
    EXPECT_EQ(session.identity().device, "cpu");
}

TEST(Session, FailureAndCancellationReleaseTheWorker) {
    Probe *probe = nullptr;
    Backend backend({"test", "1", "cpu", 10, {{"", 17}}, {tensor::DType::f32}},
                    [&](const auto &, const auto &, const auto &, Options) {
                        auto kernel = std::make_unique<Probe>();
                        probe = kernel.get();
                        return kernel;
                    });
    auto artifact = fixture();
    Session session(backend, Graph(artifact), artifact, roles);
    std::stop_source stop;
    stop.request_stop();
    EXPECT_THROW((void)session.dispatch({}, {}, Phase::inference, stop.get_token()),
                 std::exception);
    probe->call = [] { throw std::runtime_error("device lost"); };
    EXPECT_THROW((void)session.dispatch({}, {}, Phase::inference), std::runtime_error);
    probe->call = [] {};
    EXPECT_FALSE(session.dispatch({}, {}, Phase::inference));
    EXPECT_EQ(session.history().failed, 1u);
    EXPECT_EQ(session.history().cancelled, 1u);
    EXPECT_EQ(session.history().inferences, 1u);
}
} // namespace didpix::model

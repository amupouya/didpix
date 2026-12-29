#pragma once
/// @file
/// @brief One prepared model and device configuration per active worker.
#include <didpix/model/backend.hpp>
#include <atomic>

namespace didpix::model {

enum class Phase { warmup, inference };

struct History {
    std::uint64_t warmups = 0, inferences = 0, failed = 0, cancelled = 0;
};

/// Identity includes the external resources actually referenced by the model.
struct Identity {
    std::string digest, engine, version, device;
    Properties files, roles;
    Options options;
    std::optional<CudaOptions> cuda = {};
};

class Session {
public:
    /// Compile once. The graph, artifact and backend may then be released.
    Session(const Backend &backend, const Graph &graph, const Artifact &artifact, Properties roles,
            const Files &files = {}, Options options = {}, std::stop_token stop = {});

    [[nodiscard]] const Signature &signature() const & noexcept { return signature_; }

    const Signature &signature() const && = delete;

    [[nodiscard]] const Identity &identity() const & noexcept { return identity_; }

    const Identity &identity() const && = delete;
    [[nodiscard]] History history() const;

    /// Low-level dispatch for prevalidated bindings in signature order.
    /// A busy worker rejects a second invocation instead of silently queuing.
    /// Returns true for the first attempted kernel invocation.
    [[nodiscard]] bool dispatch(std::span<const tensor::View> inputs,
                                std::span<const Destination> outputs, Phase phase,
                                std::stop_token stop = {});

    /// Low-level synchronous dispatch. Call run_device for checked bindings.
    [[nodiscard]] bool dispatch_device(std::span<const DevicePort> inputs,
                                       std::span<const DevicePort> outputs, Phase phase,
                                       std::stop_token stop = {});

private:
    bool invoke(Phase phase, std::stop_token stop, auto &&execute);
    Signature signature_;
    Identity identity_;
    std::unique_ptr<Kernel> kernel_;
    mutable std::atomic_flag busy_{};
    History history_;
    bool cold_ = true;
};
} // namespace didpix::model

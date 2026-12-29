#include <didpix/model/session.hpp>

namespace didpix::model {
namespace {
// Guard only this worker. No global session cache or lock is required.
struct Active {
    std::atomic_flag &flag;

    explicit Active(std::atomic_flag &flag) : flag(flag) {
        if (flag.test_and_set(std::memory_order_acquire)) {
            throw std::logic_error("Model worker is busy");
        }
    }

    ~Active() { flag.clear(std::memory_order_release); }
};
} // namespace

Session::Session(const Backend &backend, const Graph &graph, const Artifact &artifact,
                 Properties roles, const Files &files, Options options, std::stop_token stop)
    : signature_(graph.info().signature), identity_{graph.digest(),
                                                    backend.profile().engine,
                                                    backend.profile().version,
                                                    backend.profile().device,
                                                    {},
                                                    std::move(roles),
                                                    options},
      kernel_(backend.compile(graph, artifact, identity_.roles, files, options, stop)) {
    identity_.cuda = kernel_->cuda();
    for (const auto &part : graph.info().manifest) {
        identity_.files.try_emplace(part.location, files.at(part.location).digest());
    }
}

History Session::history() const {
    Active active(busy_);
    return history_;
}

bool Session::dispatch(std::span<const tensor::View> inputs, std::span<const Destination> outputs,
                       Phase phase, std::stop_token stop) {
    return invoke(phase, stop, [&] { kernel_->execute(inputs, outputs, stop); });
}

bool Session::dispatch_device(std::span<const DevicePort> inputs,
                              std::span<const DevicePort> outputs, Phase phase,
                              std::stop_token stop) {
    return invoke(phase, stop, [&] { kernel_->execute_device(inputs, outputs, stop); });
}

bool Session::invoke(Phase phase, std::stop_token stop, auto &&execute) {
    Active active(busy_);
    if (phase != Phase::warmup && phase != Phase::inference) {
        throw std::invalid_argument("Invalid execution phase");
    }
    const bool first = cold_;
    try {
        tensor::checkpoint(stop);
        cold_ = false;
        execute();
        tensor::checkpoint(stop);
    } catch (...) {
        if (stop.stop_requested()) {
            ++history_.cancelled;
        } else {
            ++history_.failed;
        }
        throw;
    }
    if (phase == Phase::warmup) {
        ++history_.warmups;
    } else {
        ++history_.inferences;
    }
    return first;
}
} // namespace didpix::model

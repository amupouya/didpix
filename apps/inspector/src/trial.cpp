#include <didpix/apps/inspector/trial.hpp>
#include <didpix/tensor/cast.hpp>
#include <algorithm>

namespace didpix::apps::inspector {

namespace {
Sample sample(const model::Product &p, size_t budget, std::stop_token stop) {
    auto v = p.read();
    auto n = std::min(v.layout().size(), budget);
    Sample out{p.name,
               p.role,
               v.dtype(),
               v.layout().shape(),
               tensor::stats(v, stop),
               {},
               n < v.layout().size()};
    out.prefix.reserve(n);
    auto bytes = v.flat();
    tensor::visit(v.dtype(), [&]<class T>() {
        for (size_t i = 0; i < n; ++i) {
            if (i % 4096 == 0) {
                tensor::checkpoint(stop);
            }
            out.prefix.push_back(tensor::load<T>(bytes.data() + i * sizeof(T)));
        }
    });
    return out;
}
} // namespace

Trial trial(const Assessment &a, model::Session &session, std::span<const model::Input> inputs,
            std::span<const model::Output> outputs, TrialLimits limits) {
    auto stop = limits.execution.stop;
    tensor::checkpoint(stop);
    auto &id = session.identity();
    auto &profile = a.runtime();
    if (!a.ready() || id.digest != a.digest() || id.files != a.resources() ||
        id.roles != a.mapping().roles || id.engine != profile.engine ||
        id.version != profile.version || id.device != profile.device) {
        throw std::invalid_argument("Session does not match a successful preflight");
    }
    auto count = outputs.empty() ? session.signature().outputs().size() : outputs.size();
    if (count > limits.outputs) {
        throw std::length_error("Too many trial outputs");
    }
    auto raw = model::run(session, inputs, outputs, limits.execution);
    Trial result{id, raw.input_bytes, raw.output_bytes, {}};
    result.samples.reserve(count);
    for (auto &p : raw.outputs) {
        tensor::checkpoint(stop);
        auto &row = result.samples.emplace_back(
            sample(p, std::min(limits.values, limits.per_output), stop));
        limits.values -= row.prefix.size();
    }
    return result;
}

} // namespace didpix::apps::inspector

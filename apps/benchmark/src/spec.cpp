#include <didpix/apps/benchmark/spec.hpp>
#include <array>
#include <stdexcept>

namespace didpix::apps::benchmark {
void validate(const Spec &s) {
    if (s.model.empty() || s.build.empty() || s.hardware.empty() || s.runtime.empty() ||
        s.device.empty() || s.precision.empty() || !s.threads || !s.workers || !s.batch ||
        s.scope < Scope::model || s.scope > Scope::end_to_end || s.placement < Placement::host ||
        s.placement > Placement::resident || s.cache < Cache::unknown || s.cache > Cache::reused) {
        throw std::invalid_argument("Incomplete benchmark configuration");
    }
    for (const auto &[id, digest] : s.sidecars) {
        if (id.empty() || digest.empty()) {
            throw std::invalid_argument("Unidentified sidecar");
        }
    }
    if (s.scope != Scope::model && (s.preprocessing.empty() || s.postprocessing.empty())) {
        throw std::invalid_argument("Missing processing contract");
    }
}

std::vector<Axis> changes(const Spec &a, const Spec &b) {
    validate(a);
    validate(b);
    if (a.scope != b.scope || a.cache != b.cache || a.profiling != b.profiling ||
        a.preprocessing != b.preprocessing || a.postprocessing != b.postprocessing) {
        throw std::invalid_argument("Different measurement boundaries");
    }
    std::vector<Axis> axes;
    if (a.model != b.model || a.sidecars != b.sidecars) {
        axes.push_back(Axis::model);
    }
    if (a.build != b.build) {
        axes.push_back(Axis::build);
    }
    if (a.hardware != b.hardware) {
        axes.push_back(Axis::hardware);
    }
    if (a.runtime != b.runtime) {
        axes.push_back(Axis::runtime);
    }
    if (a.device != b.device || a.placement_evidence != b.placement_evidence) {
        axes.push_back(Axis::device);
    }
    if (a.precision != b.precision) {
        axes.push_back(Axis::precision);
    }
    if (a.threads != b.threads) {
        axes.push_back(Axis::threads);
    }
    if (a.workers != b.workers) {
        axes.push_back(Axis::workers);
    }
    if (a.batch != b.batch) {
        axes.push_back(Axis::batch);
    }
    if (a.placement != b.placement) {
        axes.push_back(Axis::placement);
    }
    return axes;
}

std::string name(Axis axis) {
    constexpr std::array names{"model",     "build",   "hardware", "runtime", "device",
                               "precision", "threads", "workers",  "batch",   "placement"};
    return names.at(static_cast<size_t>(axis));
}
} // namespace didpix::apps::benchmark

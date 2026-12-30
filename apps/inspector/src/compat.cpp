#include <didpix/apps/inspector/compat.hpp>
#include <didpix/tensor/view.hpp>

namespace didpix::apps::inspector {

Assessment::Assessment(const Artifact &artifact, const model::Profile &runtime, Contract contract,
                       const model::Files &files, std::stop_token stop)
    : digest_(artifact.digest()), runtime_(runtime),
      mapping_(adapter(artifact.info().signature, contract.outputs, stop)),
      inputs_(spatial(artifact.info().signature, contract.spatial, contract.supplied, stop)),
      issues_(model::compatibility(artifact.graph(), runtime, mapping_.roles, files, stop)) {
    // The provider checks role completeness. The adapter additionally checks
    // unknown names, axis conventions and requested scalar types.
    std::erase_if(issues_, [](auto &finding) { return finding.issue == model::Issue::meaning; });
    issues_.insert(issues_.end(), mapping_.issues.begin(), mapping_.issues.end());
    issues_.insert(issues_.end(), inputs_.issues.begin(), inputs_.issues.end());
    for (auto &entry : artifact.info().manifest) {
        tensor::checkpoint(stop);
        auto it = files.find(entry.location);
        if (it != files.end()) {
            resources_.try_emplace(it->first, it->second.digest());
        }
    }
}

bool Assessment::ready() const noexcept {
    return issues_.empty();
}

} // namespace didpix::apps::inspector

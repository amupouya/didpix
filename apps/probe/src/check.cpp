#include <didpix/apps/probe/check.hpp>

namespace didpix::apps::probe {

Check check(const Profile &p, uint64_t revision, tensor::View source, std::optional<Capture> actual,
            std::stop_token stop) {
    tensor::checkpoint(stop);
    if (revision != p.revision()) {
        return {Verdict::wrong_revision, {}};
    }
    auto original = p.source();
    if (source.dtype() != original.dtype() ||
        source.layout().shape() != original.layout().shape() ||
        tensor::compare(source, original, {}, stop).mismatches) {
        return {Verdict::wrong_source, {}};
    }
    if (!actual || actual->site != Site::input) {
        return {Verdict::missing, {}};
    }
    auto delta = diff(*actual, {p.reference(), Site::input}, p.tolerance(), stop);
    bool changed = delta.shape || delta.dtype || !delta.values || delta.values->mismatches;
    return {changed ? Verdict::changed : Verdict::pass, std::move(delta)};
}

} // namespace didpix::apps::probe

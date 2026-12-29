#include <didpix/apps/converter/batch.hpp>
#include <algorithm>
#include <cmath>

namespace didpix::apps::converter {
namespace {

fmt::Report preflight(std::span<const Plan> plans, std::span<const Request> manifest,
                      const Mapping &mapping, const BatchOptions &options) {
    auto limits = options.limits;
    limits.check(plans.size());
    limits.emit(plans.size());
    if (plans.empty() || plans.size() != manifest.size() || !std::isfinite(options.tolerance) ||
        options.tolerance < 0) {
        throw std::invalid_argument("Incomplete manifest or invalid pixel tolerance");
    }

    const auto &key = manifest.front().key;
    fmt::Audit audit(key.target, options.examples, limits);
    size_t used = 0;
    limits.charge(used, plans.size(), sizeof(data::Key) + sizeof(fmt::Entry) + 2 * sizeof(size_t));
    std::vector<data::Key> samples;
    std::vector<fmt::Entry> paths;
    samples.reserve(plans.size());
    paths.reserve(plans.size());
    for (size_t i = 0; i < plans.size(); ++i) {
        limits.check();
        const auto &request = manifest[i];
        plans[i].require(request);
        const auto &current = request.key;
        if (current.source != key.source || current.selection != key.selection ||
            current.mapping != mapping.revision() || current.resources != key.resources ||
            current.target != key.target || current.settings != key.settings ||
            current.sidecars != key.sidecars) {
            throw std::invalid_argument("Mixed conversion settings or revisions");
        }
        const auto &preview = plans[i].preview();
        for (const auto &link : preview.identity().rows) {
            if (!link.index || !link.target ||
                mapping.classes().decode(*link.index) != link.target) {
                throw std::invalid_argument("Inconsistent class vocabulary");
            }
        }
        audit.add(preview.findings());
        samples.push_back(request.image.sample.key);
        limits.charge(used, request.path.size(), 2);
        // A resource key based on the source image catches repeated images
        // even when a host assigns them different sample IDs and paths.
        paths.push_back({{request.image.id, current.source.revision}, request.path, 0});
    }
    std::ranges::sort(samples);
    if (std::ranges::adjacent_find(samples) != samples.end()) {
        throw std::invalid_argument("Duplicate selected sample");
    }
    fmt::LayoutLimits budget{.entries = limits.rows, .bytes = limits.bytes, .stop = limits.stop};
    fmt::Layout layout(std::move(paths), options.paths, budget);
    if (!layout.conflicts(budget).empty()) {
        throw std::invalid_argument("Conflicting output paths or images");
    }
    return std::move(audit).finish(true);
}

} // namespace

Batch run(std::span<const Plan> plans, std::span<const Request> manifest, const Mapping &mapping,
          const Store &store, const Reopen &reopen, const BatchOptions &options) {
    if (!store || !reopen) {
        throw std::invalid_argument("Missing batch storage or reader");
    }
    Batch result{preflight(plans, manifest, mapping, options)};
    auto &limits = options.limits;
    fmt::yolo_txt::Limits codec{.rows = limits.rows,
                                .bytes = limits.bytes,
                                .examples = options.examples,
                                .stop = limits.stop};
    for (size_t i = 0; i < plans.size(); ++i) {
        auto remaining = codec;
        remaining.bytes = std::min(remaining.bytes, options.bytes - result.bytes);
        result.bytes += stage(plans[i], manifest[i], store, remaining);
        ++result.staged;
    }
    for (size_t i = 0; i < plans.size(); ++i) {
        limits.check();
        auto artifact = reopen(manifest[i]);
        auto check = verify(plans[i], mapping, artifact, options.tolerance, codec);
        result.max_pixels = std::max(result.max_pixels, check.max_pixels);
        if (!check.passed()) {
            result.failed = i;
            result.error = std::move(check);
            break;
        }
        ++result.verified;
    }
    limits.check();
    return result;
}
} // namespace didpix::apps::converter

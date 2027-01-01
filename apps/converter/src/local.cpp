#include <didpix/apps/converter/local.hpp>
#include "readback.hpp"
#include <didpix/fmt/sidecar.hpp>
#include <didpix/io/atomic.hpp>

namespace didpix::apps::converter {
namespace {
namespace fs = std::filesystem;

fmt::sidecar::View view(const Sidecar &identity) {
    const auto &r = identity.request;
    fmt::sidecar::View result{
        r.key,          r.image.sample,  r.image.id,       r.path, identity.file,
        identity.width, identity.height, identity.license, {},     identity.rows};
    result.attributes.reserve(identity.attributes.size());
    for (const auto &field : identity.attributes) {
        result.attributes.push_back({field.name, field.json});
    }
    return result;
}

fs::path relative(const Request &request) {
    auto path = fmt::relative_path(request.path);
    return fs::path(std::u8string(path.begin(), path.end()));
}

fs::path sidecar(const fs::path &root, const fs::path &path) {
    auto result = root / "identity" / path;
    result += ".json";
    return result;
}

constexpr auto identities = "identity.v1.jsonl";
} // namespace

Verification verify_local(const fs::path &directory, const Plan &plan, const Mapping &mapping,
                          double tolerance, const fmt::yolo_txt::Limits &limits) {
    const auto &expected = detail::verify_inputs(plan, mapping, tolerance, limits);
    const auto path = relative(expected.request);
    io::Reader reader{io::File(sidecar(directory, path))};
    if (!fmt::sidecar::matches(view(expected), reader, limits.stop)) {
        return {};
    }
    return detail::verify_rows(plan, mapping, io::Reader(io::File(directory / "labels" / path)),
                               tolerance, limits);
}

bool verify_manifest(const fs::path &directory, std::span<const Plan> plans, std::stop_token stop) {
    return fmt::sidecar::matches_manifest(
        plans.size(), [&](size_t i) { return view(plans[i].preview().identity()); },
        io::Reader(io::File(directory / identities)), stop);
}

namespace {
Batch stage_local(std::span<const Plan> plans, std::span<const Request> manifest,
                  const Mapping &mapping, const fs::path &directory, const BatchOptions &options,
                  bool shared) {
    const auto stop = options.limits.stop;
    auto remaining = options.bytes;
    bool created = false;
    auto store = [&](const Sidecar &identity, auto bytes) {
        if (!created) {
            if (!fs::create_directory(directory)) {
                throw std::invalid_argument("Local staging directory already exists");
            }
            created = true;
        }
        if (bytes.size() > remaining) {
            throw std::length_error("Combined staging budget exceeded");
        }
        const auto path = relative(identity.request);
        const auto labels = directory / "labels" / path;
        fs::create_directories(labels.parent_path());
        io::save(labels, bytes, io::Publish::create, stop);
        remaining -= bytes.size();
        if (!shared) {
            const auto file = sidecar(directory, path);
            fs::create_directories(file.parent_path());
            remaining -= io::atomic(
                file, remaining,
                [&](const io::Sink &sink) { fmt::sidecar::write(view(identity), sink, stop); },
                io::Publish::create, stop);
        }
    };
    if (!shared) {
        auto check = [&](const Plan &plan, const Mapping &map, double tolerance,
                         const fmt::yolo_txt::Limits &limits) {
            return verify_local(directory, plan, map, tolerance, limits);
        };
        return detail::run_batch(plans, manifest, mapping, store, check, options);
    }

    // Stage the shared identity file only after the last label succeeds. A
    // partial write or stale identity blocks readback of the entire selection.
    auto finish = [&] {
        auto entry = [&](size_t i) { return view(plans[i].preview().identity()); };
        io::atomic(
            directory / identities, remaining,
            [&](const io::Sink &sink) {
                fmt::sidecar::write_manifest(plans.size(), entry, sink, stop);
            },
            io::Publish::create, stop);
        if (!verify_manifest(directory, plans, stop)) {
            throw std::runtime_error("Staged identity manifest mismatch");
        }
    };
    auto check = [&](const Plan &plan, const Mapping &map, double tolerance,
                     const fmt::yolo_txt::Limits &limits) {
        const auto path = relative(plan.preview().identity().request);
        return detail::verify_rows(plan, map, io::Reader(io::File(directory / "labels" / path)),
                                   tolerance, limits);
    };
    return detail::run_batch(plans, manifest, mapping, store, check, options, finish);
}
} // namespace

Batch run_local(std::span<const Plan> plans, std::span<const Request> manifest,
                const Mapping &mapping, const fs::path &directory, const BatchOptions &options) {
    return stage_local(plans, manifest, mapping, directory, options, false);
}

Batch run_manifest(std::span<const Plan> plans, std::span<const Request> manifest,
                   const Mapping &mapping, const fs::path &directory, const BatchOptions &options) {
    return stage_local(plans, manifest, mapping, directory, options, true);
}
} // namespace didpix::apps::converter

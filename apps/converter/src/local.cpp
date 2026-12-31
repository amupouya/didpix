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

struct Paths {
    fs::path labels, identity;

    Paths(const fs::path &root, const Request &request) {
        auto path = fmt::relative_path(request.path);
        fs::path relative(std::u8string(path.begin(), path.end()));
        labels = root / "labels" / relative;
        identity = root / "identity" / relative;
        identity += ".json";
    }
};
} // namespace

Verification verify_local(const fs::path &directory, const Plan &plan, const Mapping &mapping,
                          double tolerance, const fmt::yolo_txt::Limits &limits) {
    const auto &expected = detail::verify_inputs(plan, mapping, tolerance, limits);
    Paths files(directory, expected.request);
    io::Reader reader{io::File(files.identity)};
    if (!fmt::sidecar::matches(view(expected), reader, limits.stop)) {
        return {};
    }
    return detail::verify_rows(plan, mapping, io::Reader(io::File(files.labels)), tolerance,
                               limits);
}

Batch run_local(std::span<const Plan> plans, std::span<const Request> manifest,
                const Mapping &mapping, const fs::path &directory, const BatchOptions &options) {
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
        Paths files(directory, identity.request);
        fs::create_directories(files.labels.parent_path());
        fs::create_directories(files.identity.parent_path());
        io::save(files.labels, bytes, io::Publish::create, stop);
        remaining -= bytes.size();
        remaining -= io::atomic(
            files.identity, remaining,
            [&](const io::Sink &sink) { fmt::sidecar::write(view(identity), sink, stop); },
            io::Publish::create, stop);
    };
    auto check = [&](const Plan &plan, const Mapping &map, double tolerance,
                     const fmt::yolo_txt::Limits &limits) {
        return verify_local(directory, plan, map, tolerance, limits);
    };
    return detail::run_batch(plans, manifest, mapping, store, check, options);
}
} // namespace didpix::apps::converter

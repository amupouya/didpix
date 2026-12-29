#include "openlabel.hpp"
#include <rapidjson/pointer.h>

namespace didpix::fmt::openlabel {

using namespace detail;

Document edit(const Document &document, std::span<const Edit> changes, const Limits &limits) {
    poll(limits);
    limit(changes.size() > limits.items);
    auto root = json::parse(document.json(), budget(limits));
    std::set<Text> paths;
    size_t bytes = 0;
    for (auto &change : changes) {
        auto &path = change.pointer;
        limit(path.size() > limits.field || change.json.size() > limits.bytes - bytes);
        bytes += change.json.size();
        if (!path.starts_with('/') || path.find('\0') != path.npos || !paths.insert(path).second) {
            throw Invalid("edit path");
        }
    }
    for (auto &change : changes) {
        poll(limits);
        Text path = change.pointer;
        for (auto pos = path.find('/', 1); pos != path.npos; pos = path.find('/', pos + 1)) {
            if (paths.contains(path.substr(0, pos))) {
                throw Invalid("overlapping edits");
            }
        }
        rapidjson::Pointer pointer(path.data(), path.size());
        if (!pointer.IsValid()) {
            throw Invalid("edit pointer");
        }
        auto target = pointer.Get(root);
        if (!target) {
            throw Invalid("unknown edit path");
        }
        auto value = json::parse(change.json, budget(limits));
        target->CopyFrom(value, root.GetAllocator());
    }
    auto bytes_out = json::dump(root);
    return read(io::Reader(std::as_bytes(std::span(bytes_out))), limits);
}

Export check(Document document, ExportKey key, std::span<const Finding> findings,
             std::span<const Finding> decisions, const Limits &limits) {
    poll(limits);
    limit(document.json().size() > limits.bytes);
    if (!limits.chunk || key.target != profile().key) {
        throw Invalid("export profile or chunk");
    }
    // Documents are immutable. Both import and edit construct them only after
    // schema and reference validation, so no reparse is needed here.
    auto plan = fmt::check(std::move(key), findings, decisions, true, 32, {.stop = limits.stop});
    return Export(std::move(document), std::move(plan), limits);
}

uint64_t Export::write(const ExportKey &current, const io::Sink &sink, uint64_t *accepted) const {
    if (accepted) {
        *accepted = 0;
    }
    plan_.require(current);
    if (!sink) {
        throw Invalid("destination");
    }
    auto rest = data_.json();
    uint64_t done = 0;
    while (!rest.empty()) {
        poll(limits_);
        auto s = rest.substr(0, limits_.chunk);
        sink(std::as_bytes(std::span(s)));
        done += s.size();
        rest.remove_prefix(s.size());
        if (accepted) {
            *accepted = done;
        }
    }
    return done;
}

} // namespace didpix::fmt::openlabel

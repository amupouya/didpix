#include "nus.hpp"
#include <algorithm>

namespace didpix::fmt::nus {

using namespace detail;

Export check(Dataset data, std::span<const size_t> selection, ExportKey key,
             std::span<const Finding> findings, std::span<const Finding> decisions,
             const Limits &limits) {
    poll(limits);
    if (!limits.chunk || key.source != data.revision() ||
        key.target != profile(data.extensions()).key) {
        throw Invalid(Kind::scene, {}, "profile or version");
    }
    auto closed = data.close(selection, limits);
    if (!closed.added.empty() || closed.rows.size() != selection.size()) {
        throw Invalid(Kind::scene, {}, "incomplete or duplicate selection");
    }
    std::map<Kind, uint64_t> sizes;
    uint64_t total = 0;
    for (int k = 0; k <= int(Kind::panoptic); ++k) {
        if (data.resource(Kind(k))) {
            limit(limits.table < 2 || limits.bytes - total < 2);
            total += 2;
            sizes.emplace(Kind(k), 2);
        }
    }
    decltype(Export::ranges_) ranges{};
    size_t position = 0;
    for (auto i : closed.rows) {
        poll(limits);
        auto &row = data.rows()[i];
        // Each declared table occupies a single contiguous input block.
        auto &range = ranges[size_t(row.kind)];
        if (!range.second) {
            range.first = position;
        }
        ++range.second;
        ++position;
        auto &n = sizes.at(row.kind);
        auto extra = row.json.size() + (n > 2 ? 1 : 0);
        limit(extra > limits.table - n || extra > limits.bytes - total);
        n += extra;
        total += extra;
    }
    auto plan = fmt::check(std::move(key), findings, decisions, true, 32, {.stop = limits.stop});
    Export out(std::move(data), std::move(closed.rows), std::move(plan), limits);
    out.ranges_ = ranges;
    return out;
}

uint64_t Export::write(const ExportKey &current, Kind kind, const io::Sink &sink,
                       uint64_t *accepted) const {
    if (accepted) {
        *accepted = 0;
    }
    plan_.require(current);
    poll(limits_);
    if (!sink || !data_.resource(kind)) {
        throw Invalid(kind, {}, "table destination");
    }
    uint64_t bytes = 0;
    std::string buffer;
    auto flush = [&] {
        poll(limits_);
        if (!buffer.empty()) {
            sink(std::as_bytes(std::span(buffer)));
        }
        bytes += buffer.size();
        buffer.clear();
        if (accepted) {
            *accepted = bytes;
        }
    };
    auto add = [&](Text s) {
        while (!s.empty()) {
            auto n = std::min(s.size(), limits_.chunk - buffer.size());
            buffer.append(s.substr(0, n));
            s.remove_prefix(n);
            if (buffer.size() == limits_.chunk) {
                flush();
            }
        }
    };
    add("[");
    bool first = true;
    auto [begin, count] = ranges_[size_t(kind)];
    for (auto i : std::span(rows_).subspan(begin, count)) {
        auto &row = data_.rows()[i];

        if (!first) {
            add(",");
        }
        first = false;
        add(row.json);
    }
    add("]");
    flush();
    return bytes;
}

} // namespace didpix::fmt::nus

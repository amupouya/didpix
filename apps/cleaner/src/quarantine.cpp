#include <didpix/apps/cleaner/quarantine.hpp>

namespace didpix::apps::cleaner {

data::Preview quarantine(const data::Dataset &base, const Approval &approval,
                         std::span<const Copy> copies, std::optional<data::Ref> keeper,
                         std::span<const Comparison> evidence, data::Limits limits) {
    limits.check(copies.size());
    const auto &snapshot = base.snapshot();
    if (snapshot.version() != approval.expected) {
        throw data::Rejected(data::Rejection::stale);
    }
    if (copies.empty() || (!keeper && !evidence.empty())) {
        throw std::invalid_argument("Invalid quarantine selection");
    }
    if (keeper && keep(copies, evidence, limits).representative != keeper) {
        throw std::invalid_argument("Unverified or unprotected duplicate selection");
    }
    size_t bytes = 0;
    limits.charge(bytes, copies.size(), sizeof(data::Write));
    std::vector<data::Write> writes;
    writes.reserve(copies.size());
    size_t heads = 0;
    for (auto &c : copies) {
        auto row = snapshot.find(c.ref.key);
        if (!row || row->ref != c.ref || row->quarantined) {
            throw data::Rejected(data::Rejection::stale, c.ref.key);
        }
        if (!c.complete || (!keeper && !c.reviewed.empty())) {
            throw std::invalid_argument("Review evidence blocks quarantine");
        }
        if (keeper == c.ref) {
            continue;
        }
        if (c.ref.revision == std::numeric_limits<data::Id>::max()) {
            throw data::Rejected(data::Rejection::revision, c.ref.key);
        }
        limits.charge(bytes, row->documents.size(), sizeof(data::Version));
        heads += row->documents.size();
        auto next = *row;
        next.quarantined = true;
        ++next.ref.revision;
        writes.push_back({c.ref.key, c.ref.revision, next, {}});
    }
    // Pin all document heads in one stable buffer until Preview takes ownership.
    std::vector<data::Version> docs;
    docs.reserve(heads);
    for (auto &w : writes) {
        auto start = docs.size();
        for (auto &d : w.replacement->documents) {
            docs.push_back(d.head);
        }
        w.documents = std::span(docs).subspan(start);
    }
    limits.bytes -= bytes;
    return {base,
            {approval.operation, approval.expected, approval.next, writes, approval.tables, true},
            limits};
}

} // namespace didpix::apps::cleaner

#include <didpix/predict/proposal.hpp>

#include <bit>
#include <stdexcept>
#include <unordered_set>

namespace didpix::predict {
namespace {
/// Fixed little-endian fields and explicit lengths keep ring boundaries unambiguous.
/// Model, configuration and annotation versions are part of ann::Context.
void append_region(std::string &bytes, FrameRef key, const Region &r, size_t limit,
                   std::stop_token stop) {
    // All v1 regions have eleven fixed words. Write directly into the final identity.
    constexpr size_t fixed = 11 * 8;
    if (limit - bytes.size() < fixed) {
        throw std::length_error("Geometry evidence budget");
    }
    bytes.reserve(bytes.size() + fixed);
    auto word = [&](uint64_t value) {
        if (limit - bytes.size() < 8) {
            throw std::length_error("Geometry evidence budget");
        }
        for (unsigned shift = 0; shift < 64; shift += 8) {
            bytes.push_back(static_cast<char>((value >> shift) & 255));
        }
    };
    auto number = [&](double value) { word(std::bit_cast<uint64_t>(value == 0 ? 0. : value)); };
    auto ring = [&](const auto &points) {
        word(points.size());
        for (auto point : points) {
            if (stop.stop_requested()) {
                throw std::runtime_error("Handoff cancelled");
            }
            number(point.x);
            number(point.y);
        }
    };
    word(1);
    word(key.source);
    word(key.revision);
    word(key.ordinal);
    word(key.pts.has_value());
    word(static_cast<uint64_t>(key.pts.value_or(0)));
    number(r.bounds.x1);
    number(r.bounds.y1);
    number(r.bounds.x2);
    number(r.bounds.y2);
    word(r.outline.size());
    for (const auto &polygon : r.outline) {
        ring(polygon.shell);
        word(polygon.holes.size());
        for (const auto &hole : polygon.holes) {
            ring(hole);
        }
    }
}

template <class Read, class Append>
Suggestions deliver(const ann::Context &request, const ann::Context &current,
                    const Classes &classes, size_t count, Read read, Append append,
                    std::span<const Region> rows, std::span<const RegionId> ids,
                    const ann::Rejections &rejected, size_t max_bytes, std::stop_token stop) {
    if (request != current || classes.version() != request.schema) {
        throw std::invalid_argument("Stale prediction context");
    }
    Suggestions result;
    std::unordered_set<uint64_t> seen;
    for (size_t i = 0; i < count; ++i) {
        if (stop.stop_requested()) {
            throw std::runtime_error("Suggestion delivery cancelled");
        }
        const auto &item = read(i);
        auto mapped = classes.resolve(item.score.channel, item.score.value);
        if (!mapped || mapped->label != item.score.label ||
            (count > 1 && !seen.insert(item.id).second)) {
            throw std::invalid_argument("Invalid prediction evidence");
        }
        auto identity =
            std::to_string(item.score.label) + "/" + std::to_string(item.score.channel) + "/";
        if (identity.size() > max_bytes) {
            throw std::length_error("Proposal evidence limit");
        }
        append(identity, item, i, max_bytes);
        max_bytes -= identity.size();
        ann::Candidate candidate{item.id, item.payload, request, item.score.value,
                                 std::move(identity)};
        if (rejected.suppress(candidate)) {
            result.repeated.push_back(item.id);
        } else {
            result.items.push_back(
                {ann::Proposal(std::move(candidate)), item.tile, item.row, item.score,
                 ids.empty() ? nullptr : std::make_shared<const Region>(rows[ids[i].index])});
        }
    }
    return result;
}
} // namespace

Suggestions suggest(const ann::Context &request, const ann::Context &current,
                    const Classes &classes, std::span<const Evidence> evidence,
                    const ann::Rejections &rejected, size_t max_bytes, std::stop_token stop) {
    auto append = [](std::string &identity, const Evidence &item, size_t, size_t limit) {
        if (item.bytes.empty()) {
            throw std::invalid_argument("Missing prediction evidence");
        }
        if (item.bytes.size() > limit - identity.size()) {
            throw std::length_error("Proposal evidence limit");
        }
        identity += item.bytes;
    };
    return deliver(
        request, current, classes, evidence.size(),
        [&](size_t i) -> const Evidence & { return evidence[i]; }, append, {}, {}, rejected,
        max_bytes, stop);
}

Suggestions suggest_regions(const ann::Context &request, const ann::Context &current,
                            const Classes &classes, FrameRef frame, std::span<const Region> rows,
                            std::span<const size_t> selected, std::span<const RegionId> ids,
                            const ann::Rejections &rejected, size_t max_bytes,
                            std::stop_token stop) {
    if (ids.size() != selected.size()) {
        throw std::invalid_argument("Incomplete region identities");
    }
    auto read = [&](size_t i) {
        const auto &id = ids[i];
        if (id.index != selected[i] || id.index >= rows.size()) {
            throw std::invalid_argument("Unselected suggestion");
        }
        const auto &r = rows[id.index];
        if (r.origin.source != frame.source || r.origin.revision != frame.revision) {
            throw std::invalid_argument("Region belongs to another frame");
        }
        return Evidence{id.proposal, id.payload, r.tile, r.row, r.score, {}};
    };
    auto append = [&](std::string &identity, const Evidence &, size_t i, size_t limit) {
        append_region(identity, frame, rows[ids[i].index], limit, stop);
    };
    return deliver(request, current, classes, ids.size(), read, append, rows, ids, rejected,
                   max_bytes, stop);
}

const Region &resolve_region(const Suggestion &item, FrameRef frame, std::stop_token stop) {
    if (!item.region) {
        throw std::domain_error("Missing typed region");
    }
    const auto &r = *item.region;
    const auto &c = item.proposal.candidate();
    if (r.origin.source != frame.source || r.origin.revision != frame.revision ||
        r.row != item.row || r.tile != item.tile || r.score.label != item.score.label ||
        r.score.channel != item.score.channel || r.score.value != item.score.value ||
        r.score.value != c.confidence || c.identity.size() < 88) {
        throw std::invalid_argument("Region metadata does not match the proposal");
    }
    if (stop.stop_requested()) {
        throw std::runtime_error("Region resolution cancelled");
    }
    auto bytes = std::to_string(r.score.label) + "/" + std::to_string(r.score.channel) + "/";
    append_region(bytes, frame, r, c.identity.size(), stop);
    if (bytes != c.identity) {
        throw std::invalid_argument("Region geometry does not match the proposal");
    }
    return r;
}
} // namespace didpix::predict

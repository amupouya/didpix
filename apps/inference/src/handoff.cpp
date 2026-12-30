#include <didpix/apps/inference/handoff.hpp>
#include <bit>

namespace didpix::apps::inference {

namespace {
/// Fixed little-endian fields and explicit lengths keep ring boundaries unambiguous.
/// Model, configuration and annotation versions are part of ann::Context.
std::string identity(Key key, const predict::Region &r, size_t limit, std::stop_token stop) {
    std::string bytes;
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
    return bytes;
}
} // namespace

predict::Suggestions handoff(const Evidence &e, size_t frame, const Pin &current,
                             std::span<const Payload> ids, const ann::Rejections &rejected,
                             size_t max_bytes, std::stop_token stop) {
    const auto &pin = e.pin(frame);
    const auto &kept = e.decision(frame).selection.kept;
    if (pin != current || ids.size() != kept.size()) {
        throw std::invalid_argument("Stale or incomplete suggestion delivery");
    }
    const auto rows = e.rows(frame);
    std::vector<predict::Evidence> candidates;
    candidates.reserve(ids.size());
    auto remaining = max_bytes;
    for (size_t i = 0; i < ids.size(); ++i) {
        if (stop.stop_requested()) {
            throw std::runtime_error("Handoff cancelled");
        }
        const auto &id = ids[i];
        if (id.index != kept[i] || id.index >= rows.size()) {
            throw std::invalid_argument("Unselected suggestion");
        }
        const auto &r = rows[id.index];
        auto bytes = identity(pin.key, r, remaining, stop);
        remaining -= bytes.size();
        candidates.push_back({id.proposal, id.payload, r.tile, r.row, r.score, std::move(bytes)});
    }
    return predict::suggest(pin.context, current.context, e.profile().classes, candidates, rejected,
                            max_bytes, stop);
}

} // namespace didpix::apps::inference

#include <didpix/predict/proposal.hpp>

#include <stdexcept>
#include <unordered_set>

namespace didpix::predict {
Suggestions suggest(const ann::Context &request, const ann::Context &current,
                    const Classes &classes, std::span<const Evidence> evidence,
                    const ann::Rejections &rejected, size_t max_bytes, std::stop_token stop) {
    if (request != current || classes.version() != request.schema) {
        throw std::invalid_argument("Stale prediction context");
    }
    Suggestions result;
    std::unordered_set<uint64_t> seen;
    for (const auto &item : evidence) {
        if (stop.stop_requested()) {
            throw std::runtime_error("Suggestion delivery cancelled");
        }
        auto mapped = classes.resolve(item.score.channel, item.score.value);
        if (!mapped || mapped->label != item.score.label || item.bytes.empty() ||
            !seen.insert(item.id).second) {
            throw std::invalid_argument("Invalid prediction evidence");
        }
        auto identity =
            std::to_string(item.score.label) + "/" + std::to_string(item.score.channel) + "/";
        if (identity.size() > max_bytes || item.bytes.size() > max_bytes - identity.size()) {
            throw std::length_error("Proposal evidence limit");
        }
        identity += item.bytes;
        max_bytes -= identity.size();
        ann::Candidate candidate{item.id, item.payload, request, item.score.value,
                                 std::move(identity)};
        if (rejected.suppress(candidate)) {
            result.repeated.push_back(item.id);
        } else {
            result.items.push_back(
                {ann::Proposal(std::move(candidate)), item.tile, item.row, item.score});
        }
    }
    return result;
}
} // namespace didpix::predict

#include <didpix/apps/inference/handoff.hpp>

namespace didpix::apps::inference {

predict::Suggestions handoff(const Evidence &e, size_t frame, const Pin &current,
                             std::span<const Payload> ids, const ann::Rejections &rejected,
                             size_t max_bytes, std::stop_token stop) {
    const auto &pin = e.pin(frame);
    const auto &kept = e.decision(frame).selection.kept;
    if (pin != current || ids.size() != kept.size()) {
        throw std::invalid_argument("Stale or incomplete suggestion delivery");
    }
    const auto &k = pin.key;
    return predict::suggest_regions(pin.context, current.context, e.profile().classes,
                                    {k.source, k.revision, k.ordinal, k.pts}, e.rows(frame), kept,
                                    ids, rejected, max_bytes, stop);
}
} // namespace didpix::apps::inference

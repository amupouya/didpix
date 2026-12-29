#include <didpix/media/seq.hpp>
namespace didpix::media {
void sequence(const Timeline &timeline, std::span<const size_t> order, const OpenFrame &open,
              const ReceiveFrame &receive, const Limits &l) {
    l.check(order.size(), 1, l.records);
    if (!open || !receive) {
        throw std::invalid_argument("Missing sequence callback");
    }
    auto frames = timeline.frames();
    for (auto i : order) {
        if (i >= frames.size()) {
            throw std::out_of_range("Unknown sequence frame");
        }
    }
    for (auto i : order) {
        l.checkpoint();
        SequenceFrame result{i, frames[i], FrameState::missing, {}};
        if (auto input = open(i)) {
            try {
                result.image = decode_image(*input, l);
                result.state = FrameState::ready;
            } catch (const Corrupt &) {
                result.state = FrameState::corrupt;
            } catch (const Unsupported &) {
                result.state = FrameState::unsupported;
            }
        }
        l.checkpoint();
        receive(std::move(result));
    }
}
} // namespace didpix::media

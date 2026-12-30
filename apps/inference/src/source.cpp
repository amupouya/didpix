#include <didpix/apps/inference/source.hpp>
#include <algorithm>

namespace didpix::apps::inference {

void images(std::span<const Key> inventory, std::span<const size_t> order,
            const media::OpenFrame &open, const Receiver &receive, const media::Limits &limits) {
    if (!receive || !open) {
        throw std::invalid_argument("Missing source callback");
    }
    limits.check(order.size(), 1, limits.records);
    for (auto i : order) {
        if (i >= inventory.size()) {
            throw std::out_of_range("Unknown image");
        }
    }
    for (auto i : order) {
        limits.checkpoint();
        auto input = open(i);
        auto state = media::FrameState::missing;
        std::optional<media::Image> image;
        if (input) {
            try {
                image = media::decode_image(*input, limits);
                state = media::FrameState::ready;
            } catch (const media::Corrupt &) {
                state = media::FrameState::corrupt;
            } catch (const media::Unsupported &) {
                state = media::FrameState::unsupported;
            }
        }
        limits.checkpoint();
        receive({inventory[i], state, image ? std::optional{image->view()} : std::nullopt});
    }
}

void video(media::Video &decoder, uint64_t source, uint64_t revision, std::span<const size_t> order,
           const Receiver &receive, const media::Limits &limits) {
    if (!receive || !std::ranges::is_sorted(order)) {
        throw std::invalid_argument("Expected ordered video requests");
    }
    limits.check(order.size(), 1, limits.records);
    if (!order.empty() && order.back() >= limits.records) {
        throw std::length_error("Video scan budget");
    }
    size_t next = 0;
    std::optional<media::Frame> frame;
    bool ended = false;
    for (auto i : order) {
        limits.checkpoint();
        while (!ended && next <= i) {
            limits.checkpoint();
            frame = decoder.next();
            ended = !frame;
            ++next;
        }
        if (frame) {
            receive(
                {{source, revision, i, frame->stamp.pts}, media::FrameState::ready, frame->view()});
        } else {
            receive({{source, revision, i}, media::FrameState::missing, {}});
        }
    }
}

} // namespace didpix::apps::inference

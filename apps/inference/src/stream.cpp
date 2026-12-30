#include <didpix/apps/inference/stream.hpp>

namespace didpix::apps::inference {

Stream::Stream(uint64_t source, uint64_t revision, size_t capacity, media::Overflow policy,
               size_t bytes)
    : source_(source), revision_(revision), capacity_(capacity), bytes_(bytes), policy_(policy) {
    if (!capacity || !bytes || capacity > SIZE_MAX / bytes || policy < media::Overflow::wait ||
        policy > media::Overflow::drop_newest) {
        throw std::invalid_argument("Invalid live queue");
    }
}

Admission Stream::offer(media::Frame &&frame) {
    if (received_ == SIZE_MAX || frame.view().bytes().size() > bytes_) {
        throw std::length_error("Live frame budget");
    }
    bool full = queue_.size() == capacity_;
    if (full && policy_ == media::Overflow::wait) {
        return {true, {}};
    }
    Key key{source_, revision_, received_, frame.stamp.pts};
    if (full && policy_ == media::Overflow::drop_newest) {
        ++received_;
        ++dropped_;
        return {false, key};
    }
    queue_.push_back({key, std::move(frame)});
    ++received_;
    if (!full) {
        return {false, {}};
    }
    auto removed = queue_.front().key;
    queue_.pop_front();
    ++dropped_;
    return {false, removed};
}

std::optional<Packet> Stream::take() {
    if (queue_.empty()) {
        return {};
    }
    auto item = std::move(queue_.front());
    queue_.pop_front();
    ++delivered_;
    return item;
}

media::Backlog Stream::counts() const noexcept {
    return {received_, delivered_, dropped_, queue_.size()};
}

} // namespace didpix::apps::inference

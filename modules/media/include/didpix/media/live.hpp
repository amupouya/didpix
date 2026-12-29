#pragma once

/// @file
/// @brief Explicit live sources with bounded buffering and loss accounting.

#include <didpix/media/video.hpp>
#include <string>

namespace didpix::media {
enum class SourceKind { camera, rtsp, pattern };
enum class Overflow { wait, drop_oldest, drop_newest };
struct Feed {
    SourceKind kind;
    std::string address;
    std::size_t capacity = 2;
    Overflow overflow = Overflow::wait;
    std::chrono::milliseconds timeout{5000};
};
struct Backlog {
    std::size_t received, delivered, dropped, pending;
};

/// One producer, one consumer. The queue holds at most capacity owned
/// frames plus one decoding in flight. Uses the caller's stop token and
/// a per-operation timeout where the input driver supports interruption.
class Live {
public:
    explicit Live(Feed source, Limits limits = {});
    ~Live();
    [[nodiscard]] VideoInfo info() const;
    /// A clean EOF drains retained frames. A failure is rethrown after the
    /// retained prefix. Explicit cancellation interrupts a waiting consumer.
    [[nodiscard]] std::optional<Frame> next();
    [[nodiscard]] Backlog backlog() const;
    void stop() noexcept;

private:
    struct State;
    std::unique_ptr<State> state_;
};
} // namespace didpix::media

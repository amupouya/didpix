#include <didpix/media/live.hpp>
extern "C" {
#include <libavdevice/avdevice.h>
}
#include <condition_variable>
#include <deque>
#include <thread>
#include <mutex>
#include <functional>
#include <system_error>

namespace didpix::media {

namespace {

std::string driver(Feed &source) {
    if (!source.capacity || source.capacity == SIZE_MAX || source.timeout.count() <= 0 ||
        source.timeout > std::chrono::hours(24) || source.overflow > Overflow::drop_newest ||
        source.address.find('\0') != std::string::npos) {
        throw std::invalid_argument("Invalid live configuration");
    }
    if (source.kind == SourceKind::rtsp) {
        if (!source.address.starts_with("rtsp://") && !source.address.starts_with("rtsps://")) {
            throw std::invalid_argument("Expected explicit RTSP URL");
        }
        return "rtsp";
    }
    static std::once_flag once;
    std::call_once(once, avdevice_register_all);
    if (source.kind == SourceKind::pattern) {
        // A fixed local source exercises the device path without opening a camera
        // or allowing arbitrary user-provided filter graphs.
        source.address = "testsrc=size=64x48:rate=10:duration=1";
        return "lavfi";
    }
    if (source.kind != SourceKind::camera || source.address.empty()) {
        throw std::invalid_argument("Missing camera");
    }
#ifdef _WIN32
    return "dshow";
#elif defined(__APPLE__)
    return "avfoundation";
#else
    return "v4l2";
#endif
}

} // namespace

struct Live::State {
    Feed feed;
    std::stop_source cancel;
    std::mutex mutex;
    std::condition_variable changed;
    std::stop_callback<std::function<void()>> relay;
    std::unique_ptr<Video> source;
    VideoInfo description;
    std::deque<Frame> queue;
    std::exception_ptr failure;
    Backlog counts{};
    bool done = false;
    std::jthread worker;

    State(Feed config, Limits limits)
        : feed(std::move(config)), relay(limits.stop, [this] { stop(); }) {
        auto backend = driver(feed);
        limits.stop = cancel.get_token();
        limits.check(feed.capacity, 1, limits.records);
        limits.decoded /= feed.capacity + 1;
        if (!limits.decoded) {
            throw std::length_error("Live frame budget");
        }
        source.reset(new Video(feed.address, backend, limits, feed.timeout));
        description = source->info();
        worker = std::jthread([this] { produce(); });
    }

    ~State() { stop(); }

    void stop() noexcept {
        cancel.request_stop();
        std::lock_guard lock(mutex);
        changed.notify_all();
    }

    bool stopped() const { return cancel.stop_requested(); }

    void push(Frame frame) {
        std::unique_lock lock(mutex);
        if (feed.overflow == Overflow::wait) {
            changed.wait(lock, [&] { return stopped() || queue.size() < feed.capacity; });
        }
        if (stopped()) {
            return;
        }
        ++counts.received;
        if (queue.size() == feed.capacity) {
            ++counts.dropped;
            if (feed.overflow == Overflow::drop_newest) {
                return;
            }
            queue.pop_front();
        }
        queue.push_back(std::move(frame));
        changed.notify_one();
    }

    void produce() noexcept {
        try {
            while (!stopped()) {
                auto frame = source->next();
                if (!frame) {
                    break;
                }
                push(std::move(*frame));
            }
        } catch (...) {
            std::lock_guard lock(mutex);
            failure = std::current_exception();
        }
        std::lock_guard lock(mutex);
        done = true;
        changed.notify_all();
    }
};

Live::Live(Feed config, Limits limits)
    : state_(std::make_unique<State>(std::move(config), limits)) {}

Live::~Live() = default;

VideoInfo Live::info() const {
    return state_->description;
}

void Live::stop() noexcept {
    state_->stop();
}

Backlog Live::backlog() const {
    std::lock_guard lock(state_->mutex);
    auto result = state_->counts;
    result.pending = state_->queue.size();
    return result;
}

std::optional<Frame> Live::next() {
    auto &s = *state_;
    std::unique_lock lock(s.mutex);
    s.changed.wait(lock, [&] { return s.stopped() || s.done || !s.queue.empty(); });
    if (s.stopped()) {
        throw std::system_error(std::make_error_code(std::errc::operation_canceled));
    }
    if (s.queue.empty()) {
        if (s.failure) {
            std::rethrow_exception(s.failure);
        }
        return {};
    }
    auto frame = std::move(s.queue.front());
    s.queue.pop_front();
    ++s.counts.delivered;
    s.changed.notify_one();
    return frame;
}

} // namespace didpix::media

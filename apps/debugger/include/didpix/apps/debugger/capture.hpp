#pragma once

/// @file
/// @brief Capture typed logical payloads and annotation snapshots under independent budgets.

#include <didpix/apps/debugger/session.hpp>
#include <didpix/pipe/trace.hpp>
#include <didpix/pipe/plan.hpp>
#include <didpix/pipe/labels.hpp>
#include <didpix/img/view.hpp>

namespace didpix::apps::debugger {

struct Label {
    pipe::Origin source;
    ann::ClassId category;
    ann::Attachment shape;
};

/// An absent count is unknown. A present empty label list proves zero objects.
struct Context {
    std::string axes, unit;
    std::optional<Id> frame = {};
    std::optional<size_t> objects = {};
    std::optional<img::Format> format = {};
    std::optional<std::vector<Label>> labels = {};
    /// A noncompact payload exceeded the byte budget before gathering.
    bool oversized = false;
};

struct Budget {
    pipe::TraceLimits trace = {};
    size_t details = 1u << 24;
};

struct Capture {
    explicit Capture(Session session, Budget budget = {});
    /// Adopt a completed provider trace without duplicating checkpoint payloads.
    [[nodiscard]] static Capture adopt(Session session, pipe::Trace trace);
    [[nodiscard]] static Capture adopt(Session session, pipe::Trace trace, const pipe::Plan &plan);
    /// Only selected payloads are read. Strided inputs are gathered in logical order.
    bool record(pipe::Event event, std::optional<tensor::View> payload = {}, Context context = {},
                pipe::Capture state = pipe::Capture::stored, std::stop_token stop = {});

    [[nodiscard]] const Session &session() const & noexcept { return session_; }

    const Session &session() const && = delete;

    [[nodiscard]] const pipe::Trace &trace() const & noexcept { return trace_; }

    const pipe::Trace &trace() const && = delete;

    [[nodiscard]] const Context &context(size_t index) const & { return contexts_.at(index); }

    const Context &context(size_t) const && = delete;

    [[nodiscard]] bool truncated() const noexcept { return truncated_ || trace_.truncated(); }

private:
    Session session_;
    size_t details_, capture_bytes_;
    pipe::Trace trace_;
    bool truncated_ = false, sealed_ = false;
    std::vector<Context> contexts_;
};

[[nodiscard]] std::string_view name(tensor::DType type);
[[nodiscard]] std::optional<tensor::DType> dtype(std::string_view text);

} // namespace didpix::apps::debugger

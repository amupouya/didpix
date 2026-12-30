#pragma once

/// @file
/// @brief Index immutable port evidence and isolate the ancestry of a requested output.

#include <didpix/apps/debugger/capture.hpp>

namespace didpix::apps::debugger {

struct Port {
    Id stage, port = 0;
    auto operator<=>(const Port &) const = default;
};

struct Route {
    /// Dependency order, including the requested output when present.
    std::vector<size_t> rows;
    std::vector<Id> inputs;
    bool incomplete = false;
};

class Timeline {
public:
    explicit Timeline(Capture capture);

    [[nodiscard]] const Session &session() const & noexcept { return capture_.session(); }

    const Session &session() const && = delete;

    [[nodiscard]] size_t size() const noexcept { return capture_.trace().entries().size(); }

    [[nodiscard]] bool truncated() const noexcept { return capture_.truncated(); }

    [[nodiscard]] std::optional<size_t> find(Port port) const;
    [[nodiscard]] const pipe::Entry &entry(size_t row) const &;
    const pipe::Entry &entry(size_t) const && = delete;

    [[nodiscard]] const Context &context(size_t row) const & { return capture_.context(row); }

    const Context &context(size_t) const && = delete;

    [[nodiscard]] pipe::Capture availability(size_t row) const {
        return context(row).oversized ? pipe::Capture::oversized : entry(row).capture;
    }

    [[nodiscard]] Route route(Port port, std::stop_token stop = {}) const;
    /// A missing checkpoint or an unsupported scalar type has no numeric view.
    [[nodiscard]] std::optional<tensor::View> view(size_t row) const &;
    std::optional<tensor::View> view(size_t) const && = delete;
    [[nodiscard]] std::optional<img::View> image(size_t row) const &;
    std::optional<img::View> image(size_t) const && = delete;

private:
    Capture capture_;
    std::map<Port, size_t> index_;
};

} // namespace didpix::apps::debugger

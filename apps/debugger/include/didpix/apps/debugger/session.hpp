#pragma once

/// @file
/// @brief Pin the pipeline, schema, model, input revisions and random context for one
/// investigation.

#include <didpix/data/sample.hpp>
#include <didpix/pipe/replay.hpp>
#include <didpix/pipe/map.hpp>
#include <map>

namespace didpix::apps::debugger {

using Id = data::Id;

struct Pins {
    data::Version recipe, schema;
    Id policy = 0;
    std::optional<data::Version> model = {};
    bool operator==(const Pins &) const = default;
};

struct Binding {
    Id port;
    data::Ref source;
    std::optional<Id> calibration = {};
    bool operator==(const Binding &) const = default;
};

/// One trace uses one dataset namespace. Repeated observations on different
/// input ports are allowed, but an origin must identify one sample revision.
class Session {
public:
    Session(Pins pins, std::vector<Binding> inputs, size_t limit = 65536);

    [[nodiscard]] Pins pins() const noexcept { return pins_; }

    [[nodiscard]] std::span<const Binding> inputs() const & noexcept { return inputs_; }

    std::span<const Binding> inputs() const && = delete;
    [[nodiscard]] Binding input(Id port) const;
    [[nodiscard]] data::Ref source(pipe::Origin origin) const;
    /// Bind all selected ports. The recording itself pins backend and draws.
    void validate(const pipe::RunKey &key) const;
    [[nodiscard]] bool same_inputs(const Session &other) const noexcept;

private:
    Pins pins_;
    std::vector<Binding> inputs_;
    std::map<pipe::Origin, data::Ref> origins_;
};

} // namespace didpix::apps::debugger

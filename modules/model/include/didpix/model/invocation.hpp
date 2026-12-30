#pragma once

/// @file
/// @brief Prepare a model dispatch before populating its input buffers.

#include <didpix/model/run.hpp>

namespace didpix::model {

/// Session, input storage and any supplied destinations must remain live at
/// fixed addresses. The caller may populate the inputs after inspecting the
/// resolved slots. Preparing never reads their contents or invokes the model.
class Invocation {
public:
    Invocation(Session &session, std::span<const Input> inputs,
               std::span<const Output> outputs = {}, Limits limits = {});
    Invocation(const Invocation &) = delete;
    Invocation &operator=(const Invocation &) = delete;

    [[nodiscard]] std::span<const Slot> outputs() const & noexcept { return plan_.outputs; }

    std::span<const Slot> outputs() const && = delete;

    /// Consume the binding, including its resolved output shapes. Any prior
    /// slot views expire, including on failure. A second attempt is rejected.
    [[nodiscard]] Result execute(Phase phase = Phase::inference);

private:
    Session &session_;
    Binding plan_;
    Limits limits_;
    bool consumed_ = false;
};

/// A fixed number of consecutive rows from compact inputs. Positions refer
/// to the caller's input list. The session and backing storage must remain
/// live until the last dispatch. Every call returns independently owned data.
class RowInvocation {
public:
    /// Validate the first window without running the model. Return no plan
    /// only when the device I/O budget requires a smaller window. Invalid
    /// names, shapes, caller budgets and supplied output storage throw.
    [[nodiscard]] static std::optional<RowInvocation>
    prepare(Session &session, std::span<const Input> inputs, std::span<const size_t> rows,
            size_t count, std::span<const Output> outputs = {}, Limits limits = {});

    /// Select a window at an absolute row offset and synchronously execute it.
    [[nodiscard]] Result execute(size_t first, Phase phase = Phase::inference);

private:
    struct Source {
        size_t port;
        std::span<const std::byte> bytes;
        size_t stride;
    };

    RowInvocation(Session &session, Limits limits) : session_(session), limits_(limits) {}

    Session &session_;
    Limits limits_;
    Binding binding_;
    std::vector<Source> sources_;
    size_t max_first_ = SIZE_MAX;
};

} // namespace didpix::model

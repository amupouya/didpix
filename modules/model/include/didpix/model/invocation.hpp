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

} // namespace didpix::model

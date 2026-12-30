#include <didpix/apps/debugger/session.hpp>

#include <algorithm>

namespace didpix::apps::debugger {

Session::Session(Pins pins, std::vector<Binding> inputs, size_t limit)
    : pins_(pins), inputs_(std::move(inputs)) {
    if (inputs_.size() > limit) {
        throw std::length_error("Debugger input limit");
    }
    std::ranges::sort(inputs_, {}, &Binding::port);
    std::optional<Id> previous;
    for (auto &b : inputs_) {
        if (previous == b.port || b.source.key.dataset != inputs_.front().source.key.dataset) {
            throw std::invalid_argument("Duplicate port or mixed dataset namespaces");
        }
        previous = b.port;
        origins_.emplace(pipe::Origin{b.source.key.id, b.source.revision}, b.source);
    }
}

Binding Session::input(Id port) const {
    auto it = std::ranges::lower_bound(inputs_, port, {}, &Binding::port);
    if (it == inputs_.end() || it->port != port) {
        throw std::invalid_argument("Unbound input port");
    }
    return *it;
}

data::Ref Session::source(pipe::Origin origin) const {
    auto it = origins_.find(origin);
    if (it == origins_.end()) {
        throw std::invalid_argument("Unknown or stale origin");
    }
    return it->second;
}

void Session::validate(const pipe::RunKey &key) const {
    if (key.recipe != pins_.recipe.revision || key.policy != pins_.policy ||
        key.inputs.size() != inputs_.size()) {
        throw std::invalid_argument("Incompatible recipe, policy or input count");
    }
    std::vector<bool> seen(inputs_.size());
    for (auto &item : key.inputs) {
        auto it = std::ranges::lower_bound(inputs_, item.port, {}, &Binding::port);
        auto i = size_t(it - inputs_.begin());
        if (it == inputs_.end() || it->port != item.port || seen[i] ||
            it->source.key.id != item.source || it->source.revision != item.revision ||
            item.calibration != it->calibration) {
            throw std::invalid_argument("Stale, unknown or repeated input");
        }
        seen[i] = true;
    }
}

bool Session::same_inputs(const Session &other) const noexcept {
    return inputs_ == other.inputs_;
}

} // namespace didpix::apps::debugger

#include <didpix/model/signature.hpp>
#include <algorithm>
#include <stdexcept>
#include <unordered_set>

namespace didpix::model {
namespace {

void check_names(const std::vector<std::string> &names) {
    std::unordered_set<std::string_view> seen;
    for (const auto &name : names) {
        if (name.empty() || !seen.insert(name).second) {
            throw std::invalid_argument("Ambiguous tensor field or sensor");
        }
    }
}

// Intersect repeated symbol ranges across all inputs and outputs.
Symbols index(std::span<const Port> ports, std::unordered_map<std::string, Dim> &bounds) {
    Symbols ids;
    for (const auto &port : ports) {
        if (port.name.empty() || port.name.find('\0') != std::string::npos ||
            !ids.emplace(port.name, ids.size()).second) {
            throw std::invalid_argument("Invalid or repeated tensor name");
        }
        check_names(port.fields);
        check_names(port.sensors);
        if (port.dtype) {
            (void)tensor::width(*port.dtype);
        }
        if (!port.axes.empty() && (!port.shape || port.axes.size() != port.shape->size())) {
            throw std::invalid_argument("Axis count mismatch");
        }
        if (!port.shape) {
            continue;
        }
        if (port.shape->size() > tensor::max_rank) {
            throw std::length_error("Rank exceeds tensor limit");
        }
        for (const auto &axis : *port.shape) {
            if (axis.min > axis.max) {
                throw std::invalid_argument("Reversed dimension bounds");
            }
            if (axis.symbol.empty()) {
                continue;
            }
            auto &common = bounds[axis.symbol];
            common.min = std::max(common.min, axis.min);
            common.max = std::min(common.max, axis.max);
            if (common.min > common.max) {
                throw std::invalid_argument("Inconsistent symbolic ranges");
            }
        }
    }
    return ids;
}

void check(const Dim &axis, size_t n) {
    if (n < axis.min || n > axis.max) {
        throw std::invalid_argument("Tensor extent outside declared range");
    }
}
} // namespace

Signature::Signature(std::vector<Port> inputs, std::vector<Port> outputs)
    : inputs_(std::move(inputs)), outputs_(std::move(outputs)) {
    if (outputs_.empty()) {
        throw std::invalid_argument("Missing model output");
    }
    std::unordered_map<std::string, Dim> bounds;
    in_ = index(inputs_, bounds);
    out_ = index(outputs_, bounds);
}

size_t Signature::input(const std::string &name) const {
    return in_.at(name);
}

size_t Signature::output(const std::string &name) const {
    return out_.at(name);
}

void match(const Port &port, tensor::DType type, const tensor::Shape &shape, Symbols &symbols) {
    if (port.dtype != type || (port.shape && port.shape->size() != shape.size())) {
        throw std::invalid_argument("Incompatible tensor type or rank");
    }
    (void)tensor::Layout(shape).bytes(type);
    if (!port.shape) {
        return;
    }
    for (size_t i = 0; i < shape.size(); ++i) {
        const auto &axis = (*port.shape)[i];
        check(axis, shape[i]);
        if (!axis.symbol.empty() &&
            symbols.try_emplace(axis.symbol, shape[i]).first->second != shape[i]) {
            throw std::invalid_argument("Inconsistent symbolic extent");
        }
    }
}

std::optional<tensor::Shape> resolve(const Port &port, const Symbols &symbols) {
    if (!port.shape) {
        return {};
    }
    tensor::Shape result;
    result.reserve(port.shape->size());
    for (const auto &axis : *port.shape) {
        auto found = symbols.find(axis.symbol);
        if (!axis.symbol.empty() && found != symbols.end()) {
            check(axis, found->second);
            result.push_back(found->second);
        } else if (axis.min == axis.max) {
            result.push_back(axis.min);
        } else {
            return {};
        }
    }
    return result;
}
} // namespace didpix::model

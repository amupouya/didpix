#include <didpix/apps/inspector/adapter.hpp>
#include <didpix/tensor/view.hpp>

namespace didpix::apps::inspector {

Mapping adapter(const model::Signature &sig, std::span<const Meaning> meanings,
                std::stop_token stop) {
    tensor::checkpoint(stop);
    Mapping out;
    std::unordered_map<std::string_view, const Meaning *> by_name;
    for (auto &m : meanings) {
        tensor::checkpoint(stop);
        if (m.name.empty() || !by_name.emplace(m.name, &m).second) {
            throw std::invalid_argument("Ambiguous output mapping");
        }
    }
    for (auto &port : sig.outputs()) {
        tensor::checkpoint(stop);
        auto it = by_name.find(port.name);
        if (it == by_name.end()) {
            out.issues.push_back({model::Issue::meaning, port.name});
            continue;
        }
        auto &m = *it->second;
        by_name.erase(it);
        if (m.role.find_first_not_of(" \t\r\n") == std::string::npos ||
            m.role.find('\0') != std::string::npos) {
            out.issues.push_back({model::Issue::meaning, m.name});
        } else {
            out.roles.emplace(m.name, m.role);
        }
        if (m.dtype && m.dtype != port.dtype) {
            out.issues.push_back({model::Issue::type, m.name});
        }
        if (!m.axes.empty()) {
            if (!port.shape || m.axes.size() != port.shape->size() ||
                (!port.axes.empty() && port.axes != m.axes) ||
                m.axes.find_first_of(" \t\r\n") != std::string::npos ||
                m.axes.find('\0') != std::string::npos) {
                out.issues.push_back({model::Issue::axes, m.name});
            } else {
                out.axes.emplace(m.name, m.axes);
            }
        }
    }
    for (auto &m : meanings) {
        if (by_name.contains(m.name)) {
            out.issues.push_back({model::Issue::meaning, m.name});
        }
    }
    return out;
}

} // namespace didpix::apps::inspector

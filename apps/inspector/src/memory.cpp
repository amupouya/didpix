#include <didpix/apps/inspector/memory.hpp>
#include <stdexcept>

namespace didpix::apps::inspector {

Memory memory(const model::Report &r, Assumptions options) {
    if (!options.workers) {
        throw std::invalid_argument("At least one worker required");
    }
    Memory m{options, r.elements, 0, {}, {}, {}, {}};
    auto charge = [&](std::optional<size_t> item, size_t count) -> std::optional<size_t> {
        if (!item) {
            return {};
        }
        if (*item > (SIZE_MAX - m.known_bytes) / count) {
            throw std::overflow_error("Logical model size");
        }
        auto bytes = *item * count;
        m.known_bytes += bytes;
        return bytes;
    };
    m.weights = charge(r.weights, options.shared_weights ? 1 : options.workers);
    m.inputs = charge(r.inputs, options.workers);
    m.outputs = charge(r.outputs, options.workers);
    if (m.weights && m.inputs && m.outputs) {
        m.total = m.known_bytes;
    }
    return m;
}

} // namespace didpix::apps::inspector

#include <didpix/apps/converter/stage.hpp>

namespace didpix::apps::converter {

// Keep private access to the prepared codec output local to this translation unit.
class Writer {
public:
    static uint64_t encode(const Plan &plan, const Request &current,
                           const fmt::yolo_txt::Limits &limits, std::vector<std::byte> &bytes) {
        plan.require(current);
        return plan.labels().write(
            current.key, [&](auto chunk) { bytes.insert(bytes.end(), chunk.begin(), chunk.end()); },
            plan.decisions_, limits);
    }
};

uint64_t stage(const Plan &plan, const Request &current, const Store &store,
               const fmt::yolo_txt::Limits &limits) {
    if (!store) {
        throw std::invalid_argument("Missing staging destination");
    }
    if (limits.stop.stop_requested()) {
        throw data::Cancelled();
    }
    std::vector<std::byte> bytes;
    auto size = Writer::encode(plan, current, limits, bytes);
    if (limits.stop.stop_requested()) {
        throw data::Cancelled();
    }
    store(plan.preview().identity(), bytes);
    if (limits.stop.stop_requested()) {
        throw data::Cancelled();
    }
    return size;
}
} // namespace didpix::apps::converter

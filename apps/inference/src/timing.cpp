#include <didpix/apps/inference/timing.hpp>

namespace didpix::apps::inference {

void Timing::record(Stage stage, Duration elapsed) {
    auto &value = stages.at(static_cast<size_t>(stage));
    if (elapsed.count() < 0 || value) {
        throw std::invalid_argument("Invalid or repeated stage duration");
    }
    value = elapsed;
}

std::optional<Duration> Timing::at(Stage stage) const {
    return stages.at(static_cast<size_t>(stage));
}

Duration Timing::work() const {
    Duration sum{};
    for (auto elapsed : stages) {
        if (elapsed) {
            if (elapsed->count() < 0 || *elapsed > Duration::max() - sum) {
                throw std::overflow_error("Invalid stage total");
            }
            sum += *elapsed;
        }
    }
    return sum;
}

Timing timing(const predict::Execution &e) {
    Timing t;
    t.cold = e.cold;
    t.record(Stage::prepare, e.prepare);
    t.record(Stage::execute, e.execute);
    t.record(Stage::decode, e.decode);
    return t;
}

} // namespace didpix::apps::inference

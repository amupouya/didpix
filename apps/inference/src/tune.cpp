#include <didpix/apps/inference/tune.hpp>

namespace didpix::apps::inference {

Decision tune(const predict::Profile &p, std::span<const predict::Region> rows, Policy policy,
              std::stop_token stop) {
    using Clock = std::chrono::steady_clock;
    const auto start = Clock::now();
    auto result = predict::retune(p.classes, rows, policy, stop);
    return {std::move(policy), std::move(result.below), std::move(result.selection),
            Clock::now() - start};
}
} // namespace didpix::apps::inference

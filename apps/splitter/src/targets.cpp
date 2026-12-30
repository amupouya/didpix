#include <didpix/apps/splitter/targets.hpp>
#include <algorithm>

namespace didpix::apps::splitter {

std::vector<Target> targets(data::Id total, std::span<const Weight> weights, data::Limits limits) {
    limits.check(weights.size());
    limits.emit(weights.size());
    size_t bytes = 0;
    limits.charge(bytes, weights.size(), sizeof(Target) + sizeof(std::pair<data::Id, size_t>));
    data::Id sum = 0;
    for (auto entry : weights) {
        sum += entry.weight;
        if (sum > UINT32_MAX) {
            throw std::overflow_error("Partition weight sum");
        }
    }
    if (!sum) {
        throw std::invalid_argument("No positive partition weight");
    }
    std::vector<Target> result;
    std::vector<std::pair<data::Id, size_t>> order;
    result.reserve(weights.size());
    order.reserve(weights.size());
    auto left = total;
    for (auto [id, w] : weights) {
        limits.check();
        // Both factors in the residual product fit 32 bits.
        auto residual = (total % sum) * w;
        auto count = total / sum * w + residual / sum;
        left -= count;
        order.emplace_back(sum - residual % sum, result.size());
        result.push_back({id, count, double(w) / double(sum)});
    }
    // Only the winners matter. Their order does not affect the allocation.
    if (left) {
        std::ranges::nth_element(order, order.begin() + left, {}, [&](auto item) {
            return std::pair(item.first, result[item.second].partition);
        });
    }
    for (size_t i = 0; i < left; ++i) {
        ++result[order[i].second].count;
    }
    if (!std::ranges::is_sorted(result, {}, &Target::partition)) {
        std::ranges::sort(result, {}, &Target::partition);
    }
    if (std::ranges::adjacent_find(result, {}, &Target::partition) != result.end()) {
        throw std::invalid_argument("Duplicate partition weight");
    }
    limits.check();
    return result;
}
} // namespace didpix::apps::splitter

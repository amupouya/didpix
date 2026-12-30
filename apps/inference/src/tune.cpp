#include <didpix/apps/inference/tune.hpp>
#include <algorithm>

namespace didpix::apps::inference {

Decision tune(const predict::Profile &p, std::span<const predict::Region> rows, Policy policy,
              std::stop_token stop) {
    using Clock = std::chrono::steady_clock;
    const auto start = Clock::now();
    if (rows.size() > policy.nms.max_candidates) {
        throw std::length_error("Candidate limit");
    }
    if (policy.confidence) {
        (void)predict::probability(*policy.confidence, predict::Activation::probability);
    }
    std::vector<double> floors;
    size_t mapped = 0;
    for (const auto &channel : p.recipe.channels) {
        auto threshold = policy.confidence.value_or(channel.threshold);
        if (channel.label) {
            if (auto it = policy.classes.find(*channel.label); it != policy.classes.end()) {
                threshold = predict::probability(it->second, predict::Activation::probability);
                ++mapped;
            }
            if (threshold < channel.threshold) {
                throw std::invalid_argument("Cutoff below recorded floor requires new decoding");
            }
        }
        floors.push_back(threshold);
    }
    if (!policy.classes.empty()) {
        for (auto [label, value] : policy.classes) {
            if (!mapped || std::ranges::none_of(p.recipe.channels, [label](const auto &c) {
                    return c.label == label;
                })) {
                throw std::invalid_argument("Unmapped threshold class");
            }
        }
    }
    Decision result{std::move(policy), {}, {}, {}};
    std::vector<size_t> index;
    for (size_t i = 0; i < rows.size(); ++i) {
        if (stop.stop_requested()) {
            throw std::runtime_error("Tuning cancelled");
        }
        const auto &s = rows[i].score;
        auto mapped_score = p.classes.resolve(s.channel, s.value);
        if (!mapped_score || mapped_score->label != s.label ||
            rows[i].origin != rows.front().origin) {
            throw std::invalid_argument("Incompatible detection evidence");
        }
        if (s.value < floors.at(s.channel)) {
            result.below.push_back(i);
        } else {
            index.push_back(i);
        }
    }
    if (result.below.empty()) {
        result.selection = predict::nms(rows, result.policy.nms, stop);
    } else {
        std::vector<predict::Region> eligible;
        eligible.reserve(index.size());
        for (auto i : index) {
            eligible.push_back(rows[i]);
        }
        auto selected = predict::nms(eligible, result.policy.nms, stop);
        for (auto &i : selected.kept) {
            i = index[i];
        }
        for (auto &i : selected.limited) {
            i = index[i];
        }
        for (auto &pair : selected.suppressed) {
            pair.kept = index[pair.kept];
            pair.removed = index[pair.removed];
        }
        result.selection = std::move(selected);
    }
    result.elapsed = Clock::now() - start;
    return result;
}

} // namespace didpix::apps::inference

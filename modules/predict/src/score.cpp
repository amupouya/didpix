#include <didpix/predict/score.hpp>

#include <algorithm>
#include <cmath>
#include <cstring>
#include <stdexcept>

namespace didpix::predict {
double probability(double v, Activation mode) {
    if (!std::isfinite(v)) {
        throw std::invalid_argument("Nonfinite score");
    }
    if (mode == Activation::sigmoid) {
        double e = std::exp(-std::abs(v));
        return v >= 0 ? 1 / (1 + e) : e / (1 + e);
    }
    if (mode != Activation::probability || v < 0 || v > 1) {
        throw std::invalid_argument("Expected a probability or sigmoid logit");
    }
    return v;
}

Classes::Classes(const ann::Schema &schema, std::vector<Channel> channels, Activation activation)
    : version_(schema.version()), channels_(std::move(channels)), activation_(activation) {
    if (!size() || activation > Activation::softmax || activation < Activation::probability) {
        throw std::invalid_argument("Invalid class profile");
    }
    for (const auto &c : channels_) {
        if (c.label && !schema.find(*c.label)) {
            throw std::invalid_argument("Unknown target class");
        }
        (void)probability(c.threshold, Activation::probability);
    }
}

std::optional<Score> Classes::resolve(size_t i, double value) const {
    const auto &c = channels_.at(i);
    (void)probability(value, Activation::probability);
    if (!c.label || value < c.threshold) {
        return {};
    }
    return Score{*c.label, value, i};
}

void Classes::rank(std::span<const float> values, std::vector<Score> &out, size_t top,
                   double weight, size_t stride) const {
    rank_bytes(std::as_bytes(values), out, top, weight, stride);
}

void Classes::rank_bytes(std::span<const std::byte> values, std::vector<Score> &out, size_t top,
                         double weight, size_t stride) const {
    if (!stride || !top || values.empty() || values.size() % sizeof(float) ||
        (size() - 1) > (values.size() / sizeof(float) - 1) / stride) {
        throw std::invalid_argument("Incomplete class scores");
    }
    (void)probability(weight, Activation::probability);
    out.clear();
    auto at = [&](size_t i) {
        float x;
        std::memcpy(&x, values.data() + i * stride * sizeof(float), sizeof(float));
        return double(x);
    };
    double peak = at(0), sum = 0;
    if (activation_ == Activation::softmax) {
        // Background channels contribute to normalization even when excluded.
        for (size_t i = 0; i < size(); ++i) {
            peak = std::max(peak, at(i));
        }
        for (size_t i = 0; i < size(); ++i) {
            sum += std::exp(at(i) - peak);
        }
    }
    auto better = [](const Score &a, const Score &b) {
        return a.value != b.value ? a.value > b.value : a.channel < b.channel;
    };
    for (size_t i = 0; i < size(); ++i) {
        double p = activation_ == Activation::softmax ? std::exp(at(i) - peak) / sum
                                                      : probability(at(i), activation_);
        if (auto item = resolve(i, p * weight)) {
            if (top == 1 && !out.empty()) {
                if (better(*item, out.front())) {
                    out.front() = *item;
                }
            } else {
                out.push_back(*item);
            }
        }
    }
    if (top > 1) {
        auto count = std::min(top, out.size());
        std::partial_sort(out.begin(), out.begin() + count, out.end(), better);
        out.resize(count);
    }
}
} // namespace didpix::predict

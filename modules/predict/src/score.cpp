#include <didpix/predict/score.hpp>

#include <algorithm>
#include <array>
#include <limits>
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

namespace {

// Borrow native float bytes without imposing alignment on model outputs.
struct Logits {
    const std::byte *data;
    size_t stride;

    double operator[](size_t i) const {
        float value;
        std::memcpy(&value, data + i * stride * sizeof(float), sizeof(float));
        return value;
    }
};

template <class Emit>
void softmax(Logits values, size_t count, Emit emit) {
    double peak = -std::numeric_limits<double>::infinity();
    for (size_t i = 0; i < count; ++i) {
        const double x = values[i];
        if (!std::isfinite(x)) {
            throw std::invalid_argument("Nonfinite score");
        }
        peak = std::max(peak, x);
    }
    // A fixed workspace keeps top-1 storage bounded for large vocabularies.
    // Background channels contribute to the denominator as well.
    std::array<double, 1024> weights;
    const auto cached = std::min(count, weights.size());
    double sum = 0;
    for (size_t i = 0; i < cached; ++i) {
        weights[i] = std::exp(values[i] - peak);
        sum += weights[i];
    }
    for (size_t i = cached; i < count; ++i) {
        sum += std::exp(values[i] - peak);
    }
    for (size_t i = 0; i < cached; ++i) {
        emit(i, weights[i] / sum);
    }
    for (size_t i = cached; i < count; ++i) {
        emit(i, std::exp(values[i] - peak) / sum);
    }
}

bool better(const Score &a, const Score &b) {
    return a.value != b.value ? a.value > b.value : a.channel < b.channel;
}

} // namespace

void Classes::rank_bytes(std::span<const std::byte> values, std::vector<Score> &out, size_t top,
                         double weight, size_t stride) const {
    if (!stride || !top || values.empty() || values.size() % sizeof(float) ||
        (size() - 1) > (values.size() / sizeof(float) - 1) / stride) {
        throw std::invalid_argument("Incomplete class scores");
    }
    (void)probability(weight, Activation::probability);
    out.clear();
    const Logits input{values.data(), stride};
    // Both factors are in [0,1]. External resolve() still checks arbitrary
    // scores. In a tie the earliest channel has already won.
    Score winner{0, -1, 0};
    auto emit = [&](size_t i, double p) {
        const auto &c = channels_[i];
        const double score = p * weight;
        if (!c.label || score < c.threshold) {
            return;
        }
        if (top != 1) {
            out.push_back({*c.label, score, i});
        } else if (score > winner.value) {
            winner = {*c.label, score, i};
        }
    };
    if (activation_ == Activation::softmax) {
        softmax(input, size(), emit);
    } else {
        for (size_t i = 0; i < size(); ++i) {
            emit(i, probability(input[i], activation_));
        }
    }
    if (top == 1) {
        if (winner.value >= 0) {
            out.push_back(winner);
        }
    } else {
        auto count = std::min(top, out.size());
        std::partial_sort(out.begin(), out.begin() + count, out.end(), better);
        out.resize(count);
    }
}
} // namespace didpix::predict

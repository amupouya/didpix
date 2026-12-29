#include <didpix/pipe/sample.hpp>
#include <algorithm>
#include <array>
#include <cmath>
#include <memory_resource>
#include <unordered_map>
#include <stdexcept>
#include <system_error>

namespace didpix::pipe {

namespace {

void poll(const SampleLimits &limits) {
    if (limits.stop.stop_requested()) {
        throw std::system_error(std::make_error_code(std::errc::operation_canceled));
    }
}

void interval(double first, double last) {
    if (!std::isfinite(first) || !std::isfinite(last) || first > last) {
        throw std::invalid_argument("Invalid sampling interval");
    }
}

bool fits(Window window, uint32_t width, uint32_t height) {
    return window.width && window.height && window.width <= width && window.height <= height &&
           window.x <= width - window.width && window.y <= height - window.height;
}

} // namespace

Sampler::Sampler(Scope scope, SampleLimits limits) : limits_(limits) {
    poll(limits);
    std::array<uint32_t, 15> words{version};
    size_t index = 1;
    for (uint64_t field : {scope.recipe, scope.seed, scope.subject, scope.variation, scope.stage,
                           scope.draw, uint64_t(scope.group)}) {
        words[index++] = static_cast<uint32_t>(field);
        words[index++] = static_cast<uint32_t>(field >> 32);
    }
    std::seed_seq seed(words.begin(), words.end());
    engine_.seed(seed);
}

uint64_t Sampler::word() {
    poll(limits_);
    return engine_();
}

double Sampler::unit() {
    return static_cast<double>(word() >> 11) * 0x1p-53;
}

bool Sampler::gate(double probability) {
    if (!(probability >= 0 && probability <= 1)) {
        throw std::invalid_argument("Probability outside [0,1]");
    }
    return unit() < probability;
}

uint64_t Sampler::integer(uint64_t first, uint64_t last) {
    if (first > last) {
        throw std::invalid_argument("Reversed integer range");
    }
    const uint64_t width = last - first + 1;
    if (width == 0) {
        return word();
    }
    // Drop the incomplete residue block at the low end of the 64-bit domain.
    const auto threshold = (uint64_t{0} - width) % width;
    for (;;) {
        const auto value = word();
        if (value >= threshold) {
            return first + value % width;
        }
    }
}

double interpolate(double fraction, double first, double last) {
    interval(first, last);
    if (!(fraction >= 0 && fraction < 1)) {
        throw std::invalid_argument("Fraction outside [0,1)");
    }
    if (first == last) {
        return first;
    }
    // Adjacent representable endpoints can round a valid draw up to last.
    return std::min(std::lerp(first, last, fraction), std::nextafter(last, first));
}

double Sampler::real(double first, double last) {
    interval(first, last);
    return interpolate(unit(), first, last);
}

size_t Sampler::choose(std::span<const double> weights) {
    if (weights.size() > limits_.population) {
        throw std::length_error("Too many choices");
    }
    double largest = 0;
    size_t last = 0;
    for (size_t i = 0; i < weights.size(); ++i) {
        poll(limits_);
        const auto weight = weights[i];
        if (!std::isfinite(weight) || weight < 0) {
            throw std::invalid_argument("Invalid choice weight");
        }
        largest = std::max(largest, weight);
        if (weight > 0) {
            last = i;
        }
    }
    if (!largest) {
        throw std::invalid_argument("No positive choice weight");
    }
    // Scaling preserves the relative weights even when their sum would overflow.
    double sum = 0;
    for (auto weight : weights) {
        sum += weight / largest;
    }
    auto target = unit() * sum;
    for (size_t i = 0; i < last; ++i) {
        poll(limits_);
        const auto width = weights[i] / largest;
        if (target < width) {
            return i;
        }
        target -= width;
    }
    return last;
}

std::vector<size_t> Sampler::subset(size_t population, size_t count) {
    poll(limits_);
    if (population > limits_.population) {
        throw std::length_error("Population budget exceeded");
    }
    if (count > population) {
        throw std::invalid_argument("Subset exceeds population");
    }
    if (!count) {
        return {};
    }
    // For small subsets, store only displaced indices. A single arena holds
    // the temporary nodes and the result retains only the selected entries.
    if (count <= population / 8) {
        std::pmr::monotonic_buffer_resource arena;
        std::pmr::unordered_map<size_t, size_t> displaced(&arena);
        displaced.reserve(count);
        auto at = [&](size_t index) {
            const auto it = displaced.find(index);
            return it == displaced.end() ? index : it->second;
        };
        std::vector<size_t> result;
        result.reserve(count);
        for (size_t i = 0; i < count; ++i) {
            const auto next = integer(i, population - 1);
            result.push_back(at(next));
            if (next != i) {
                displaced[next] = at(i);
            }
        }
        return result;
    }

    // The dense path uses the same partial Fisher-Yates draws. No retry
    // loop is needed near full coverage.
    std::vector<size_t> indices(population);
    for (size_t i = 0; i < population; ++i) {
        if (i % 4096 == 0) {
            poll(limits_);
        }
        indices[i] = i;
    }
    for (size_t i = 0; i < count; ++i) {
        std::swap(indices[i], indices[integer(i, population - 1)]);
    }
    indices.resize(count);
    return indices;
}

CropChoice Sampler::crop(uint32_t width, uint32_t height, uint32_t crop_width, uint32_t crop_height,
                         size_t attempts, const std::function<bool(Window)> &accept,
                         std::optional<Window> fallback) {
    poll(limits_);
    if (!fits({0, 0, crop_width, crop_height}, width, height) ||
        (fallback && !fits(*fallback, width, height))) {
        throw std::invalid_argument("Crop outside the source frame");
    }
    if (attempts > limits_.attempts) {
        throw std::length_error("Crop attempt budget exceeded");
    }
    for (size_t i = 0; i < attempts; ++i) {
        const Window candidate{static_cast<uint32_t>(integer(0, width - crop_width)),
                               static_cast<uint32_t>(integer(0, height - crop_height)), crop_width,
                               crop_height};
        if (!accept || accept(candidate)) {
            return {candidate, i + 1, false};
        }
    }
    return {fallback, attempts, fallback.has_value()};
}

} // namespace didpix::pipe

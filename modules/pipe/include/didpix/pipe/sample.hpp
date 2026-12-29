#pragma once

/// @file
/// @brief Versioned, reproducible augmentation choices independent of worker scheduling.

#include <cstdint>
#include <functional>
#include <optional>
#include <random>
#include <span>
#include <stop_token>
#include <vector>

namespace didpix::pipe {

/// A synchronized group uses one subject ID across sensors and frames.
struct Scope {
    std::uint64_t recipe, seed, subject, variation, stage, draw;
    bool group = false;
    bool operator==(const Scope &) const = default;
};

struct Window {
    std::uint32_t x, y, width, height;
    bool operator==(const Window &) const = default;
};

struct CropChoice {
    std::optional<Window> window;
    std::size_t attempts;
    bool fallback;
    bool operator==(const CropChoice &) const = default;
};

struct SampleLimits {
    std::size_t population = 1u << 24;
    std::size_t attempts = 4096;
    std::stop_token stop = {};
};

/// One stream per independent draw. Version 1 seeds mt19937_64 via seed_seq
/// with version then each scope field in declaration order, low word first.
class Sampler {
public:
    static constexpr std::uint32_t version = 1;
    explicit Sampler(Scope scope, SampleLimits limits = {});

    /// Return the next raw 64-bit word, including zero.
    [[nodiscard]] std::uint64_t word();

    /// Use the top 53 bits for a fraction in [0,1). Reuse a fraction with
    /// interpolate() for correlated parameters in different ranges.
    [[nodiscard]] double unit();
    [[nodiscard]] bool gate(double probability);

    /// Draw uniformly from an inclusive unsigned range, including the full domain.
    [[nodiscard]] std::uint64_t integer(std::uint64_t first, std::uint64_t last);

    /// Sample a finite half-open interval. Equal endpoints give a constant.
    [[nodiscard]] double real(double first, double last);

    /// Select one index with finite, nonnegative relative weights.
    [[nodiscard]] std::size_t choose(std::span<const double> weights);

    /// Draw distinct indices in random order without changing the input population.
    [[nodiscard]] std::vector<std::size_t> subset(std::size_t population, std::size_t count);

    /// Try uniformly placed, fixed-size windows. A supplied fallback must fit
    /// the frame and is used only after all attempts fail the caller's predicate.
    [[nodiscard]] CropChoice crop(std::uint32_t width, std::uint32_t height,
                                  std::uint32_t crop_width, std::uint32_t crop_height,
                                  std::size_t attempts,
                                  const std::function<bool(Window)> &accept = {},
                                  std::optional<Window> fallback = {});

private:
    SampleLimits limits_;
    std::mt19937_64 engine_;
};

/// Resolve a shared fraction in [0,1) without advancing a random stream.
[[nodiscard]] double interpolate(double fraction, double first, double last);

} // namespace didpix::pipe

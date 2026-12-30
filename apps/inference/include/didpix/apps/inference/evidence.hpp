#pragma once

/// @file
/// @brief Freeze model settings, frame identities, mappings and decisions for host persistence.

#include <didpix/apps/inference/tiles.hpp>
#include <didpix/ann/proposal.hpp>
#include <variant>

namespace didpix::apps::inference {

/// The host binds its opaque annotation IDs to an exact frame and model digest.
struct Pin {
    Key key;
    ann::Context context;
    std::string digest;
    bool operator==(const Pin &) const = default;
};

/// Store timings and optional raw captures once per dispatch. Every result,
/// including a negative frame, remains addressable in original delivery order.
class Evidence {
public:
    Evidence(Batch batch, std::vector<Pin> pins, Policy policy = {}, std::stop_token stop = {});
    Evidence(Mosaic mosaic, Pin pin);

    [[nodiscard]] size_t size() const noexcept { return pins_.size(); }

    [[nodiscard]] const Pin &pin(size_t i) const & { return pins_.at(i); }

    [[nodiscard]] const predict::Profile &profile() const &;
    [[nodiscard]] std::span<const predict::Region> rows(size_t i) const &;
    [[nodiscard]] const Decision &decision(size_t i) const &;

    [[nodiscard]] const std::variant<Batch, Mosaic> &delivery() const & noexcept {
        return delivery_;
    }

    const Pin &pin(size_t) const && = delete;
    const predict::Profile &profile() const && = delete;
    std::span<const predict::Region> rows(size_t) const && = delete;
    const Decision &decision(size_t) const && = delete;
    const std::variant<Batch, Mosaic> &delivery() const && = delete;

private:
    std::variant<Batch, Mosaic> delivery_;
    std::vector<Pin> pins_;
    std::vector<Decision> decisions_;
};

} // namespace didpix::apps::inference

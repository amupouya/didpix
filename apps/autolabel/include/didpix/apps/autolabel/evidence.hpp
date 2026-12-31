#pragma once
/// @file
/// @brief Versioned deliveries with independent request, payload and annotation identities.
#include <didpix/apps/autolabel/scope.hpp>
#include <didpix/apps/autolabel/profile.hpp>
#include <didpix/predict/payload.hpp>
#include <functional>

namespace didpix::apps::autolabel {
struct Pin {
    Source source;
    ann::Context context;
    uint64_t epoch;
    bool operator==(const Pin &) const = default;
};

/// The host re-reads current state. Returning no pin revokes the slot.
using Live = std::function<std::optional<Pin>(uint64_t slot)>;

struct Ticket {
    uint64_t slot, attempt;
    Pin pin;
    ProfileRef profile;
    bool operator==(const Ticket &) const = default;
};

void validate(const Ticket &ticket);
[[nodiscard]] bool fresh(const Ticket &ticket, const Live &live);

struct Provenance {
    size_t row = 0;
    std::vector<uint64_t> tiles = {};
    std::optional<double> raw = {};
    std::vector<std::string> flags = {};
};

/// Preserve opaque observations for inspection. Only resolved payloads may change geometry.
class Evidence {
public:
    Evidence(const Ticket &ticket, std::shared_ptr<const predict::Payload> payload,
             Provenance origin = {});
    Evidence(const Ticket &ticket, std::shared_ptr<const ann::Proposal> opaque,
             Provenance origin = {});

    [[nodiscard]] const Ticket &ticket() const & noexcept { return ticket_; }

    [[nodiscard]] const Provenance &origin() const & noexcept { return origin_; }

    [[nodiscard]] const ann::Candidate &candidate() const & noexcept {
        return proposal_->candidate();
    }

    [[nodiscard]] std::shared_ptr<const ann::Proposal> proposal() const noexcept {
        return proposal_;
    }

    [[nodiscard]] std::shared_ptr<const predict::Payload> payload() const noexcept {
        return payload_;
    }

    [[nodiscard]] size_t bytes() const noexcept { return bytes_; }

private:
    Ticket ticket_;
    Provenance origin_;
    std::shared_ptr<const ann::Proposal> proposal_;
    std::shared_ptr<const predict::Payload> payload_;
    size_t bytes_ = 0;
};

struct Delivery {
    Ticket ticket;
    std::vector<Evidence> items;
    bool complete = true;
};

/// Consume typed task observations. The producer supplies IDs, score semantics and source geometry.
/// A stale empty response is also rejected. No model execution or annotation mutation occurs here.
[[nodiscard]] Delivery propose(const Ticket &, std::vector<predict::Observation>, const Live &,
                               std::stop_token stop = {});

/// Bind already selected v1 detections in their original order with explicit human target IDs.
struct Destination {
    uint64_t payload;
    ann::ObjectKey object;
    ann::ShapeId shape;
};

[[nodiscard]] Delivery restore(const Ticket &, std::span<const predict::Suggestion>,
                               std::span<const Destination>, const ann::ShapeSource &,
                               std::stop_token stop = {});
} // namespace didpix::apps::autolabel

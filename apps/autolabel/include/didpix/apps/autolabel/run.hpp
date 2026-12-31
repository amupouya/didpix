#pragma once
/// @file
/// @brief Synchronous dispatch. Hosts retain sessions, transport and credential ownership.
#include <didpix/apps/autolabel/evidence.hpp>
#include <didpix/apps/autolabel/prompt.hpp>
#include <chrono>

namespace didpix::apps::autolabel {
using Deadline = std::chrono::steady_clock::time_point;
enum class Field : unsigned { pixels = 1, prompts = 2, spatial = 4, features = 8 };

struct Grant {
    ProfileRef profile;
    std::vector<Ticket> requests;
    unsigned fields;
    Deadline expires;
    /// The host checks revocation again inside the transport immediately before transmission.
    std::function<bool()> valid;
};

using Service = std::function<std::vector<Delivery>(std::span<const Ticket>, unsigned, Deadline,
                                                    std::stop_token)>;
/// Strict one-to-one response matching. No partial reply or implicit retry.
[[nodiscard]] std::vector<Delivery> hosted(std::span<const Ticket>, unsigned fields, const Grant &,
                                           const Live &, const Service &,
                                           std::stop_token stop = {});

namespace detail {
using Requests = std::span<const Ticket>;
void current(Requests, const Live &, std::stop_token);
void check(Requests, const ProfileRef &, Route);
} // namespace detail
} // namespace didpix::apps::autolabel

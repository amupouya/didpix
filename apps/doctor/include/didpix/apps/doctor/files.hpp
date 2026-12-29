#pragma once

/// @file
/// @brief Inspect explicitly supplied resources without directory traversal.

#include <didpix/apps/doctor/report.hpp>
#include <didpix/fmt/layout.hpp>
#include <didpix/fmt/profile.hpp>
#include <didpix/media/seq.hpp>

namespace didpix::apps::doctor {

struct Asset {
    data::Ref sample;
    data::Id role;
    media::Format expected = media::Format::unknown;
    std::optional<data::Extent> extent;
};

/// The reader callback receives the original input position. Its bytes must
/// survive until the next call. Decode one still image or TIFF plane at a time.
/// The report token controls cancellation. Budget failures propagate.
void files(Report &report, std::span<const Asset> assets, const media::OpenFrame &open,
           media::Limits limits = {});

/// Inspect path collisions, missing and orphan sidecars. Sample bindings are
/// aligned to inventory positions, with null entries for unbound resources.
void sidecars(Report &report, const fmt::Layout &layout, const fmt::PairRule &rule,
              std::span<const std::optional<data::Ref>> samples);

/// Retain disagreement between the declared annotation dialect and the probe.
/// The probe is produced by fmt from structural evidence, never by file suffix alone.
void format(Report &report, Location where, const fmt::ProfileKey &expected,
            const fmt::Match &match);

} // namespace didpix::apps::doctor

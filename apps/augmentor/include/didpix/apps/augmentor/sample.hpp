#pragma once

/// @file
/// @brief Draw stable per-stage choices and retain the concrete crop or effect value.

#include <didpix/apps/augmentor/recipe.hpp>

namespace didpix::apps::augmentor {

/// The recipe and source revisions identify immutable host resources.
/// A skipped stage records only its gate. Following crops see the actual frame.
class Sample {
public:
    Sample(Recipe recipe, Source source, Seed seed, std::stop_token stop = {});
    /// Reopen host-persisted choices against the same immutable recipe revision.
    /// Validate draw domains and frame transitions without invoking a sampler.
    Sample(Recipe recipe, Source source, Seed seed, pipe::Recording saved);

    [[nodiscard]] const Recipe &recipe() const & noexcept { return recipe_; }

    const Recipe &recipe() const && = delete;

    [[nodiscard]] Source source() const noexcept { return source_; }

    [[nodiscard]] Seed seed() const noexcept { return seed_; }

    [[nodiscard]] const pipe::Recording &record() const & noexcept { return *record_; }

    const pipe::Recording &record() const && = delete;

private:
    Recipe recipe_;
    Source source_;
    Seed seed_;
    std::shared_ptr<const pipe::Recording> record_;
};

} // namespace didpix::apps::augmentor

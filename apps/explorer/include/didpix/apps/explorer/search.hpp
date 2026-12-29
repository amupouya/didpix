#pragma once

/// @file
/// @brief Compare paged revisions, browse objects and rank visual candidates.

#include <didpix/apps/explorer/page.hpp>
#include <didpix/ann/object.hpp>
#include <didpix/data/diff.hpp>
#include <didpix/data/stats.hpp>
#include <didpix/img/hash.hpp>

namespace didpix::apps::explorer {

struct Gallery {
    data::Selection objects;
    data::Distribution distribution;
};

/// Distribution covers all samples on this page, including empty and unknown rows.
/// The optional class filter narrows only the gallery. Multilabel objects appear once.
[[nodiscard]] Gallery gallery(const Page &page, std::optional<data::Id> label = {},
                              ann::Layer layer = ann::Layer::annotation, data::Limits limits = {});

struct Changes {
    data::Differences differences;
    std::vector<data::Subject> expired;
};

/// Report old image cache entries by role. A changed asset or metadata revision
/// expires its preview. A renamed file with the same pinned asset can reuse pixels.
[[nodiscard]] Changes changes(const data::Snapshot &before, const data::Snapshot &after,
                              std::size_t count = 64, std::optional<data::DiffCursor> cursor = {},
                              data::Limits limits = {
                                  .rows = 4096, .bytes = 8u << 20, .output = 1024});

/// One pHash per sample or object crop. Use the same grayscale preprocessing
/// revision for the entire query. An absent value means no usable descriptor.
struct Signature {
    data::Subject subject;
    data::Version profile;
    std::optional<img::Hash> hash;
};

/// Compute the perceptual fingerprint from an already prepared gray u8 view.
[[nodiscard]] Signature signature(data::Subject subject, data::Version profile, img::View gray);

struct Neighbor {
    int distance;
    data::Subject subject;
    auto operator<=>(const Neighbor &) const = default;
};

struct Ranking {
    std::vector<Neighbor> candidates;
    std::size_t missing = 0;
};

/// Search only the supplied selection, in its exact order. Exclude the query
/// itself. Ties resolve by stable subject. Equal hashes never authorize a merge.
[[nodiscard]] Ranking similar(const data::Selection &scope, const Signature &example,
                              std::span<const Signature> rows, std::size_t count = 20,
                              int max_distance = 64, data::Limits limits = {});

} // namespace didpix::apps::explorer

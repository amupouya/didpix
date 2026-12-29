#pragma once

/// @file
/// @brief Bounded perceptual search and independently verified pixel matches.

#include <didpix/data/group.hpp>
#include <didpix/img/hash.hpp>

namespace didpix::apps::cleaner {

struct Print {
    data::Ref ref;
    img::Hash hash;
};

struct Pair {
    data::Ref first, second;
    int distance;
};

/// Use the same gray u8 conversion for the entire collection.
[[nodiscard]] Print fingerprint(data::Ref ref, img::View gray);
/// Find each pair within radius once. The work ceiling counts band collisions,
/// including rejected hits. Exhaustion throws instead of returning partial evidence.
[[nodiscard]] std::vector<Pair> candidates(std::span<const Print> prints, unsigned radius = 6,
                                           std::size_t comparisons = 1u << 24,
                                           data::Limits limits = {});
enum class Match { different, near, exact };

struct Comparison {
    Pair pair;
    Match match;
    double psnr;
};

/// Exact means identical decoded samples. A near match requires aligned
/// integer images and a minimum PSNR across every stored channel.
[[nodiscard]] Comparison compare(Pair pair, img::View first, img::View second, double min_db = 35);
/// Build inspection groups only. A path of near matches proves no endpoint equivalence.
[[nodiscard]] data::Components groups(std::span<const data::Ref> samples,
                                      std::span<const Comparison> results,
                                      bool include_near = false, data::Limits limits = {});

} // namespace didpix::apps::cleaner

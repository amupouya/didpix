#include "driver.hpp"
#include <didpix/apps/cleaner/duplicates.hpp>
#include <didpix/apps/converter/source.hpp>
#include <didpix/geo/box_join.hpp>
#include <algorithm>
#include <array>
#include <cmath>

namespace comparison {
using namespace didpix;

namespace {
// Prepared image groups preserve the original COCO annotation order within
// each image. Count only same-class, earlier witnesses above the threshold.
struct Group {
    size_t offset;
    std::vector<geo::XYXY> boxes;
    std::vector<uint64_t> labels;
};

void conflicts(const Path &input, const Path &output) {
    const auto rows = load<std::array<double, 6>>(input);
    std::vector<Group> groups;
    for (size_t i = 0; i < rows.size(); ++i) {
        auto [id, label, x, y, u, v] = rows[i];
        if (!std::isfinite(label) || label < 0 || label > UINT32_MAX) {
            throw std::invalid_argument("Invalid label");
        }
        if (!i || id != rows[i - 1][0]) {
            groups.push_back({i, {}, {}});
        }
        groups.back().boxes.push_back({x, y, u, v});
        groups.back().labels.push_back(static_cast<uint64_t>(label));
    }
    serve(output, [&] {
        std::vector<uint64_t> counts(rows.size());
        for (const auto &g : groups) {
            geo::visit_overlaps(g.boxes, g.boxes, [&](std::span<const geo::ScoredPair> hits) {
                for (const auto &[pair, iou] : hits) {
                    const auto [i, j] = pair;
                    if (i < j && iou > 0.9 && g.labels[i] == g.labels[j]) {
                        ++counts[g.offset + j];
                    }
                }
            });
        }
        return counts;
    });
}
} // namespace

void catalog(std::string_view task, const Path &input, const Path &output) {
    using Pair = std::array<uint64_t, 2>;
    if (task == "conflicts") {
        conflicts(input, output);
    } else if (task == "coco") {
        serve(output, [&] {
            const apps::converter::Source source(io::Reader(io::File(input)), {1, 1});
            std::vector<Pair> counts;
            counts.reserve(source.size());
            for (const auto &im : source.index().catalog().images) {
                counts.push_back({im.id, source.rows(im.id).size()});
            }
            std::ranges::sort(counts);
            return counts;
        });
    } else {
        const auto hashes = load<uint64_t>(input);
        std::vector<apps::cleaner::Print> prints;
        for (size_t i = 0; i < hashes.size(); ++i) {
            prints.push_back({{{1, i}, 1}, hashes[i]});
        }
        serve(output, [&] {
            const auto matches = apps::cleaner::candidates(prints, 0);
            std::vector<Pair> pairs;
            pairs.reserve(matches.size());
            for (const auto &p : matches) {
                pairs.push_back({p.first.key.id, p.second.key.id});
            }
            return pairs;
        });
    }
}
} // namespace comparison

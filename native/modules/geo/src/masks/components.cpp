#include "detail.hpp"

#include "bands.hpp"

#include <algorithm>
#include <limits>
#include <utility>

namespace didpix::geo {
namespace {
using mask_detail::Band;

// Each band is connected. Join adjacent bands by size and compress the
// parent chain. Root selection does not determine the public label order.
struct Node {
    Band band;
    std::size_t parent, weight = 1, label = 0;
};
std::size_t root(std::vector<Node> &nodes, std::size_t i) {
    while (nodes[i].parent != i) {
        nodes[i].parent = nodes[nodes[i].parent].parent;
        i = nodes[i].parent;
    }
    return i;
}
void join(std::vector<Node> &nodes, std::size_t i, std::size_t j) {
    i = root(nodes, i);
    j = root(nodes, j);
    if (i == j)
        return;
    if (nodes[i].weight < nodes[j].weight)
        std::swap(i, j);
    nodes[j].parent = i;
    nodes[i].weight += nodes[j].weight;
}

std::vector<Node> connect(MaskView mask, Connectivity connectivity) {
    // At equal half-open endpoints the two bands touch diagonally.
    auto before = [&](Band left, Band right) {
        return connectivity == Connectivity::four ? left.x2 <= right.x1 : left.x2 < right.x1;
    };
    std::vector<Node> nodes;
    std::size_t above = 0;
    mask_detail::bands(mask, [&](Band current) {
        const auto i = nodes.size();
        nodes.push_back({current, i});
        // Row order and increasing x allow a single forward sweep.
        while (above < i) {
            const auto prior = nodes[above].band;
            if (prior.y2 > current.y1 || (prior.y2 == current.y1 && !before(prior, current)))
                break;
            ++above;
        }
        for (auto j = above; j < i; ++j) {
            const auto prior = nodes[j].band;
            if (prior.y2 != current.y1 || before(current, prior))
                break;
            join(nodes, i, j);
        }
    });
    return nodes;
}
} // namespace

std::vector<MaskComponent> components(MaskView mask, Connectivity connectivity,
                                      std::span<std::uint32_t> labels) {
    using namespace mask_detail;
    if (connectivity != Connectivity::four && connectivity != Connectivity::eight)
        throw std::invalid_argument("Unknown mask connectivity");
    const auto size = size_of(mask);
    if (!labels.empty())
        check_output(mask, labels, pixels(size));
    require_valid(mask);
    auto nodes = connect(mask, connectivity);
    std::vector<MaskComponent> result;
    std::fill(labels.begin(), labels.end(), 0);
    for (std::size_t i = 0; i < nodes.size(); ++i) {
        const auto band = nodes[i].band;
        auto &label = nodes[root(nodes, i)].label;
        if (!label) {
            result.push_back({band.area(), band.bounds()});
            label = result.size();
        } else {
            auto &item = result[label - 1];
            item.area += band.area();
            item.bounds = enclosing(item.bounds, band.bounds());
        }
        if (!labels.empty()) {
            if (label > std::numeric_limits<std::uint32_t>::max())
                throw std::length_error("Too many mask component labels");
            // A band is always one contiguous interval in the flat grid.
            const auto start = std::uint64_t{band.y1} * size.width + band.x1;
            std::fill_n(labels.data() + start, static_cast<std::size_t>(band.area()),
                        static_cast<std::uint32_t>(label));
        }
    }
    return result;
}
} // namespace didpix::geo

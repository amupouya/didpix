#include <didpix/raster/contours.hpp>
#include <didpix/mask/components.hpp>
#include <didpix/mask/regions.hpp>
#include <algorithm>
#include <limits>

namespace didpix::raster {

namespace {

using Id = std::size_t;
constexpr Id visited = std::numeric_limits<Id>::max();

// Each run supplies two directed vertical sides, left going up (even),
// right going down (odd). A link to the next side implicitly describes
// a horizontal segment. Equal x means a straight vertical continuation.
struct Boundary {
    std::span<const mask::Run> runs;
    const mask::Labels &labels;
    std::vector<Id> next;

    std::uint32_t x(Id side) const {
        const auto &r = runs[side / 2];
        return side % 2 ? r.x1 : r.x0;
    }

    std::uint32_t component(Id side) const {
        const auto &r = runs[side / 2];
        return labels.at({r.x0, r.y});
    }

    // Merge sorted endpoints above and below a row boundary. At a diagonal
    // contact keep different components separate. If the cells already
    // connect elsewhere, split the two background faces instead, avoiding
    // a pinched ring that visits one corner twice.
    void join(Id top, Id middle, Id end, const std::stop_token &stop) {
        auto a = top, b = middle;
        auto take = [&]() {
            if (a == middle) {
                return b++;
            }
            if (b == end) {
                return a++;
            }
            if (x(a) != x(b)) {
                return x(a) < x(b) ? a++ : b++;
            }
            if ((a % 2) == (b % 2)) {
                return a++;
            }
            const bool connected = component(a) == component(b);
            return (a % 2 == 0) == connected ? a++ : b++;
        };
        while (a < middle || b < end) {
            if (((a + b) & 4095u) == 0) {
                mask::checkpoint(stop);
            }
            const auto one = take();
            const auto two = take();
            const bool incoming = (one < middle) == (one % 2 == 1);
            if (incoming) {
                next[one] = two;
            } else {
                next[two] = one;
            }
        }
    }

    void link(const std::stop_token &stop) {
        Id prev = 0, row = 0;
        while (row < runs.size()) {
            mask::checkpoint(stop);
            auto end = row + 1;
            while (end < runs.size() && runs[end].y == runs[row].y) {
                ++end;
            }
            if (row && runs[row - 1].y + 1 != runs[row].y) {
                join(2 * prev, 2 * row, 2 * row, stop);
                prev = row;
            }
            join(2 * prev, 2 * row, 2 * end, stop);
            prev = row;
            row = end;
        }
        join(2 * prev, 2 * row, 2 * row, stop);
    }

    geo::Ring trace(Id start, mask::Cell base, Id &remaining, const std::stop_token &stop) {
        geo::Ring ring;
        auto side = start;
        Id steps = 0;
        do {
            if ((steps++ & 4095u) == 0) {
                mask::checkpoint(stop);
            }
            const auto to = next[side];
            next[side] = visited;
            if (to == visited) {
                throw std::logic_error("Broken contour link");
            }
            if (x(side) != x(to)) {
                if (remaining < 2) {
                    throw std::length_error("Contour corner limit");
                }
                remaining -= 2;
                const double y = base.y + runs[side / 2].y + side % 2;
                ring.push_back({double(base.x + x(side)), y});
                ring.push_back({double(base.x + x(to)), y});
            }
            side = to;
        } while (side != start);
        return ring;
    }
};

geo::Polys build(mask::Runs crop, mask::Cell base, ContourBudget budget,
                 const std::stop_token &stop) {
    const auto runs = crop.spans();
    if (runs.empty()) {
        return {};
    }
    if (runs.size() > std::vector<Id>().max_size() / 2) {
        throw std::length_error("Contour index limit");
    }
    const auto groups = static_cast<std::uint32_t>(std::min<Id>(budget.runs, budget.vertices / 4));
    // The run vector moves into Labels. Its elements and the span above
    // remain live for the lifetime of this local snapshot.
    const mask::Labels labels(std::move(crop), mask::Connectivity::four, {budget.runs, groups},
                              stop);
    Boundary boundary{runs, labels, std::vector<Id>(runs.size() * 2, visited)};
    boundary.link(stop);
    geo::Polys result(labels.groups().size());
    for (Id i = 0; i < boundary.next.size(); ++i) {
        if (boundary.next[i] == visited) {
            continue;
        }
        auto &part = result[boundary.component(i) - 1];
        auto ring = boundary.trace(i, base, budget.vertices, stop);
        // The first side of a row-major cycle is the left edge of an
        // occupied run for a shell, or the right edge before a hole.
        if (i % 2) {
            part.holes.push_back(std::move(ring));
        } else {
            part.shell = std::move(ring);
        }
    }
    mask::checkpoint(stop);
    return result;
}

void check(mask::Shape shape, mask::Window w, const std::stop_token &stop) {
    mask::checkpoint(stop);
    if (mask::extent(shape, w).depth > 1) {
        throw std::invalid_argument("Contours need a single slice");
    }
}

} // namespace

geo::Polys contours(const mask::Dense &input, mask::Window w, ContourBudget budget,
                    const std::stop_token &stop) {
    check(mask::shape(input), w, stop);
    return build(mask::extract(input, w, budget.runs, stop), w.begin, budget, stop);
}

geo::Polys contours(const mask::Runs &input, mask::Window w, ContourBudget budget,
                    const std::stop_token &stop) {
    check(input.shape(), w, stop);
    return build(mask::extract(input, w, budget.runs, stop), w.begin, budget, stop);
}

geo::Polys contours(const mask::Tiles &input, mask::Window w, ContourBudget budget,
                    const std::stop_token &stop) {
    check(input.shape(), w, stop);
    return build(mask::extract(input, w, {budget.tiles, budget.runs}, stop), w.begin, budget, stop);
}

} // namespace didpix::raster

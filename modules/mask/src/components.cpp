#include <didpix/mask/components.hpp>
#include <didpix/mask/regions.hpp>
#include <numeric>
#include <tuple>

namespace didpix::mask {

namespace {

void check(const Runs &r, LabelBudget budget, const std::stop_token &stop) {
    checkpoint(stop);
    if (r.spans().size() > budget.runs) {
        throw std::length_error("Component run budget exhausted");
    }
}

Runs snapshot(const Runs &source, LabelBudget budget, const std::stop_token &stop) {
    check(source, budget, stop);
    return source;
}

// Union by rank with path halving. Never allocate a dense label volume
// unless the caller explicitly supplies one to write().
struct Forest {
    std::vector<std::uint32_t> parent;
    std::vector<std::uint8_t> rank;

    explicit Forest(std::size_t n) : parent(n), rank(n) {
        std::iota(parent.begin(), parent.end(), 0u);
    }

    std::uint32_t root(std::uint32_t i) {
        while (parent[i] != i) {
            parent[i] = parent[parent[i]];
            i = parent[i];
        }
        return i;
    }

    void join(std::uint32_t i, std::uint32_t j) {
        auto a = root(i), b = root(j);
        if (a == b) {
            return;
        }
        if (rank[a] < rank[b]) {
            std::swap(a, b);
        }
        parent[b] = a;
        if (rank[a] == rank[b]) {
            ++rank[a];
        }
    }
};

// Each translation keeps row keys sorted. A monotone cursor therefore
// visits touching row pairs without an index proportional to height or depth.
void connect(Forest &sets, std::span<const Run> rows, unsigned dz, int dy, bool diagonal,
             const std::stop_token &stop) {
    std::size_t first = 0;
    for (std::size_t i = 0; i < rows.size(); ++i) {
        if ((i & 4095u) == 0) {
            checkpoint(stop);
        }
        const auto r = rows[i];
        if (r.z < dz || (dy < 0 && !r.y)) {
            continue;
        }
        const auto z = r.z - dz, y = dy < 0 ? r.y - 1 : dy > 0 ? r.y + 1 : r.y;
        while (first < rows.size()) {
            if ((first & 4095u) == 0) {
                checkpoint(stop);
            }
            const auto v = rows[first];
            if (std::tie(v.z, v.y) > std::tie(z, y)) {
                break;
            }
            if (v.z == z && v.y == y && (diagonal ? v.x1 >= r.x0 : v.x1 > r.x0)) {
                break;
            }
            ++first;
        }
        for (auto j = first; j < rows.size(); ++j) {
            const auto v = rows[j];
            if (v.z != z || v.y != y || (diagonal ? v.x0 > r.x1 : v.x0 >= r.x1)) {
                break;
            }
            if ((j & 4095u) == 0) {
                checkpoint(stop);
            }
            sets.join(static_cast<std::uint32_t>(i), static_cast<std::uint32_t>(j));
        }
    }
}

} // namespace

Labels::Labels(const Runs &source, Connectivity c, LabelBudget b, const std::stop_token &stop)
    : Labels(snapshot(source, b, stop), c, b, stop) {}

Labels::Labels(Runs &&source, Connectivity c, LabelBudget budget, const std::stop_token &stop)
    : source_(std::move(source)) {
    check(source_, budget, stop);
    using enum Connectivity;
    if (c != four && c != eight && c != six && c != eighteen && c != twenty_six) {
        throw std::invalid_argument("Unknown connectivity");
    }
    const auto runs = source_.spans();
    {
        Forest sets(runs.size());
        connect(sets, runs, 0, -1, c != four && c != six, stop);
        if (c == six || c == eighteen || c == twenty_six) {
            connect(sets, runs, 1, 0, c != six, stop);
            if (c != six) {
                connect(sets, runs, 1, -1, c == twenty_six, stop);
                connect(sets, runs, 1, 1, c == twenty_six, stop);
            }
        }
        // Compress all roots before recycling parent storage for output IDs.
        for (std::size_t i = 0; i < runs.size(); ++i) {
            if ((i & 4095u) == 0) {
                checkpoint(stop);
            }
            sets.parent[i] = sets.root(static_cast<std::uint32_t>(i));
        }
        ids_ = std::move(sets.parent);
    }
    std::vector<std::uint32_t> group(runs.size());
    std::vector<Moments> stats;
    for (std::size_t i = 0; i < runs.size(); ++i) {
        if ((i & 4095u) == 0) {
            checkpoint(stop);
        }
        auto &id = group[ids_[i]];
        if (!id) {
            if (stats.size() == budget.components) {
                throw std::length_error("Component count budget exhausted");
            }
            stats.emplace_back();
            id = static_cast<std::uint32_t>(stats.size());
        }
        ids_[i] = id;
        stats[id - 1].add(runs[i]);
    }
    groups_.reserve(stats.size());
    for (const auto &m : stats) {
        if ((groups_.size() & 4095u) == 0) {
            checkpoint(stop);
        }
        groups_.push_back(m.result());
    }
}

std::uint32_t Labels::at(Cell p) const {
    const auto i = source_.lower(p);
    auto rows = source_.spans();
    if (i == rows.size()) {
        return 0;
    }
    const auto r = rows[i];
    return r.z == p.z && r.y == p.y && r.x0 <= p.x ? ids_[i] : 0;
}

Runs Labels::select(std::uint32_t id, std::size_t limit, const std::stop_token &stop) const {
    if (!id || id > groups_.size()) {
        throw std::out_of_range("Unknown component");
    }
    Builder out(shape(), limit);
    const auto rows = source_.spans();
    for (std::size_t i = 0; i < rows.size(); ++i) {
        if ((i & 4095u) == 0) {
            checkpoint(stop);
        }
        if (ids_[i] == id) {
            out.append(rows[i]);
        }
    }
    return std::move(out).finish();
}

void Labels::write(const buf::View<std::uint32_t, 3> &out, const std::stop_token &stop) const {
    const auto s = shape();
    if (out.shape() != buf::View<std::uint32_t, 3>::Shape{s.depth, s.height, s.width}) {
        throw std::invalid_argument("Label output shape mismatch");
    }
    checkpoint(stop);
    if (!cells(s)) {
        return;
    }
    const auto rows = source_.spans();
    std::size_t i = 0;
    for (std::uint32_t z = 0; z < s.depth; ++z) {
        for (std::uint32_t y = 0; y < s.height; ++y) {
            auto p = &out.at({z, y, 0});
            for (std::uint32_t x = 0; x < s.width; ++x) {
                if ((x & 65535u) == 0) {
                    checkpoint(stop);
                }
                const bool hit =
                    i < rows.size() && rows[i].z == z && rows[i].y == y && x >= rows[i].x0;
                *p = hit ? ids_[i] : 0;
                if (hit && x + 1 == rows[i].x1) {
                    ++i;
                }
                if (x + 1 < s.width) {
                    p += out.strides()[2];
                }
            }
        }
    }
}

Labels label(const Dense &source, Connectivity c, LabelBudget budget, const std::stop_token &stop) {
    return Labels(encode(source, budget.runs, stop), c, budget, stop);
}

Labels label(const Tiles &source, Connectivity c, LabelBudget budget, std::size_t max_tiles,
             const std::stop_token &stop) {
    return Labels(extract(source, full(source.shape()), {max_tiles, budget.runs}, stop), c, budget,
                  stop);
}

} // namespace didpix::mask

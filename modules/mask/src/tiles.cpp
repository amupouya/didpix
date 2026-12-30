#include <didpix/mask/tiles.hpp>
#include <algorithm>
#include <array>
#include <tuple>

namespace didpix::mask {

bool Tiles::Order::operator()(Cell a, Cell b) const noexcept {
    return std::tie(a.z, a.y, a.x) < std::tie(b.z, b.y, b.x);
}

Tiles::Tiles(Shape s, Shape b, std::vector<Tile> initial) : shape_(s), block_(b) {
    (void)cells(s);
    if (!b.width || !b.height || !b.depth) {
        throw std::invalid_argument("Empty tile block");
    }
    replace(std::move(initial));
}

Cell Tiles::index(Cell p) const {
    check_cell(shape_, p);
    return {p.x / block_.width, p.y / block_.height, p.z / block_.depth};
}

Window Tiles::bounds(Cell key) const {
    auto start = [](std::uint32_t i, std::uint32_t step, std::uint32_t size) {
        auto x = std::uint64_t{i} * step;
        if (x >= size) {
            throw std::out_of_range("Tile index outside grid");
        }
        return static_cast<std::uint32_t>(x);
    };
    Cell a{start(key.x, block_.width, shape_.width), start(key.y, block_.height, shape_.height),
           start(key.z, block_.depth, shape_.depth)};
    return {a,
            {a.x + std::min(block_.width, shape_.width - a.x),
             a.y + std::min(block_.height, shape_.height - a.y),
             a.z + std::min(block_.depth, shape_.depth - a.z)}};
}

const Runs *Tiles::find(Cell key) const & {
    (void)bounds(key);
    auto it = tiles_.find(key);
    return it == tiles_.end() ? nullptr : &it->second;
}

bool Tiles::occupied(Cell p) const {
    auto tile = find(index(p));
    return tile && tile->occupied({p.x % block_.width, p.y % block_.height, p.z % block_.depth});
}

void Tiles::replace(std::vector<Tile> &&changes, const std::stop_token &stop) {
    checkpoint(stop);
    decltype(tiles_) staged;
    for (auto &tile : changes) {
        checkpoint(stop);
        if (tile.data.shape() != extent(shape_, bounds(tile.index))) {
            throw std::invalid_argument("Wrong tile dimensions");
        }
        if (!staged.try_emplace(tile.index, std::move(tile.data)).second) {
            throw std::invalid_argument("Repeated tile index");
        }
    }
    // Same allocator and nonthrowing comparison. After this checkpoint the
    // commit only erases or transfers existing nodes, with no new allocation.
    checkpoint(stop);
    for (auto it = staged.begin(); it != staged.end();) {
        tiles_.erase(it->first);
        if (it->second.spans().empty()) {
            it = staged.erase(it);
        } else {
            ++it;
        }
    }
    tiles_.merge(staged);
}

namespace {

// Runs revisit the same columns across neighboring scanlines. Map nodes
// stay valid on insertion, so a collision costs a lookup, never a new tile.
// Scratch stays constant even for a sparse grid spanning UINT32_MAX cells.
class Partition {
public:
    using Parts = std::map<Cell, Builder, Tiles::Order>;
    Parts parts;

    Builder &builder(const Tiles &grid, Cell key, TileBudget budget) {
        auto &slot = columns_[key.x % columns_.size()];
        if (slot && slot->first == key) {
            return slot->second;
        }
        auto it = parts.lower_bound(key);
        if (it == parts.end() || it->first != key) {
            if (parts.size() >= budget.tiles) {
                throw std::length_error("Tile count budget exhausted");
            }
            const auto shape = extent(grid.shape(), grid.bounds(key));
            it = parts.try_emplace(it, key, shape, budget.runs);
        }
        slot = &*it;
        return slot->second;
    }

private:
    std::array<Parts::value_type *, 256> columns_{};
};

} // namespace

Tiles partition(const Runs &input, Shape block, TileBudget budget, const std::stop_token &stop) {
    Tiles grid(input.shape(), block);
    Partition split;
    for (auto r : input.spans()) {
        // Canonical source runs are already in bounds. Only X changes at a seam.
        Cell key{r.x0 / block.width, r.y / block.height, r.z / block.depth};
        const auto local_y = r.y % block.height;
        const auto local_z = r.z % block.depth;
        auto local_x = r.x0 % block.width;
        auto remaining = r.x1 - r.x0;
        while (remaining) {
            checkpoint(stop);
            if (!budget.runs) {
                throw std::length_error("Tile span budget exhausted");
            }
            const auto length = std::min(remaining, block.width - local_x);
            split.builder(grid, key, budget).append({local_z, local_y, local_x, local_x + length});
            --budget.runs;
            remaining -= length;
            local_x = 0;
            ++key.x;
        }
    }
    std::vector<Tile> tiles;
    tiles.reserve(split.parts.size());
    for (auto &[key, builder] : split.parts) {
        tiles.push_back({key, std::move(builder).finish()});
    }
    grid.replace(std::move(tiles), stop);
    return grid;
}

} // namespace didpix::mask

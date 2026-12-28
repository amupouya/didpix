#include <didpix/mask/tiles.hpp>
#include <algorithm>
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

Tiles partition(const Runs &input, Shape block, TileBudget budget, const std::stop_token &stop) {
    Tiles grid(input.shape(), block);
    std::map<Cell, Builder, Tiles::Order> parts;
    for (auto r : input.spans()) {
        auto x = r.x0;
        while (x < r.x1) {
            checkpoint(stop);
            const auto key = grid.index({x, r.y, r.z});
            const auto box = grid.bounds(key);
            const auto end = std::min(r.x1, box.end.x);
            if (!budget.runs) {
                throw std::length_error("Tile span budget exhausted");
            }
            auto it = parts.lower_bound(key);
            if (it == parts.end() || it->first != key) {
                if (parts.size() >= budget.tiles) {
                    throw std::length_error("Tile count budget exhausted");
                }
                it = parts.try_emplace(it, key, extent(input.shape(), box), budget.runs);
            }
            it->second.append(
                {r.z - box.begin.z, r.y - box.begin.y, x - box.begin.x, end - box.begin.x});
            --budget.runs;
            x = end;
        }
    }
    std::vector<Tile> tiles;
    tiles.reserve(parts.size());
    for (auto &[key, builder] : parts) {
        tiles.push_back({key, std::move(builder).finish()});
    }
    grid.replace(std::move(tiles), stop);
    return grid;
}

} // namespace didpix::mask

#pragma once

/// @file
/// @brief Sparse masks partitioned into independently addressable blocks.

#include <didpix/mask/dense.hpp>
#include <didpix/mask/runs.hpp>
#include <map>

namespace didpix::mask {

/// A tile index addresses blocks, not cells. Runs use tile-local coordinates.
struct Tile {
    Cell index;
    Runs data;
};

/// Bound the number of blocks and their combined run count separately.
struct TileBudget {
    std::size_t tiles, runs;
};

/// Sparse regular grid. An absent tile is entirely background. Edge tiles
/// are clipped to the logical grid. No two tiles own the same cell.
class Tiles {
public:
    Tiles(Shape shape, Shape block, std::vector<Tile> initial = {});

    [[nodiscard]] Shape shape() const noexcept { return shape_; }

    [[nodiscard]] Shape block() const noexcept { return block_; }

    /// Count stored tiles, excluding implicit background.
    [[nodiscard]] std::size_t size() const noexcept { return tiles_.size(); }

    /// Map a global cell to its containing block index.
    [[nodiscard]] Cell index(Cell p) const;

    /// Return global half-open bounds clipped at the grid edges.
    [[nodiscard]] Window bounds(Cell index) const;

    /// Borrow until that tile is replaced or the source is destroyed.
    [[nodiscard]] const Runs *find(Cell index) const &;
    const Runs *find(Cell index) const && = delete;

    /// Treat missing tiles as background.
    [[nodiscard]] bool occupied(Cell p) const;

    /// Pass a temporary or move the replacement list. Staging consumes its data.
    /// Apply a group once all replacements have been validated and allocated.
    /// Empty data clears a tile. Duplicate keys are rejected, even when empty.
    void replace(std::vector<Tile> &&changes, const std::stop_token &stop = {});

    /// Visit stored tiles intersecting the window in tile Z,Y,X order.
    /// The visitor must leave this grid unchanged for the duration of traversal.
    template <class Visit>
    void visit(Window w, Visit &&visitor, const std::stop_token &stop = {}) const {
        const auto size = extent(shape_, w);
        checkpoint(stop);
        if (!cells(size)) {
            return;
        }
        const auto lo = index(w.begin), last = index({w.end.x - 1, w.end.y - 1, w.end.z - 1});
        auto it = tiles_.lower_bound(lo);
        while (it != tiles_.end()) {
            checkpoint(stop);
            const auto key = it->first;
            if (key.z > last.z) {
                break;
            }
            if (key.y > last.y || (key.y == last.y && key.x > last.x)) {
                if (key.z == last.z) {
                    break;
                }
                it = tiles_.lower_bound({lo.x, lo.y, key.z + 1});
            } else if (key.y < lo.y || key.x < lo.x) {
                it = tiles_.lower_bound({lo.x, key.y < lo.y ? lo.y : key.y, key.z});
            } else if (key.x > last.x) {
                it = tiles_.lower_bound({lo.x, key.y + 1, key.z});
            } else {
                visitor(key, it->second);
                ++it;
            }
        }
        checkpoint(stop);
    }

    struct Order {
        bool operator()(Cell a, Cell b) const noexcept;
    };

private:
    Shape shape_, block_;
    std::map<Cell, Runs, Order> tiles_;
};

/// Split spans at tile seams. Budgets cover nonempty blocks and the total
/// number of resulting local spans, independent of empty grid volume.
[[nodiscard]] Tiles partition(const Runs &input, Shape block, TileBudget budget,
                              const std::stop_token &stop = {});

} // namespace didpix::mask

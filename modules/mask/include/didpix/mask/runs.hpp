#pragma once

/// @file
/// @brief Canonical scanline intervals and conversions to and from dense binary grids.

#include <didpix/mask/dense.hpp>
#include <vector>

namespace didpix::mask {

/// Owned, validated foreground intervals. Background is implicit. Each row
/// has strictly separated, maximal intervals in increasing X order. Rows
/// follow Z then Y. This integer representation is independent of wire formats.
class Runs {
public:
    /// Accept only ordered maximal intervals inside the supplied shape.
    explicit Runs(Shape shape, std::vector<Run> runs = {});

    [[nodiscard]] Shape shape() const noexcept { return shape_; }

    /// Borrow the canonical run sequence for the lifetime of this owner.
    [[nodiscard]] std::span<const Run> spans() const & noexcept { return runs_; }

    std::span<const Run> spans() const && = delete;

    /// Test a cell without unpacking its row.
    [[nodiscard]] bool occupied(Cell p) const;

    /// First interval containing or following the cell in scan order.
    [[nodiscard]] std::size_t lower(Cell p) const;
    bool operator==(const Runs &) const = default;

private:
    friend class Builder;
    Shape shape_;
    std::vector<Run> runs_;
};

/// Feed ordered, disjoint spans. Adjacent spans coalesce before charging
/// the record limit. No partial result is published by encode on failure.
class Builder {
public:
    Builder(Shape shape, std::size_t max_runs) : out_(shape), limit_(max_runs) {}

    /// Coalesce touching intervals on the same scanline.
    void append(Run r);

    /// Transfer the completed interval sequence to its new owner.
    [[nodiscard]] Runs finish() && { return std::move(out_); }

private:
    Runs out_;
    std::size_t limit_;
};

/// Compress a binary grid subject to a limit on the final interval count.
[[nodiscard]] Runs encode(const Dense &input, std::size_t max_runs,
                          const std::stop_token &stop = {});

/// Write all logical bytes, leaving padding untouched.
void decode(const Runs &input, const Writable &output, const std::stop_token &stop = {});

/// Decode a global window into a window-sized destination.
void read(const Runs &input, Window window, const Writable &output,
          const std::stop_token &stop = {});

/// Emit absolute clipped intervals. Binary searches skip unrelated prefixes,
/// row suffixes and planes without a dense per-row index.
template <class Emit>
void scan(const Runs &input, Window w, Emit &&emit, const std::stop_token &stop = {}) {
    const auto size = extent(input.shape(), w);
    checkpoint(stop);
    if (!cells(size)) {
        return;
    }
    const auto [lo, hi] = w;
    const auto spans = input.spans();
    auto i = input.lower(lo);
    std::size_t visited = 0;
    while (i < spans.size()) {
        if ((visited++ & 4095u) == 0) {
            checkpoint(stop);
        }
        auto r = spans[i];
        if (r.z >= hi.z) {
            break;
        }
        if (r.y >= hi.y) {
            if (r.z + 1 >= hi.z) {
                break;
            }
            i = input.lower({lo.x, lo.y, r.z + 1});
            continue;
        }
        if (r.y < lo.y || r.x1 <= lo.x) {
            i = input.lower({lo.x, r.y < lo.y ? lo.y : r.y, r.z});
            continue;
        }
        if (r.x0 >= hi.x) {
            if (r.y + 1 < hi.y) {
                i = input.lower({lo.x, r.y + 1, r.z});
            } else if (r.z + 1 < hi.z) {
                i = input.lower({lo.x, lo.y, r.z + 1});
            } else {
                break;
            }
            continue;
        }
        if (r.x0 < lo.x) {
            r.x0 = lo.x;
        }
        if (r.x1 > hi.x) {
            r.x1 = hi.x;
        }
        emit(r);
        ++i;
    }
    checkpoint(stop);
}

} // namespace didpix::mask

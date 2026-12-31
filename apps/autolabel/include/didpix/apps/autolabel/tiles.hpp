#pragma once
/// @file
/// @brief Complete source-space selection and explicit seam evidence.
#include <didpix/apps/autolabel/local.hpp>
#include <didpix/predict/nms.hpp>
#include <didpix/predict/tiles.hpp>

namespace didpix::apps::autolabel {
struct Mosaic {
    Ticket ticket;
    std::vector<predict::Region> rows;
    predict::Filtered selected;
    /// Pairs of touching same-class fragments on different tiles, never implicit unions.
    std::vector<std::pair<size_t, size_t>> unresolved;
};

/// Accept restored rows from bounded window readers, including empty windows.
/// A tile has a one-based ID. Final ordering is independent of arrival order.
class Tiles {
public:
    Tiles(Ticket ticket, int width, int height, predict::Grid grid);

    [[nodiscard]] const predict::Windows &windows() const & { return windows_; }

    const predict::Windows &windows() const && = delete;
    void add(size_t id, std::vector<predict::Region> rows);
    [[nodiscard]] Mosaic finish(const Live &, predict::Cutoffs policy = {},
                                size_t comparisons = 1u << 20, std::stop_token stop = {}) &&;

private:
    Ticket ticket_;
    predict::Windows windows_;
    std::vector<std::optional<std::vector<predict::Region>>> tiles_;
    size_t count_ = 0, retained_ = 0;
};

/// One borrowed image. For windowed storage use Tiles::windows() with the host's reader.
[[nodiscard]] Mosaic tiled(const Detector &, const Ticket &, img::View, predict::Grid, const Live &,
                           predict::Cutoffs policy = {}, std::stop_token stop = {});
/// A positive correspondence must be supplied by the caller, independent of edge contact.
[[nodiscard]] ann::Region stitch(const Evidence &, const Evidence &, uint64_t correspondence,
                                 size_t max_runs, std::stop_token stop = {});
} // namespace didpix::apps::autolabel

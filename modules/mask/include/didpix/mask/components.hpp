#pragma once

/// @file
/// @brief Connected foreground components with stable labels across representations.

#include <didpix/mask/measure.hpp>
#include <didpix/buf/view.hpp>

namespace didpix::mask {

/// Four and eight work within each slice. Six shares faces, eighteen adds
/// edges and twenty-six adds corners across slices.
enum class Connectivity : std::uint8_t {
    four = 4,
    eight = 8,
    six = 6,
    eighteen = 18,
    twenty_six = 26
};

/// Limit retained runs and final components after resolving all bridges.
struct LabelBudget {
    std::uint32_t runs, components;
};

/// Owned snapshot. Zero is background. Foreground labels start at one
/// in first-occurrence order, independent of tile layout.
class Labels {
public:
    Labels(const Runs &source, Connectivity connectivity, LabelBudget budget,
           const std::stop_token &stop = {});
    Labels(Runs &&source, Connectivity connectivity, LabelBudget budget,
           const std::stop_token &stop = {});

    [[nodiscard]] Shape shape() const noexcept { return source_.shape(); }

    /// The metrics at index i describe foreground label i + 1.
    [[nodiscard]] std::span<const Metrics> groups() const & noexcept { return groups_; }

    std::span<const Metrics> groups() const && = delete;

    /// Return zero for a background cell.
    [[nodiscard]] std::uint32_t at(Cell cell) const;

    /// Return the selected component in original grid coordinates.
    [[nodiscard]] Runs select(std::uint32_t label, std::size_t max_runs,
                              const std::stop_token &stop = {}) const;

    /// Expand into Z,Y,X storage including background. Discard on failure.
    void write(const buf::View<std::uint32_t, 3> &output, const std::stop_token &stop = {}) const;

private:
    Runs source_;
    std::vector<std::uint32_t> ids_;
    std::vector<Metrics> groups_;
};

/// Label dense binary cells within the supplied run and component limits.
[[nodiscard]] Labels label(const Dense &source, Connectivity connectivity, LabelBudget budget,
                           const std::stop_token &stop = {});

/// Resolve connections across tile seams before assigning final labels.
[[nodiscard]] Labels label(const Tiles &source, Connectivity connectivity, LabelBudget budget,
                           std::size_t max_tiles, const std::stop_token &stop = {});

} // namespace didpix::mask

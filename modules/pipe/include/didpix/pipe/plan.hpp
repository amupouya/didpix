#pragma once

/// @file
/// @brief Dimension checks, reusable buffer lifetimes and preview support.

#include <didpix/pipe/graph.hpp>

namespace didpix::pipe {

/// A compact CPU value. Dynamic axes may shrink at execution time but may
/// never exceed these extents. A rank-zero value occupies one element.
struct Layout {
    std::vector<std::size_t> shape;
    std::size_t item;
    bool dynamic = false;
    bool operator==(const Layout &) const = default;

    /// Validate dimensions and multiply without unsigned wraparound.
    [[nodiscard]] std::size_t bytes() const;

    /// Require a concrete runtime layout within this signature.
    void check(const Layout &actual) const;
};

struct Descriptor {
    Id node;
    Operation operation;
    std::vector<Layout> outputs;
    std::size_t scratch = 0;
    std::size_t halo = 0;
    bool global = false;
    bool equal_inputs = false;
    bool supported = true;
    std::vector<Layout> inputs = {};
};

struct PlanLimits {
    std::size_t bytes = 1u << 30;
    std::size_t scratch = 1u << 28;
    std::size_t retained = 1u << 30;
};

/// first and last are inclusive positions in the active schedule. A last
/// position one past the schedule pins this buffer for delivery.
struct Buffer {
    Layout layout;
    std::size_t first, last, block;
};

struct Step {
    std::size_t node;
    Descriptor descriptor;
    std::vector<Buffer> outputs;
};

struct Rect {
    std::size_t x, y, width, height;
    bool operator==(const Rect &) const = default;
};

struct Preview {
    Rect requested, support;
    double scale;
    bool approximate;
};

/// Expand a requested region by the resolved neighborhood radius. Global
/// operations read the full frame unless approximation is explicitly allowed.
[[nodiscard]] Preview preview(const Descriptor &descriptor, std::size_t width, std::size_t height,
                              Rect requested, double scale = 1, bool allow_approximation = false);

class Plan {
public:
    /// Source layouts follow recipe order. Each active node needs exactly
    /// one descriptor matching its operation revision. Unused branches allocate nothing.
    Plan(Graph graph, std::vector<Layout> sources, std::vector<Descriptor> descriptors,
         std::span<const Id> outputs, PlanLimits limits = {}, std::stop_token stop = {});

    [[nodiscard]] const Graph &graph() const & noexcept { return graph_; }

    const Graph &graph() const && = delete;

    [[nodiscard]] const Selection &selection() const & noexcept { return selected_; }

    const Selection &selection() const && = delete;

    [[nodiscard]] std::span<const Layout> sources() const & noexcept { return sources_; }

    std::span<const Layout> sources() const && = delete;

    [[nodiscard]] std::span<const Step> steps() const & noexcept { return steps_; }

    std::span<const Step> steps() const && = delete;

    [[nodiscard]] std::span<const std::size_t> blocks() const & noexcept { return blocks_; }

    std::span<const std::size_t> blocks() const && = delete;

    /// Look up the block by recipe node index and local output index.
    [[nodiscard]] const Buffer &buffer(Slot slot) const &;
    const Buffer &buffer(Slot) const && = delete;

    /// Total reserved bytes include block capacity and one shared scratch region.
    [[nodiscard]] std::size_t reserved() const noexcept { return reserved_; }

    [[nodiscard]] std::size_t scratch() const noexcept { return scratch_; }

    /// Declared payload reserved for delivery. Stage aliases share storage.
    /// Dynamic outputs can retain their declared maximum after shrinking.
    [[nodiscard]] std::size_t retained() const noexcept { return retained_; }

private:
    Graph graph_;
    Selection selected_;
    std::vector<Layout> sources_;
    std::vector<Step> steps_;
    std::vector<std::size_t> positions_, blocks_;
    std::size_t reserved_ = 0, scratch_ = 0, retained_ = 0;

    void bind(std::vector<Descriptor> descriptors, std::stop_token stop);
    void allocate(PlanLimits limits, std::stop_token stop);
};

} // namespace didpix::pipe

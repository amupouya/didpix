#pragma once

/// @file
/// @brief Resolve sparse classification and semantic cells to original elements.

#include <didpix/apps/evaluator/roster.hpp>
#include <didpix/eval/confusion.hpp>

namespace didpix::apps::evaluator {

enum class Element { sample, pixel, point, voxel, face, vertex };

struct Cell {
    eval::Id truth;
    std::optional<eval::Id> prediction;
    auto operator<=>(const Cell &) const = default;
};

struct Location {
    data::Ref sample;
    eval::Id element;
    bool operator==(const Location &) const = default;
};

/// Observations use roster-local sample IDs and original element IDs. Ignore
/// rows are never selectable. Abstention remains distinct from class zero.
class Matrix {
public:
    /// Sample classification requires one explicit row per source, including ignored rows.
    Matrix(Roster roster, Element element, std::vector<eval::Observation> rows,
           size_t preview = 4096, data::Limits limits = {});

    [[nodiscard]] Element element() const noexcept { return element_; }

    [[nodiscard]] size_t samples() const noexcept { return roster_.size(); }

    [[nodiscard]] const eval::Confusion &report() const & noexcept { return report_; }

    const eval::Confusion &report() const && = delete;
    /// Read one cell in canonical sample and element order without rescanning.
    [[nodiscard]] std::vector<Location> page(Cell cell, size_t offset, size_t count,
                                             data::Limits limits = {}) const;

private:
    struct Range {
        size_t begin, end;
    };

    Roster roster_;
    Element element_;
    eval::Confusion report_;
    std::map<Cell, Range> ranges_;
    std::vector<eval::Key> index_;
};

} // namespace didpix::apps::evaluator

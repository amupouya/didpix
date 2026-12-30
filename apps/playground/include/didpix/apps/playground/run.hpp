#pragma once

/// @file
/// @brief Run image stages into reusable buffers and inspect transient outputs.

#include <didpix/apps/playground/plan.hpp>
#include <functional>

namespace didpix::apps::playground {

/// The caller binds the full original image to its dataset-qualified version.
/// Storage must remain unchanged during each synchronous call.
struct Original {
    data::Ref ref;
    img::View image;
};

struct Record {
    data::Id id;
    Spec output;
    std::optional<pipe::Placement> placement = {};
    std::optional<double> cutoff = {};
};

/// Both borrows expire at callback return. Copy only values needed for display.
using Inspect = std::function<void(const Record &, const tensor::View &)>;

class Result {
public:
    [[nodiscard]] Spec spec() const noexcept { return spec_; }

    [[nodiscard]] data::Ref source() const noexcept { return source_; }

    [[nodiscard]] const Recipe &recipe() const & noexcept { return recipe_; }

    const Recipe &recipe() const && = delete;
    [[nodiscard]] tensor::View view() const &;
    tensor::View view() const && = delete;
    [[nodiscard]] img::View image() const &;
    img::View image() const && = delete;

    [[nodiscard]] std::span<const Record> records() const & noexcept { return records_; }

    std::span<const Record> records() const && = delete;

private:
    Result(const Plan &plan, data::Ref source);
    friend Result run(const Plan &, Original, const Inspect &, std::stop_token);
    Recipe recipe_;
    Spec spec_;
    data::Ref source_;
    std::vector<std::byte> bytes_;
    std::vector<Record> records_;
};

/// Execute a compiled prefix or whole sequence. No result escapes a failed
/// operation or callback. Disabled steps consume no pixel storage.
[[nodiscard]] Result run(const Plan &plan, Original original, const Inspect &inspect = {},
                         std::stop_token stop = {});

} // namespace didpix::apps::playground

#pragma once

/// @file
/// @brief Read an indexed COCO Instances selection without retaining decoded masks.

#include <didpix/fmt/coco.hpp>
#include <didpix/data/sample.hpp>

namespace didpix::apps::converter {

/// The host binds a dataset sample to an external COCO image explicitly.
struct Image {
    data::Ref sample;
    fmt::coco::Id id;
    bool operator==(const Image &) const = default;
};

/// The reader's backing bytes must stay immutable and alive. File handles
/// are shared. Each scan has independent decoder state and bounded scratch.
class Source {
public:
    Source(io::Reader input, data::Version document, fmt::coco::Limits limits = {});

    [[nodiscard]] data::Version document() const noexcept { return document_; }

    [[nodiscard]] bool resident() const noexcept { return source_.resident(); }

    [[nodiscard]] size_t size() const noexcept { return index().catalog().images.size(); }

    [[nodiscard]] fmt::coco::Image image(fmt::coco::Id id) const;

    /// Borrow indexed identifiers and byte ranges without decoding geometry.
    [[nodiscard]] const fmt::coco::Index &index() const & noexcept { return source_.index(); }

    const fmt::coco::Index &index() const && = delete;

    /// Return annotation row positions in file order. Unknown images throw.
    [[nodiscard]] std::span<const size_t> rows(fmt::coco::Id id) const &;
    std::span<const size_t> rows(fmt::coco::Id) const && = delete;

    /// The callback may inspect the supplied records only during the call.
    void scan(fmt::coco::Id id, const fmt::coco::Receive &receive, size_t capacity = 256,
              std::stop_token stop = {}) const;

    /// Visit a whole table in physical order, sharing one bounded input window.
    void scan_table(fmt::coco::Table table, const fmt::coco::Receive &receive,
                    size_t capacity = 256, std::stop_token stop = {}) const;

private:
    data::Version document_;
    fmt::coco::Document source_;
};
} // namespace didpix::apps::converter

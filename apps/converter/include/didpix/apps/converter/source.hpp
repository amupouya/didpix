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

    [[nodiscard]] size_t size() const noexcept { return images_.size(); }

    [[nodiscard]] fmt::coco::Image image(fmt::coco::Id id) const;

    /// Borrow indexed identifiers and byte ranges without decoding geometry.
    [[nodiscard]] const fmt::coco::Index &index() const & noexcept { return index_; }

    const fmt::coco::Index &index() const && = delete;

    /// Return annotation row positions in file order. Unknown images throw.
    [[nodiscard]] std::span<const size_t> rows(fmt::coco::Id id) const &;
    std::span<const size_t> rows(fmt::coco::Id) const && = delete;

    /// The callback may inspect the supplied records only during the call.
    void scan(fmt::coco::Id id, const fmt::coco::Receive &receive, size_t capacity = 256,
              std::stop_token stop = {}) const;

private:
    io::Reader input_;
    data::Version document_;
    fmt::coco::Limits limits_;
    fmt::coco::Index index_;
    std::vector<std::pair<fmt::coco::Id, size_t>> images_;
};
} // namespace didpix::apps::converter

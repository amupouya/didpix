#pragma once

/// @file
/// @brief Canonical, versioned JSON evidence for exported label rows.

#include <didpix/ann/object.hpp>
#include <didpix/ann/schema.hpp>
#include <didpix/data/sample.hpp>
#include <didpix/fmt/loss.hpp>
#include <didpix/io/reader.hpp>
#include <didpix/io/stream.hpp>
#include <string_view>
#include <vector>

namespace didpix::fmt::sidecar {

/// Source identity survives renumbering, merges and unmapped target classes.
struct Row {
    ann::ObjectKey object;
    ann::ClassId source;
    std::optional<ann::ClassId> target;
    std::optional<std::uint64_t> index;
    bool operator==(const Row &) const = default;
};

struct Field {
    std::string_view name, json;
};

/// All strings and spans are borrowed for one synchronous operation.
/// Attribute values retain the exact JSON text from the source document.
struct View {
    const ExportKey &key;
    data::Ref sample;
    std::uint64_t image;
    std::string_view path, file;
    std::uint32_t width, height;
    std::optional<std::uint64_t> license;
    std::vector<Field> attributes;
    std::span<const Row> rows;
};

/// Stream compact UTF-8 JSON with a bounded scratch buffer. Discard partial
/// output on failure. The sink owns the destination byte budget.
void write(const View &identity, const io::Sink &sink, std::stop_token stop = {});

/// Compare all unread bytes with the canonical encoding, including row order
/// and exact revisions. Reject trailing bytes and alternate JSON spellings.
[[nodiscard]] bool matches(const View &identity, io::Reader reader, std::stop_token stop = {});

/// Ordered, versioned JSON Lines. Borrowed fields must outlive the current
/// record. Each record is the canonical single-image encoding followed by LF.
using EntryAt = std::function<View(std::size_t)>;

void write_manifest(std::size_t count, const EntryAt &entry, const io::Sink &sink,
                    std::stop_token stop = {});

/// Stream-compare every record, including the final LF, without retaining a
/// second copy of the identities or requiring offsets from the original write.
[[nodiscard]] bool matches_manifest(std::size_t count, const EntryAt &entry, io::Reader reader,
                                    std::stop_token stop = {});

} // namespace didpix::fmt::sidecar

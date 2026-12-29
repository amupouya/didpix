#pragma once

#include <didpix/fmt/nus.hpp>
#include <map>
#include <system_error>

namespace didpix::fmt::nus::detail {

using Text = std::string_view;

inline void limit(bool exceeded) {
    if (exceeded) {
        throw std::length_error("nuScenes resource limit");
    }
}

inline void poll(const Limits &limits) {
    if (limits.stop.stop_requested()) {
        throw std::system_error(std::make_error_code(std::errc::operation_canceled));
    }
}

inline void require(bool valid, const Row &row, Text key) {
    if (!valid) {
        throw Invalid(row.kind, row.token, std::string(key));
    }
}

// Token references cross tables. Retain the source identity of each table when resolving a
// selected subset.
struct Index {
    data::Version revision;
    Extensions extensions;
    std::map<Kind, ResourceKey> tables;
    std::vector<Row> rows;
    std::map<std::pair<Kind, Text>, size_t> keys;
    std::map<uint32_t, size_t> categories;
    std::vector<size_t> offsets, links;
    Index(data::Version version, std::span<const Table> sources, Extensions ext,
          const Limits &limits);
    Index(const Index &) = delete;
    size_t resolve(Kind kind, Text token) const;
    void validate(const Limits &limits);
};

} // namespace didpix::fmt::nus::detail

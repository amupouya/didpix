#pragma once

/// @file
/// @brief Source-stable element references and borrowed tensor attributes.

#include <didpix/scene/sensor.hpp>
#include <didpix/tensor/view.hpp>
#include <string>
#include <string_view>
#include <variant>

namespace didpix::scene {

struct Ref {
    Source source;
    Id index;
    bool operator==(const Ref &) const = default;
};

/// A scalar [N] or vector [N,K] column. Keep the tensor backing store
/// alive and unchanged, including padding when columns share a record.
struct Field {
    std::string name;
    tensor::View data;
};

/// Numeric bounds for filtering values of one field.
struct Band {
    double low, high;
};

/// Inclusive numeric band or exact unsigned identity. Exact matching
/// accepts integer fields only, preserving all 64 bits of instance IDs.
struct Condition {
    std::string_view field;
    std::variant<Band, Id> value;
};

class Attributes {
public:
    /// Own metadata and optional original IDs. With no IDs use row numbers.
    Attributes(Source source, std::size_t count, std::vector<Field> fields = {},
               std::vector<Id> ids = {});

    [[nodiscard]] Source source() const noexcept { return source_; }

    [[nodiscard]] std::size_t size() const noexcept { return count_; }

    /// Resolve a local row to its original source identity.
    [[nodiscard]] Ref ref(std::size_t row) const;

    [[nodiscard]] std::span<const Field> fields() const & noexcept { return fields_; }

    std::span<const Field> fields() const && = delete;

    /// Borrow a named field without copying its tensor data.
    [[nodiscard]] const tensor::View &field(std::string_view name) const &;
    const tensor::View &field(std::string_view) const && = delete;

    /// Write one 0/1 selection byte per row. All conditions must match.
    void where(std::span<const Condition> conditions, std::span<std::uint8_t> selected,
               const std::stop_token &stop = {}) const;

    /// Byte-exact gather into a matching compact tensor, preserving row
    /// order and duplicates. No intermediate conversion of unknown fields.
    void gather(std::string_view name, std::span<const std::size_t> rows,
                const tensor::Writable &dest, const std::stop_token &stop = {}) const;

private:
    /// Reject overlapping storage before writing a result.
    void disjoint(std::span<const std::byte> bytes) const;
    Source source_;
    std::size_t count_;
    std::vector<Field> fields_;
    std::vector<Id> ids_;
};

} // namespace didpix::scene

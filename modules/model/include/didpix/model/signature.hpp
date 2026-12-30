#pragma once
/// @file
/// @brief Named tensor contracts with fixed, symbolic and bounded axes.

#include <didpix/tensor/layout.hpp>
#include <optional>
#include <string>
#include <unordered_map>

namespace didpix::model {

/// Bounds are inclusive. Equal bounds represent a fixed dimension, including zero.
struct Dim {
    std::size_t min = 0, max = SIZE_MAX;
    std::string symbol = {};

    static Dim fixed(std::size_t n) { return {n, n}; }

    bool operator==(const Dim &) const = default;
};

/// An absent shape is an unknown rank. An empty shape is a scalar.
/// Layout, units, fields and source order must come from explicit evidence.
struct Port {
    std::string name;
    std::optional<tensor::DType> dtype;
    std::optional<std::vector<Dim>> shape;
    std::string axes = {}, unit = {};
    std::vector<std::string> fields = {}, sensors = {};
    std::string frame = {};
    int native_type = 0;
    bool operator==(const Port &) const = default;
};

using Symbols = std::unordered_map<std::string, std::size_t>;

/// Shared inclusive bounds for the named axes in a signature.
using Bounds = std::unordered_map<std::string, Dim>;

/// Validate an interface before accepting a model or runtime adapter.
class Signature {
public:
    Signature(std::vector<Port> inputs, std::vector<Port> outputs);

    [[nodiscard]] std::span<const Port> inputs() const & noexcept { return inputs_; }

    [[nodiscard]] std::span<const Port> outputs() const & noexcept { return outputs_; }

    std::span<const Port> inputs() const && = delete;
    std::span<const Port> outputs() const && = delete;
    [[nodiscard]] std::size_t input(const std::string &name) const;
    [[nodiscard]] std::size_t output(const std::string &name) const;

    /// Borrow the intersections already checked during construction.
    [[nodiscard]] const Bounds &bounds() const & noexcept { return bounds_; }

    const Bounds &bounds() const && = delete;

    /// A missing optional input is a normal lookup result.
    [[nodiscard]] const Port *find_input(const std::string &name) const &;
    const Port *find_input(const std::string &) const && = delete;
    bool operator==(const Signature &) const = default;

private:
    std::vector<Port> inputs_, outputs_;
    Symbols in_, out_;
    Bounds bounds_;
};

/// Check field and sensor names and the declared scalar type independently of shape.
void validate_metadata(const Port &port);

/// Use a fresh table for each invocation. Discard the table after a mismatch.
void match(const Port &port, tensor::DType type, const tensor::Shape &shape, Symbols &symbols);

/// Match once and retain the checked payload for a binding budget.
[[nodiscard]] std::size_t match_bytes(const Port &port, tensor::DType type,
                                      const tensor::Shape &shape, Symbols &symbols);

/// Return no shape if an axis still needs runtime evidence.
[[nodiscard]] std::optional<tensor::Shape> resolve(const Port &port, const Symbols &symbols);
} // namespace didpix::model

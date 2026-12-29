#pragma once
/// @file
/// @brief Named CPU tensor bindings and bounded output planning without a runtime.
#include <didpix/model/signature.hpp>
#include <didpix/tensor/view.hpp>

namespace didpix::model {

struct Input {
    std::string name;
    tensor::View value;
};

/// Omit storage for an owned result. An explicit shape or supplied storage
/// is required when the output depends on data rather than input extents.
struct Output {
    std::string name;
    std::optional<tensor::Shape> shape = {};
    std::optional<tensor::Writable> storage = {};
};

struct Limits {
    std::size_t inputs = 1u << 30, outputs = 1u << 30;
    std::stop_token stop = {};
};

/// A half-open address range in a single address space. Read-only ranges
/// may overlap. Every writer must be disjoint from all other bindings.
struct Interval {
    std::uintptr_t first, last;
    bool writer;
};

/// Sort in place and reject intersecting destinations before dispatch.
void check_ranges(std::span<Interval> ranges);

struct Slot {
    std::size_t index;
    tensor::DType type;
    tensor::Shape shape;
    std::optional<tensor::Writable> storage;
};

struct Binding {
    std::vector<tensor::View> inputs;
    std::vector<Slot> outputs;
    std::size_t input_bytes = 0, output_bytes = 0, owned_bytes = 0;
};

/// Reorder inputs by name and preserve requested output order. Empty output
/// selection means all outputs. This operation never packs or casts data.
/// Input views may share bytes. No writer may intersect another binding.
[[nodiscard]] Binding prepare(const Signature &signature, std::span<const Input> inputs,
                              std::span<const Output> outputs = {}, Limits limits = {});
} // namespace didpix::model

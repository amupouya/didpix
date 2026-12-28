#pragma once

/// @file
/// @brief Numeric storage encodings and checked conversions between tensor types.

#include <didpix/tensor/view.hpp>
#include <cstring>
#include <stdexcept>

namespace didpix::tensor {

/// Native storage encodings. Half conversion uses round-to-nearest-even.
/// NaN payloads may change on conversion. A same-type copy preserves bits.
struct F16 {
    std::uint16_t bits;
};

/// Raw bfloat16 bits with an eight-bit exponent.
struct BF16 {
    std::uint16_t bits;
};

/// One byte per logical value, restricted to zero and one.
struct Boolean {
    std::uint8_t bits;
};

/// Expand a binary16 value to single precision.
[[nodiscard]] float decode(F16 v);

/// Expand a bfloat16 value to single precision.
[[nodiscard]] float decode(BF16 v);

/// Round directly to binary16 using ties to even.
[[nodiscard]] F16 half(double v);

/// Round directly to bfloat16 using ties to even.
[[nodiscard]] BF16 bfloat(double v);

/// Select once per operation. The visitor has a templated operator()<T>()
/// where T is the native storage encoding, including the three types above.
template <class Visitor> void visit(DType type, Visitor &&f) {
    using enum DType;
    switch (type) {
    case boolean:
        return f.template operator()<Boolean>();
    case u8:
        return f.template operator()<std::uint8_t>();
    case i8:
        return f.template operator()<std::int8_t>();
    case u16:
        return f.template operator()<std::uint16_t>();
    case i16:
        return f.template operator()<std::int16_t>();
    case u32:
        return f.template operator()<std::uint32_t>();
    case i32:
        return f.template operator()<std::int32_t>();
    case u64:
        return f.template operator()<std::uint64_t>();
    case i64:
        return f.template operator()<std::int64_t>();
    case f16:
        return f.template operator()<F16>();
    case bf16:
        return f.template operator()<BF16>();
    case f32:
        return f.template operator()<float>();
    case f64:
        return f.template operator()<double>();
    }
    throw std::invalid_argument("Unknown tensor dtype");
}

/// Decode one complete, possibly unaligned value. Pass a validated storage
/// address for the type selected by visit. Integer precision is retained.
template <class T> [[nodiscard]] auto load(const std::byte *address) {
    T value;
    std::memcpy(&value, address, sizeof(T));
    if constexpr (std::is_same_v<T, F16> || std::is_same_v<T, BF16>) {
        return decode(value);
    } else if constexpr (std::is_same_v<T, Boolean>) {
        if (value.bits > 1) {
            throw std::invalid_argument("Invalid boolean byte");
        }
        return value.bits;
    } else {
        return value;
    }
}

/// Choose whether an out-of-range conversion fails or clamps to the destination range.
enum class Overflow : std::uint8_t { reject, saturate };

/// Convert matching logical shapes. Integral destinations truncate toward
/// zero then enforce the range. NaN to integer always fails, infinities can
/// saturate. Boolean conversion tests nonzero and rejects NaNs. Floating
/// destinations preserve IEEE special values and round overflow to infinity.
/// Output may be partial after a value error or cancellation.
void cast(const View &source, const Writable &dest, Overflow overflow = Overflow::reject,
          const std::stop_token &stop = {});

} // namespace didpix::tensor

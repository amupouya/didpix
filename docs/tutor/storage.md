# Borrow data and compare tensors

[Tutorial](README.md) · [Next · Masks](masks.md)

Link `didpix::buf`, `didpix::tensor.compare`, `didpix::tensor.quant` and
`didpix::io.reader`. A view describes storage someone else owns. Its strides
are measured in **elements**. A reader window uses **bytes**. Keep the
backing array alive and at the same address for every borrowed view.

## Compare two logical rows

This sensor writes two valid bytes followed by a padding byte. The host
reference has no padding. A storage comparison would include two unrelated
bytes. Tensor comparison follows logical row-major indices instead.

```cpp
#include <didpix/buf.hpp>
#include <didpix/io/reader.hpp>
#include <didpix/tensor/compare.hpp>
#include <didpix/tensor/quant.hpp>
#include <array>
#include <iostream>

int main() {
    namespace t = didpix::tensor;
    std::array<unsigned char, 6> raw{1, 2, 99, 3, 5, 99};
    std::array<unsigned char, 4> expected{1, 2, 3, 4};
    didpix::buf::View<unsigned char, 2> matrix(std::span{raw}, {2, 2}, {3, 1});
    auto bytes = std::as_bytes(std::span{raw});
    t::View actual(bytes, t::DType::u8, t::Layout({2, 2}, {3, 1}));
    t::View reference(std::as_bytes(std::span{expected}), t::DType::u8,
                      t::Layout({2, 2}));
    auto diff = t::compare(actual, reference);
    if (!diff.first || diff.mismatches != 1 || matrix.at({1, 1}) != 5) return 1;
    auto row = didpix::io::Reader(bytes).window({3, 2});
    std::cout << *diff.first << ' ' << diff.mean_abs << ' ' << row.remaining() << '\n';
}
```

Expect `3 0.25 2`. The last element differs by one, and four finite pairs
contribute to the mean. Try `t::compare(actual, reference, {1, 0})`.
The mismatch count becomes zero while the measured absolute error remains.
Never dereference `first` without testing it.

## Quantize into a separate destination

The real input and integer output must have the same logical shape.
The scale must be finite and positive. Use one coefficient for the entire
tensor or one per coordinate of a declared axis.

```cpp
#include <didpix/tensor/quant.hpp>
#include <array>

int main() {
    using namespace didpix::tensor;
    float values[]{-.75f, -.25f, .25f, .75f};
    std::array<std::int8_t, 4> codes{};
    const double scale[]{.5};
    const std::int64_t zero[]{3};
    View input(std::as_bytes(std::span{values}), DType::f32, Layout({4}));
    Writable output(std::as_writable_bytes(std::span{codes}), DType::i8, Layout({4}));
    quantize(input, output, {scale, zero});
    return codes == std::array<std::int8_t, 4>{1, 3, 3, 5} ? 0 : 1;
}
```

The division yields −1.5, −0.5, 0.5 and 1.5. Ties round to even **before**
adding the zero point. For [casts](../../modules/tensor/tests/cast.cpp),
choose a deliberate overflow policy. For a [device transfer](../../modules/tensor/tests/device.cpp),
choose the destination device and budget explicitly. Discard partial output
if a conversion fails or is cancelled.

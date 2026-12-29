#include <didpix/mask/dense.hpp>
#include <didpix/buf/access.hpp>
#include <algorithm>

namespace didpix::mask {

namespace {

Shape dimensions(Dense::Shape dims) {
    // Views use slowest-to-fastest axes. Public mask coordinates name width first.
    auto [z, y, x] = dims;
    if (std::max({x, y, z}) > UINT32_MAX) {
        throw std::overflow_error("Mask dimension exceeds uint32");
    }
    return {static_cast<std::uint32_t>(x), static_cast<std::uint32_t>(y),
            static_cast<std::uint32_t>(z)};
}

} // namespace

Dense dense(std::span<const std::uint8_t> bytes, Shape s) {
    return Dense(bytes, {s.depth, s.height, s.width});
}

Writable writable(std::span<std::uint8_t> bytes, Shape s) {
    return Writable(bytes, {s.depth, s.height, s.width});
}

Shape shape(const Dense &v) {
    return dimensions(v.shape());
}

Shape shape(const Writable &v) {
    return dimensions(v.shape());
}

bool occupied(const Dense &input, Cell p) {
    check_cell(shape(input), p);
    auto value = input.at({p.z, p.y, p.x});
    if (value > 1) {
        throw std::invalid_argument("Nonbinary mask byte");
    }
    return value != 0;
}

void validate(const Dense &input, const std::stop_token &stop) {
    scan(input, full(shape(input)), [](Run) {}, stop);
}

void read(const Dense &input, Window w, const Writable &output, const std::stop_token &stop) {
    const auto s = extent(shape(input), w);
    if (s != shape(output)) {
        throw std::invalid_argument("Window output shape mismatch");
    }
    buf::disjoint(input.footprint(), output.footprint());
    checkpoint(stop);
    if (!cells(s)) {
        return;
    }
    const auto [x0, y0, z0] = w.begin;
    for (std::uint32_t z = 0; z < s.depth; ++z) {
        for (std::uint32_t y = 0; y < s.height; ++y) {
            auto src = &input.at({z + z0, y + y0, x0});
            auto dst = &output.at({z, y, 0});
            for (std::uint32_t x = 0; x < s.width; ++x) {
                if ((x & 65535u) == 0) {
                    checkpoint(stop);
                }
                if (*src > 1) {
                    throw std::invalid_argument("Nonbinary mask byte");
                }
                *dst = *src;
                if (x + 1 < s.width) {
                    src += input.strides()[2];
                    dst += output.strides()[2];
                }
            }
        }
    }
}

} // namespace didpix::mask

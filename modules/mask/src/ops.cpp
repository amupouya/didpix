#include <didpix/mask/ops.hpp>
#include <didpix/buf/access.hpp>
#include <tuple>

namespace didpix::mask {

namespace {

// Bit i describes occupancy for i = left + 2*right.
unsigned table(Op op) {
    switch (op) {
    case Op::unite:
        return 0b1110;
    case Op::intersect:
        return 0b1000;
    case Op::subtract:
        return 0b0010;
    case Op::exclusive:
        return 0b0110;
    }
    throw std::invalid_argument("Unknown set operation");
}

void require_same(Shape a, Shape b) {
    if (a != b) {
        throw std::invalid_argument("Mask shape mismatch");
    }
}

struct Events {
    std::span<const Run> remaining;
    bool active = false;

    auto next() const {
        auto r = remaining.front();
        return std::tuple{r.z, r.y, active ? r.x1 : r.x0};
    }

    void toggle() {
        if (active) {
            remaining = remaining.subspan(1);
        }
        active = !active;
    }
};

// Merge boundary events, toggling both inputs at shared endpoints. The
// active bits label the interval leading to the next event on the same row.
template <class Emit>
void sweep(const Runs &a, const Runs &b, Emit emit, const std::stop_token &stop) {
    require_same(a.shape(), b.shape());
    Events left{a.spans()}, right{b.spans()};
    std::uint32_t prev = 0;
    std::size_t steps = 0;
    checkpoint(stop);
    while (!left.remaining.empty() || !right.remaining.empty()) {
        if ((steps++ & 4095u) == 0) {
            checkpoint(stop);
        }
        const auto key =
            right.remaining.empty() || (!left.remaining.empty() && left.next() < right.next())
                ? left.next()
                : right.next();
        auto [z, y, x] = key;
        const unsigned state = left.active + 2u * right.active;
        if (state) {
            emit(Run{z, y, prev, x}, state);
        }
        if (!left.remaining.empty() && left.next() == key) {
            left.toggle();
        }
        if (!right.remaining.empty() && right.next() == key) {
            right.toggle();
        }
        prev = x;
    }
}

template <bool unary, bool write>
Counts transform(const Dense &a, const Dense &b, unsigned bits, const Writable *out,
                 const std::stop_token &stop) {
    auto s = shape(a);
    require_same(s, shape(b));
    if constexpr (write) {
        require_same(s, shape(*out));
        buf::disjoint(a.footprint(), out->footprint());
        if constexpr (!unary) {
            buf::disjoint(b.footprint(), out->footprint());
        }
    }
    checkpoint(stop);
    if (!cells(s)) {
        return {};
    }
    std::uint64_t counts[4]{};
    auto transform_row = [&](std::uint32_t z, std::uint32_t y) {
        auto left = &a.at({z, y, 0});
        auto right = &b.at({z, y, 0});
        auto dest = write ? &out->at({z, y, 0}) : nullptr;
        for (std::uint32_t x = 0; x < s.width; ++x) {
            if ((x & 65535u) == 0) {
                checkpoint(stop);
            }
            unsigned l = *left, r = unary ? 0 : *right;
            if ((l | r) > 1) {
                throw std::invalid_argument("Nonbinary operand");
            }
            const auto state = l + 2 * r;
            if constexpr (write) {
                *dest = (bits >> state) & 1u;
            } else {
                ++counts[state];
            }
            // A reversed view may end at the first byte of storage.
            // Never advance its pointer beyond the last logical cell.
            if (x + 1 < s.width) {
                left += a.strides()[2];
                if constexpr (!unary) {
                    right += b.strides()[2];
                }
                if constexpr (write) {
                    dest += out->strides()[2];
                }
            }
        }
    };

    for (std::uint32_t z = 0; z < s.depth; ++z) {
        for (std::uint32_t y = 0; y < s.height; ++y) {
            transform_row(z, y);
        }
    }
    return {counts[1], counts[3], counts[2]};
}

// Input runs are ordered by (z, y, x). Each call consumes only the current row.
void invert_row(std::span<const Run> &remaining, Builder &out, std::uint32_t z, std::uint32_t y,
                std::uint32_t width, const std::stop_token &stop) {
    checkpoint(stop);
    std::uint32_t x = 0;
    while (!remaining.empty() && remaining.front().z == z && remaining.front().y == y) {
        if ((remaining.size() & 4095u) == 0) {
            checkpoint(stop);
        }
        auto r = remaining.front();
        remaining = remaining.subspan(1);
        if (x < r.x0) {
            out.append({z, y, x, r.x0});
        }
        x = r.x1;
    }
    if (x < width) {
        out.append({z, y, x, width});
    }
}

} // namespace

void combine(const Dense &a, const Dense &b, Op op, const Writable &out,
             const std::stop_token &stop) {
    transform<false, true>(a, b, table(op), &out, stop);
}

void invert(const Dense &a, const Writable &out, const std::stop_token &stop) {
    transform<true, true>(a, a, 1, &out, stop);
}

Counts tally(const Dense &a, const Dense &b, const std::stop_token &stop) {
    return transform<false, false>(a, b, 0, nullptr, stop);
}

Runs combine(const Runs &a, const Runs &b, Op op, std::size_t limit, const std::stop_token &stop) {
    const auto bits = table(op);
    Builder out(a.shape(), limit);
    sweep(
        a, b,
        [&](Run r, unsigned state) {
            if ((bits >> state) & 1u) {
                out.append(r);
            }
        },
        stop);
    return std::move(out).finish();
}

Counts tally(const Runs &a, const Runs &b, const std::stop_token &stop) {
    std::uint64_t counts[4]{};
    sweep(a, b, [&](Run r, unsigned state) { counts[state] += r.x1 - r.x0; }, stop);
    return {counts[1], counts[3], counts[2]};
}

Runs invert(const Runs &a, std::size_t limit, const std::stop_token &stop) {
    const auto s = a.shape();
    Builder out(s, limit);
    checkpoint(stop);
    auto remaining = a.spans();
    if (cells(s)) {
        for (std::uint32_t z = 0; z < s.depth; ++z) {
            for (std::uint32_t y = 0; y < s.height; ++y) {
                invert_row(remaining, out, z, y, s.width, stop);
            }
        }
    }
    return std::move(out).finish();
}

} // namespace didpix::mask

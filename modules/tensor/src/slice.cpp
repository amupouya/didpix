#include <didpix/tensor/slice.hpp>
#include <didpix/buf/size.hpp>
#include <algorithm>
#include <utility>

namespace didpix::tensor {

namespace {

using Step = std::ptrdiff_t;
using Size = std::size_t;

constexpr Size magnitude(Step s) {
    return s < 0 ? Size{0} - static_cast<Size>(s) : static_cast<Size>(s);
}

Step product(Step a, Size n, bool reverse = false) {
    const auto v = buf::mul(magnitude(a), n);
    const bool neg = (a < 0) != reverse;
    if (neg && v == magnitude(std::numeric_limits<Step>::min())) {
        return std::numeric_limits<Step>::min();
    }
    if (!std::in_range<Step>(v)) {
        throw std::overflow_error("Stride product overflow");
    }
    return neg ? -static_cast<Step>(v) : static_cast<Step>(v);
}

Size start_at(const Layout &in, Size i, Size index) {
    if (!in.size()) {
        return in.origin();
    }
    Shape coords(in.rank());
    coords[i] = index;
    return in.offset(coords);
}

} // namespace

Layout slice(const Layout &in, Step dim, Range r) {
    if (!r.step) {
        throw std::invalid_argument("Zero slice step");
    }
    auto shape = in.shape();
    auto strides = in.strides();
    auto i = axis(dim, in.rank());
    const auto n = shape[i];
    const bool rev = r.step < 0;
    // Use a reversed coordinate system for negative steps so even the
    // implicit before-first sentinel and PTRDIFF_MIN require no negation.
    auto bound = [&](Step x) {
        if (x < 0) {
            const auto back = magnitude(x);
            if (back > n) {
                return rev ? n : Size{0};
            }
            return rev ? back - 1 : n - back;
        }
        const auto pos = static_cast<Size>(x);
        if (pos >= n) {
            return rev ? Size{0} : n;
        }
        return rev ? n - 1 - pos : pos;
    };
    const auto lo = r.start ? bound(*r.start) : 0;
    const auto hi = r.stop ? bound(*r.stop) : n;
    shape[i] = hi > lo ? 1 + (hi - lo - 1) / magnitude(r.step) : 0;
    const auto origin = shape[i] ? start_at(in, i, rev ? n - 1 - lo : lo) : in.origin();
    strides[i] = shape[i] > 1 ? product(strides[i], magnitude(r.step), rev) : 0;
    return Layout(std::move(shape), std::move(strides), origin);
}

Layout flip(const Layout &in, Step dim) {
    return slice(in, dim, {{}, {}, -1});
}

Layout select(const Layout &in, Step dim, Step index) {
    auto shape = in.shape();
    auto strides = in.strides();
    auto i = axis(dim, in.rank());
    if (index < 0 && magnitude(index) > shape[i]) {
        throw std::out_of_range("Selection outside axis");
    }
    auto k = index < 0 ? shape[i] - magnitude(index) : static_cast<Size>(index);
    if (k >= shape[i]) {
        throw std::out_of_range("Selection outside axis");
    }
    shape.erase(shape.begin() + i);
    strides.erase(strides.begin() + i);
    return Layout(std::move(shape), std::move(strides), start_at(in, i, k));
}

Layout permute(const Layout &in, std::span<const Step> order) {
    if (order.size() != in.rank()) {
        throw std::invalid_argument("Permutation rank mismatch");
    }
    Shape shape(in.rank());
    Strides strides(in.rank());
    bool used[max_rank]{};
    for (Size i = 0; i < order.size(); ++i) {
        const auto j = axis(order[i], in.rank());
        if (used[j]) {
            throw std::invalid_argument("Repeated axis");
        }
        used[j] = true;
        shape[i] = in.shape()[j];
        strides[i] = in.strides()[j];
    }
    return Layout(std::move(shape), std::move(strides), in.origin());
}

Layout transpose(const Layout &in, Step first, Step second) {
    auto shape = in.shape();
    auto strides = in.strides();
    const auto a = axis(first, in.rank()), b = axis(second, in.rank());
    std::swap(shape[a], shape[b]);
    std::swap(strides[a], strides[b]);
    return Layout(std::move(shape), std::move(strides), in.origin());
}

Layout expand(const Layout &in, Step dim) {
    const auto at = axis(dim, in.rank() + 1);
    auto shape = in.shape();
    auto strides = in.strides();
    shape.insert(shape.begin() + at, 1);
    strides.insert(strides.begin() + at, 0);
    return Layout(std::move(shape), std::move(strides), in.origin());
}

Layout squeeze(const Layout &in, std::optional<Step> dim) {
    if (dim) {
        if (in.shape()[axis(*dim, in.rank())] != 1) {
            throw std::invalid_argument("Expected singleton");
        }
        return select(in, *dim, 0);
    }
    Shape shape;
    Strides strides;
    for (Size i = 0; i < in.rank(); ++i) {
        if (in.shape()[i] != 1) {
            shape.push_back(in.shape()[i]);
            strides.push_back(in.strides()[i]);
        }
    }
    return Layout(std::move(shape), std::move(strides), in.origin());
}

Shape broadcast_shape(const Shape &a, const Shape &b) {
    const auto n = std::max(a.size(), b.size());
    if (n > max_rank) {
        throw std::length_error("Broadcast rank too large");
    }
    Shape shape(n);
    for (Size i = 0; i < n; ++i) {
        const auto x = i < a.size() ? a[a.size() - 1 - i] : 1;
        const auto y = i < b.size() ? b[b.size() - 1 - i] : 1;
        if (x != y && x != 1 && y != 1) {
            throw std::invalid_argument("Incompatible broadcast");
        }
        shape[n - 1 - i] = x == 1 ? y : x;
    }
    (void)buf::elements(shape);
    return shape;
}

Layout broadcast(const Layout &in, Shape shape) {
    if (broadcast_shape(in.shape(), shape) != shape) {
        throw std::invalid_argument("Cannot shrink during broadcast");
    }
    Strides strides(shape.size());
    for (Size i = 0; i < in.rank(); ++i) {
        if (in.shape()[i] != 1) {
            strides[i + shape.size() - in.rank()] = in.strides()[i];
        }
    }
    return Layout(std::move(shape), std::move(strides), in.origin());
}

Layout reshape(const Layout &in, Shape shape) {
    if (shape.size() > max_rank) {
        throw std::length_error("Reshape rank too large");
    }
    if (buf::elements(shape) != in.size()) {
        throw std::invalid_argument("Reshape changes element count");
    }
    Strides strides(shape.size());
    if (in.size() <= 1) {
        return Layout(std::move(shape), std::move(strides), in.origin());
    }
    // Each group of adjacent source axes with a common physical pitch can
    // be split in any way. Never cross a padding or transposition boundary.
    Size target = shape.size();
    for (Size i = in.rank(); i;) {
        --i;
        if (in.shape()[i] == 1) {
            continue;
        }
        auto count = in.shape()[i];
        const auto step = in.strides()[i];
        while (i) {
            if (in.shape()[i - 1] == 1) {
                --i;
                continue;
            }
            const auto outer = in.strides()[i - 1];
            if ((outer < 0) != (step < 0) || magnitude(outer) % count ||
                magnitude(outer) / count != magnitude(step)) {
                break;
            }
            count *= in.shape()[--i];
        }
        Size grouped = 1;
        while (grouped < count && target) {
            --target;
            if (shape[target] == 1) {
                continue;
            }
            strides[target] = product(step, grouped);
            grouped *= shape[target];
        }
        if (grouped != count) {
            throw std::invalid_argument("Reshape requires a copy");
        }
    }
    return Layout(std::move(shape), std::move(strides), in.origin());
}

} // namespace didpix::tensor

#include <didpix/apps/probe/diff.hpp>
#include <didpix/tensor/cast.hpp>
#include <cmath>
#include <limits>

namespace didpix::apps::probe {

namespace {
bool divided(const tensor::View &actual, const tensor::View &ref, const std::stop_token &stop) {
    auto lo = std::numeric_limits<long double>::infinity(), hi = -lo;
    bool ok = true;
    tensor::visit(actual.dtype(), [&]<class A>() {
        tensor::visit(ref.dtype(), [&]<class B>() {
            tensor::blocks(
                actual, ref,
                [&](tensor::Block block) {
                    if (!ok) {
                        return;
                    }
                    for (size_t i = 0; i < block.count; ++i) {
                        long double a = tensor::load<A>(actual.storage().data() +
                                                        (block.a + i * block.da) * sizeof(A));
                        long double b = tensor::load<B>(ref.storage().data() +
                                                        (block.b + i * block.db) * sizeof(B));
                        if (!std::isfinite(a) || !std::isfinite(b) ||
                            std::abs(a * 255 - b) > 1e-5L * std::abs(b)) {
                            ok = false;
                            break;
                        }
                        lo = std::min(lo, b);
                        hi = std::max(hi, b);
                    }
                },
                stop);
        });
    });
    return ok && hi > lo;
}
} // namespace

Delta diff(Capture a, Capture b, tensor::Tolerance tolerance, std::stop_token stop) {
    validate(a);
    validate(b);
    tensor::checkpoint(stop);
    Delta d{a.values.layout().shape() != b.values.layout().shape(),
            a.values.dtype() != b.values.dtype(),
            {}};
    if (!d.shape) {
        d.values = tensor::compare(a.values, b.values, tolerance, stop);
        if (d.values->mismatches && d.values->count == d.values->finite_pairs) {
            d.extra_divide_255 = divided(a.values, b.values, stop);
        }
    }
    return d;
}

Delta aligned(Capture a, Axes ax, size_t i, Capture b, Axes bx, size_t j, tensor::Tolerance t,
              std::stop_token stop) {
    return diff({image(a, ax, i), a.site}, {image(b, bx, j), b.site}, t, stop);
}

} // namespace didpix::apps::probe

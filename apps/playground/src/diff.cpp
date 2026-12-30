#include <didpix/apps/playground/diff.hpp>

#include <algorithm>
#include <cmath>
#include <cstring>

namespace didpix::apps::playground {

namespace {

// All operands are strided subviews of checked HWC or CHW output tensors.
// Load bytes without requiring typed alignment of borrowed image storage.
template <class T>
struct Reader {
    const std::byte *base;
    size_t dx, dy, dc;

    Reader(const tensor::View &v, bool planar) {
        auto &layout = v.layout();
        auto &s = layout.strides();
        base = v.storage().data() + layout.origin() * sizeof(T);
        dx = s[planar ? 2 : 1];
        dy = s[planar ? 1 : 0];
        dc = s[planar ? 0 : 2];
    }

    double get(size_t x, size_t y, size_t c) const {
        T value;
        std::memcpy(&value, base + (dy * y + dx * x + dc * c) * sizeof(T), sizeof(T));
        return value;
    }
};

template <class T>
void measure(Difference &out, const Preview &preview, const Result &replay, double tolerance,
             data::Limits limits) {
    auto spec = preview.full();
    bool planar = spec.axes == img::Axes::chw;
    Reader<T> a(preview.view(), planar), b(region(replay, out.region), planar);
    long double sum = 0;
    int channels = spec.channels();
    for (size_t y = 0; y < out.region.height; ++y) {
        limits.check();
        for (size_t x = 0; x < out.region.width; ++x) {
            double maximum = 0;
            for (int c = 0; c < channels; ++c) {
                double d = std::abs(a.get(x, y, c) - b.get(x, y, c));
                if (!std::isfinite(d)) {
                    throw std::invalid_argument("Nonfinite preview comparison");
                }
                maximum = std::max(maximum, d);
            }
            out.pixels.push_back(maximum);
            out.changed += maximum > tolerance;
            out.peak = std::max(out.peak, maximum);
            sum += maximum;
        }
    }
    out.mean = static_cast<double>(sum / out.pixels.size());
}

} // namespace

Difference diff(const Preview &preview, Original original, double tolerance, size_t workspace,
                data::Limits limits) {
    if (preview.source() != original.ref || !std::isfinite(tolerance) || tolerance < 0) {
        throw std::invalid_argument("Stale original or invalid tolerance");
    }
    auto rect = preview.region().requested;
    size_t bytes = 0;
    auto n = rect.width * rect.height;
    limits.check(n);
    limits.emit(n);
    limits.charge(bytes, n, sizeof(double));
    Plan plan(preview.recipe(), describe(original.image), workspace);
    if (plan.output() != preview.full()) {
        throw std::invalid_argument("Changed preview output layout");
    }
    auto replay = run(plan, original, {}, limits.stop);
    Difference result{rect, 0, 0, 0, {}};
    result.pixels.reserve(n);
    switch (preview.full().dtype) {
    case img::DType::u8:
        measure<std::uint8_t>(result, preview, replay, tolerance, limits);
        break;
    case img::DType::u16:
        measure<std::uint16_t>(result, preview, replay, tolerance, limits);
        break;
    default:
        measure<float>(result, preview, replay, tolerance, limits);
    }
    return result;
}

} // namespace didpix::apps::playground

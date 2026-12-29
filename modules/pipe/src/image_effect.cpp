#include <didpix/pipe/image.hpp>
#include <didpix/img/color.hpp>
#include <didpix/img/edge.hpp>
#include <didpix/img/filter.hpp>

namespace didpix::pipe {

namespace {

// The destination format is part of the operation. No implicit conversion
// to grayscale or to a different bit depth is inserted between filters.
struct Apply {
    img::View source;
    img::Writable dest;
    std::optional<double> cutoff = {};

    void operator()(Color) const { img::color(source, dest); }

    void operator()(const Tone &op) const { img::tone(source, dest, op.curves); }

    void operator()(Saturation op) const { img::saturation(source, dest, op.factor); }

    void operator()(Blur op) const { img::gaussian(source, dest, op.size, op.sigma); }

    void operator()(Sharpen op) const { img::sharpen(source, dest, op.size, op.amount, op.sigma); }

    void operator()(Threshold op) {
        cutoff = img::threshold(source, dest, op.method, op.cutoff, op.invert);
    }

    void operator()(Equalize) const { img::equalize(source, dest); }

    void operator()(Canny op) const {
        img::canny(source, dest, op.low, op.high, op.aperture, op.l2);
    }

    void operator()(Morphology op) const {
        img::morph(source, dest, op.operation, op.width, op.height, op.element, op.iterations);
    }
};

} // namespace

std::optional<double> effect(img::View source, img::Writable dest, const Effect &operation,
                             std::stop_token stop) {
    tensor::checkpoint(stop);
    Apply apply{source, dest};
    std::visit(apply, operation);
    return apply.cutoff;
}

} // namespace didpix::pipe

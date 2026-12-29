#include <didpix/img/view.hpp>
#include <didpix/buf/access.hpp>
#include <limits>
#include <stdexcept>

namespace didpix::img {

int channels(Format f) {
    switch (f) {
    case Format::gray:
        return 1;
    case Format::rgb:
    case Format::bgr:
    case Format::hsv:
    case Format::lab:
    case Format::ycrcb:
        return 3;
    case Format::rgba:
    case Format::bgra:
        return 4;
    }
    throw std::invalid_argument("Unknown pixel format");
}

template <class Byte>
BasicView<Byte>::BasicView(const tensor::BasicView<Byte> &data, Format f)
    : format_(f), type_(data.dtype()) {
    const auto &layout = data.layout();

    // A padded row is valid, but adjacent channels and pixels must still be packed for the
    // image backend.
    const auto &shape = layout.shape();
    const auto &stride = layout.strides();
    const auto n = channels(f);
    if (type_ != DType::u8 && type_ != DType::u16 && type_ != DType::f32) {
        throw std::invalid_argument("Expected u8, u16 or f32 pixels");
    }
    const auto item = tensor::width(type_);
    constexpr auto limit = std::numeric_limits<int>::max();
    if ((shape.size() != 3 && shape.size() != 2) || !shape[0] || !shape[1] || shape[0] > limit ||
        shape[1] > limit / (n * item) ||
        (shape.size() == 2 ? n != 1 : (shape[2] != static_cast<unsigned>(n) || stride[2] != 1)) ||
        stride[1] != n || stride[0] < static_cast<std::ptrdiff_t>(shape[1] * n)) {
        throw std::invalid_argument("Expected nonempty, interleaved HW or HWC pixels");
    }
    rows_ = static_cast<int>(shape[0]);
    cols_ = static_cast<int>(shape[1]);
    step_ = rows_ == 1 ? shape[1] * n * item : static_cast<std::size_t>(stride[0]) * item;
    data_ = data.storage().subspan(layout.origin() * item, data.footprint().size());
    if (reinterpret_cast<std::uintptr_t>(data_.data()) % item) {
        throw std::invalid_argument("Unaligned pixel storage");
    }
}

template <class Byte>
std::span<Byte> BasicView<Byte>::row(int y) const {
    if (y < 0 || y >= rows_) {
        throw std::out_of_range("Image row outside view");
    }
    return data_.subspan(y * step_, cols_ * channels(format_) * tensor::width(type_));
}

template <class Byte>
BasicView<Byte> BasicView<Byte>::roi(int x, int y, int w, int h) const {
    if (x < 0 || y < 0 || w <= 0 || h <= 0 || x > cols_ - w || y > rows_ - h) {
        throw std::out_of_range("Crop outside image");
    }
    const auto pixel = channels(format_) * tensor::width(type_);
    return {data_.subspan(y * step_ + x * pixel, (h - 1) * step_ + w * pixel),
            h,
            w,
            step_,
            format_,
            type_};
}

template <class Byte>
BasicView<const std::byte> BasicView<Byte>::read() const noexcept {
    return {data_, rows_, cols_, step_, format_, type_};
}

template class BasicView<std::byte>;
template class BasicView<const std::byte>;

void check(View a, Writable b, Change change) {
    if ((change != Change::extent && (a.rows() != b.rows() || a.cols() != b.cols())) ||
        (change != Change::format && a.format() != b.format()) ||
        (change != Change::type && a.dtype() != b.dtype())) {
        throw std::invalid_argument("Image output mismatch");
    }
    buf::disjoint(a.bytes(), b.bytes());
}

} // namespace didpix::img

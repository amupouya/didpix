#include <didpix/img/hash.hpp>
#include "cv.hpp"
#include <didpix/img/warp.hpp>
#include <array>

namespace didpix::img {

namespace {

template <int W, int H>
auto thumbnail(View a) {
    detail::gray8(a);
    std::array<std::byte, W * H> data;
    resize(a, Writable({data, DType::u8, tensor::Layout({H, W})}, Format::gray), Sample::area);
    return data;
}

template <class T>
Hash above_mean(const std::array<T, 64> &samples) {
    double sum = 0;
    for (auto value : samples) {
        sum += static_cast<double>(value);
    }
    Hash result = 0;
    for (int i = 0; i < 64; ++i) {
        // A tie leaves the bit clear. This gives a constant patch a stable all-zero average
        // hash.
        if (static_cast<double>(samples[i]) > sum / 64) {
            result |= Hash{1} << i;
        }
    }
    return result;
}

} // namespace

Hash ahash(View a) {
    return above_mean(thumbnail<8, 8>(a));
}

Hash dhash(View a) {
    auto small = thumbnail<9, 8>(a);
    Hash result = 0;
    for (int i = 0; i < 64; ++i) {
        int j = i + i / 8;
        if (small[j] > small[j + 1]) {
            result |= Hash{1} << i;
        }
    }
    return result;
}

Hash phash(View a) {
    auto small = thumbnail<32, 32>(a);
    cv::Mat work;
    cv::Mat(32, 32, CV_8U, small.data()).convertTo(work, CV_32F);
    cv::dct(work, work);
    std::array<float, 64> frequencies;
    for (int i = 0; i < 64; ++i) {
        frequencies[i] = work.at<float>(i / 8, i % 8);
    }
    frequencies[0] = 0;
    return above_mean(frequencies);
}

} // namespace didpix::img

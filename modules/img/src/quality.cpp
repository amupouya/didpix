#include <didpix/img/quality.hpp>
#include "cv.hpp"
#include <didpix/img/hist.hpp>
#include <algorithm>
#include <limits>

namespace didpix::img {

Exposure exposure(View a, int dark, int bright) {
    detail::gray8(a);
    if (dark < 0 || bright > 255 || dark >= bright) {
        throw std::invalid_argument("Invalid exposure thresholds");
    }
    const auto counts = histogram(a);
    const double n = double(a.rows()) * a.cols();
    double sum = 0, lo = 0, hi = 0, var = 0;
    for (int i = 0; i < 256; ++i) {
        sum += i * double(counts[i]);
        if (i <= dark) {
            lo += counts[i];
        }
        if (i >= bright) {
            hi += counts[i];
        }
    }
    const double mean = sum / n;
    for (int i = 0; i < 256; ++i) {
        var += (i - mean) * (i - mean) * counts[i];
    }
    return {mean, std::sqrt(var / n), lo / n, hi / n};
}

namespace {
struct Moments {
    std::int64_t sum = 0;
    std::uint64_t squares = 0;

    void add(int value) {
        sum += value;
        squares += value * value;
    }
};

using Row = const unsigned char *;

// REFLECT_101 repeats the inward neighbor at each edge. A singleton
// dimension contributes zero along that axis.
Moments laplacian_row(Row above, Row row, Row below, int width, const std::stop_token &stop) {
    Moments result;
    const auto edge = [&](int x, int inward) {
        return above[x] + below[x] + 2 * row[inward] - 4 * row[x];
    };
    result.add(edge(0, width > 1 ? 1 : 0));
    if (width == 1) {
        return result;
    }
    result.add(edge(width - 1, width - 2));

    // |L| <= 4 * 255. Even 2048 maximal squares fit a signed 32-bit
    // reduction. Widen once per block and keep the inner loop vectorizable.
    constexpr int block = 2048;
    static_assert(block * 1020LL * 1020 <= std::numeric_limits<int>::max());
    for (int start = 1; start < width - 1;) {
        tensor::checkpoint(stop);
        const int end = start + std::min(block, width - 1 - start);
        int sum = 0, squares = 0;
        for (int x = start; x < end; ++x) {
            const int value = above[x] + below[x] + row[x - 1] + row[x + 1] - 4 * row[x];
            sum += value;
            squares += value * value;
        }
        result.sum += sum;
        result.squares += squares;
        start = end;
    }
    return result;
}
} // namespace

double sharpness(View a, const std::stop_token &stop) {
    detail::gray8(a);
    const auto row = [&](int y) { return reinterpret_cast<Row>(a.row(y).data()); };
    const int last = a.rows() - 1;
    long double sum = 0, squares = 0;
    for (int y = 0; y <= last; ++y) {
        tensor::checkpoint(stop);
        const auto above = row(y == 0 ? std::min(1, last) : y - 1);
        const auto below = row(y == last ? std::max(0, last - 1) : y + 1);
        const auto m = laplacian_row(above, row(y), below, a.cols(), stop);
        sum += m.sum;
        squares += m.squares;
    }
    // Preserve the nonzero mean induced by reflected boundaries.
    const long double n = static_cast<long double>(a.rows()) * a.cols();
    const auto mean = sum / n;
    return static_cast<double>(squares / n - mean * mean);
}

double psnr(View a, View b) {
    if (a.dtype() == DType::f32 || a.dtype() != b.dtype() || a.format() != b.format() ||
        a.rows() != b.rows() || a.cols() != b.cols()) {
        throw std::invalid_argument("Expected matching integer images");
    }
    const double peak = a.dtype() == DType::u8 ? 255 : 65535;
    const double sse = cv::norm(detail::mat(a), detail::mat(b), cv::NORM_L2SQR);
    if (sse == 0) {
        return std::numeric_limits<double>::infinity();
    }
    return 10 * std::log10(peak * peak * a.rows() * a.cols() * channels(a.format()) / sse);
}

} // namespace didpix::img

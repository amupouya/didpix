#include <didpix/mask/measure.hpp>
#include <opencv2/imgproc.hpp>
#include <zlib.h>

#include <array>
#include <chrono>
#include <cmath>
#include <fstream>
#include <iostream>

namespace {
using namespace didpix::mask;
using Clock = std::chrono::steady_clock;

struct Sample {
    std::uint64_t id;
    Shape shape;
    Metrics expected;
    std::vector<std::uint8_t> pixels;
};

// Explicit little-endian fixture fields keep the driver independent of struct padding.
template <class T>
T number(std::istream &input) {
    std::array<unsigned char, sizeof(T)> bytes;
    input.read(reinterpret_cast<char *>(bytes.data()), bytes.size());
    T value = 0;
    for (size_t i = 0; i < bytes.size(); ++i) {
        value |= T(bytes[i]) << (8 * i);
    }
    return value;
}

Sample read_sample(std::istream &input) {
    auto field = [&] { return number<std::uint32_t>(input); };
    Sample s{number<std::uint64_t>(input), {field(), field()}, {}, {}};
    const auto length = field(), area = field();
    const Window bounds{{field(), field()}, {field(), field(), 1}};
    const auto x = number<std::uint64_t>(input), y = number<std::uint64_t>(input);
    const auto size = cells(s.shape);
    if (!size || size > 1024 * 1024 || length > size + 256 || area > size) {
        throw std::invalid_argument("Invalid COCO mask record");
    }
    if (area) {
        s.expected = {area, bounds, Center{double(x) / area + .5, double(y) / area + .5, .5}};
    }
    std::vector<std::uint8_t> compressed(length), bits((size + 7) / 8);
    input.read(reinterpret_cast<char *>(compressed.data()), length);
    uLongf bytes = bits.size();
    if (uncompress(bits.data(), &bytes, compressed.data(), length) != Z_OK ||
        bytes != bits.size()) {
        throw std::invalid_argument("Damaged fixture");
    }
    s.pixels.resize(size);
    for (size_t i = 0; i < size; ++i) {
        s.pixels[i] = (bits[i / 8] >> (i % 8)) & 1;
    }
    return s;
}

Metrics opencv(const Sample &sample) {
    const auto &[w, h, depth] = sample.shape;
    // Values are already 0 or 1. No threshold or binary conversion is needed.
    const cv::Mat view(int(h), int(w), CV_8U, const_cast<std::uint8_t *>(sample.pixels.data()));
    const auto m = cv::moments(view, false);
    if (!m.m00) {
        return {};
    }
    const auto box = cv::boundingRect(view);
    return {std::uint64_t(m.m00), rect(box.x, box.y, box.x + box.width, box.y + box.height),
            Center{m.m10 / m.m00 + .5, m.m01 / m.m00 + .5, .5}};
}

Metrics native(const Sample &sample) {
    return measure(dense(sample.pixels, sample.shape));
}

void verify(const Sample &s, const Metrics &result) {
    const auto &wanted = s.expected;
    if (result.count != wanted.count || result.bounds != wanted.bounds ||
        bool(result.centroid) != bool(wanted.centroid) ||
        (wanted.centroid && !(std::abs(result.centroid->x - wanted.centroid->x) <= 1e-10 &&
                              std::abs(result.centroid->y - wanted.centroid->y) <= 1e-10 &&
                              result.centroid->z == .5))) {
        throw std::runtime_error("Wrong result for COCO annotation " + std::to_string(s.id));
    }
}

// Each side sees the same decoded inputs. Reverse the order on alternate
// batches. Elapsed time excludes unpacking and the independent NumPy checks.
template <class Operation>
auto time_batch(std::span<const Sample> batch, Operation operation) {
    std::array<Metrics, 32> results{};
    const auto start = Clock::now();
    for (size_t i = 0; i < batch.size(); ++i) {
        results[i] = operation(batch[i]);
    }
    const auto elapsed = Clock::now() - start;
    for (size_t i = 0; i < batch.size(); ++i) {
        verify(batch[i], results[i]);
    }
    return std::chrono::duration_cast<std::chrono::nanoseconds>(elapsed).count();
}

void compare(std::istream &input) {
    std::vector<Sample> batch;
    batch.reserve(32);
    constexpr size_t count = 36781;
    std::uint64_t cells_total = 0;
    for (size_t i = 0; i < count;) {
        batch.clear();
        size_t pixels = 0;
        while (batch.size() < 32 && i < count) {
            batch.push_back(read_sample(input));
            pixels += batch.back().pixels.size();
            ++i;
        }
        cells_total += pixels;
        const bool first = ((i - 1) / 32) % 2 == 0;
        const auto a = time_batch(batch, first ? native : opencv);
        const auto b = time_batch(batch, first ? opencv : native);
        std::cout << i << ' ' << pixels << ' ' << (first ? a : b) << ' ' << (first ? b : a) << '\n';
    }
    if (input.peek() != std::char_traits<char>::eof()) {
        throw std::runtime_error("Unexpected extra records");
    }
    std::cerr << count << " masks, " << cells_total << " pixels, OpenCV " << CV_VERSION << '\n';
}
} // namespace

int main(int argc, char **argv) {
    if (argc != 2) {
        return 2;
    }
    try {
        cv::setNumThreads(1);
        std::ifstream input(argv[1], std::ios::binary);
        input.exceptions(std::ios::failbit | std::ios::badbit);
        compare(input);
    } catch (const std::exception &error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

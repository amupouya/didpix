/// @file Replay saved evidence in bounded records, with no ground truth or model access.
#include <didpix/apps/autolabel/filter.hpp>
#include <didpix/predict/segment.hpp>

#include <algorithm>
#include <array>
#include <cstdio>
#ifdef _WIN32
#include <fcntl.h>
#include <io.h>
#endif
#include <iostream>
#include <stdexcept>
#include <string>

namespace {
using namespace didpix;
namespace app = apps::autolabel;

template <class T>
void read(T *dst, size_t count) {
    if (!std::cin.read(reinterpret_cast<char *>(dst), count * sizeof(T))) {
        throw std::runtime_error("Truncated validation input");
    }
}

template <class T>
void write(const T *src, size_t count) {
    if (!std::cout.write(reinterpret_cast<const char *>(src), count * sizeof(T))) {
        throw std::runtime_error("Validation output failed");
    }
}

app::Profile profile(app::Task task, unsigned count, bool mapped = false) {
    std::vector<ann::Class> labels;
    app::Spec spec{app::Route::saved, task, 1, 1, 1, "saved", "cpu", "shared", "NC", {}};
    spec.retention = app::Retention::raw;
    if (task == app::Task::classify) {
        spec.activation = predict::Activation::softmax;
    }
    for (unsigned i = 1; i <= count; ++i) {
        labels.push_back({i, std::to_string(i)});
        spec.channels.push_back({i});
    }
    if (mapped) {
        // Keep all 1,000 channels in the softmax denominator. The project
        // vocabulary restricts eligible suggestions, never their confidence.
        std::array<uint32_t, 10> channels;
        read(channels.data(), channels.size());
        spec.channels.assign(1000, {});
        for (size_t i = 0; i < channels.size(); ++i) {
            auto &target = spec.channels.at(channels[i]);
            if (target.label) {
                throw std::invalid_argument("Duplicate class mapping");
            }
            target.label = i + 1;
        }
    }
    return {std::move(spec), ann::Schema(1, labels)};
}

void detect(double iou, bool vote) {
    auto p = profile(app::Task::detect, 80);
    std::vector<float> input;
    while (std::cin.peek() != EOF) {
        std::array<uint32_t, 4> h{};
        read(h.data(), h.size());
        const auto [id, w, height, n] = h;
        if (!id || !w || !height || n > p.spec().limits.candidates) {
            throw std::invalid_argument("Invalid detection record");
        }
        input.resize(6 * n);
        read(input.data(), input.size());
        auto rows = app::decode(p, {input, n, 6}, {predict::Format::xyxy, true},
                                {{id, 1}, {w, height}, {}});
        auto result = app::select(p, rows, 1, {{.nms = {.iou = iou, .max_kept = 100}}});
        if (result.required != app::Recovery::ready) {
            throw std::runtime_error("Incomplete evidence");
        }
        const auto &selected = result.rows.selection;
        auto boxes =
            vote ? predict::voted_boxes(rows, selected, .65) : std::vector<predict::Region>{};
        const uint32_t count = selected.kept.size();
        write(&count, 1);
        for (size_t i = 0; i < selected.kept.size(); ++i) {
            const auto &r = vote ? boxes[i] : rows[selected.kept[i]];
            const auto &b = r.bounds;
            const std::array<double, 6> record{b.x1, b.y1,          b.x2,
                                               b.y2, r.score.value, double(r.score.channel)};
            write(record.data(), record.size());
        }
    }
}

void classify(const std::string &mode) {
    const bool full = mode == "imagenet";
    auto p = profile(app::Task::classify, full ? 1000 : 10, mode == "mapped");
    std::vector<float> scores(p.classes().size());
    std::vector<predict::Score> best;
    while (std::cin.peek() != EOF) {
        read(scores.data(), scores.size());
        const size_t count = full ? 5 : 1;
        p.classes().rank(scores, best, count);
        std::array<uint32_t, 5> channels{};
        for (size_t i = 0; i < count; ++i) {
            channels[i] = best.at(i).label - 1;
        }
        write(channels.data(), count);
    }
}

void segment(double threshold) {
    constexpr size_t side = 256;
    std::vector<float> scores(side * side);
    std::vector<uint8_t> pixels(scores.size());
    while (std::cin.peek() != EOF) {
        read(scores.data(), scores.size());
        auto mask =
            predict::segment(scores, {side, side}, {predict::Activation::sigmoid, threshold});
        std::ranges::fill(pixels, 0);
        for (auto span : mask.spans()) {
            auto row = pixels.begin() + span.y * side;
            std::fill(row + span.x0, row + span.x1, 1);
        }
        write(pixels.data(), pixels.size());
    }
}
} // namespace

int main(int argc, char **argv) {
    try {
#ifdef _WIN32
        _setmode(_fileno(stdin), _O_BINARY);
        _setmode(_fileno(stdout), _O_BINARY);
#endif
        std::ios::sync_with_stdio(false);
        std::cin.tie(nullptr);
        const std::string mode = argc > 1 ? argv[1] : "";
        if (mode == "detect" && argc == 4 &&
            (std::string(argv[3]) == "vote" || std::string(argv[3]) == "plain")) {
            detect(std::stod(argv[2]), std::string(argv[3]) == "vote");
        } else if ((mode == "classify" || mode == "mapped" || mode == "imagenet") && argc == 2) {
            classify(mode);
        } else if (mode == "segment" && argc == 3) {
            segment(std::stod(argv[2]));
        } else {
            throw std::invalid_argument("Invalid validation mode");
        }
        std::cout.flush();
        return !std::cout;
    } catch (const std::exception &e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}

/// @file
/// @brief Compare a single prepared classifier with independent validation logits.
#include <didpix/apps/autolabel.hpp>
#include <didpix/model/run.hpp>
#include <array>
#include <algorithm>
#include <chrono>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <iostream>

namespace {
using namespace didpix;
namespace app = didpix::apps::autolabel;
using Directory = std::filesystem::path;
constexpr size_t batch = 8, classes = 10, pixels = 8 * 8 * 3, total = 3920;
using Samples = std::array<uint8_t, batch * pixels>;
using Scores = std::array<float, batch * classes>;
using Labels = std::vector<predict::Label>;
using Clock = std::chrono::steady_clock;

app::ProfileRef profile(const model::Identity &identity) {
    std::vector<ann::Class> labels;
    app::Spec s{app::Route::local,
                app::Task::classify,
                6,
                7,
                8,
                identity.digest,
                identity.device,
                "RGB/256",
                "NHWC",
                {},
                predict::Activation::softmax};
    for (size_t i = 0; i < classes; ++i) {
        labels.push_back({i + 1, std::to_string(i)});
        s.channels.push_back({i + 1});
    }
    s.limits.fixed_batch = batch;
    return std::make_shared<const app::Profile>(s, ann::Schema(1, labels));
}

double check(const Scores &scores, const Labels &rows) {
    if (rows.size() != scores.size()) {
        throw std::runtime_error("Missing classifier output");
    }
    std::array<bool, batch * classes> seen{};
    double worst = 0;
    for (auto &r : rows) {
        if (r.id >= batch || r.score.channel >= classes || r.score.label != r.score.channel + 1 ||
            !std::isfinite(r.score.value) || seen[r.id * classes + r.score.channel]) {
            throw std::runtime_error("Mismatched or duplicate class output");
        }
        seen[r.id * classes + r.score.channel] = true;
        auto start = scores.begin() + classes * r.id;
        double sum = 0;
        for (auto j = start; j != start + classes; ++j) {
            sum += std::exp(double(*j));
        }
        auto probability = std::exp(double(start[r.score.channel])) / sum;
        if (!std::isfinite(probability)) {
            throw std::runtime_error("Invalid reference");
        }
        worst = std::max(worst, std::abs(probability - r.score.value));
    }
    return worst;
}

template <class T>
void read(std::ifstream &file, T &out) {
    if (!file.read(reinterpret_cast<char *>(out.data()), sizeof(out))) {
        throw std::runtime_error("Truncated validation data");
    }
}

int evaluate(const Directory &dir, const model::Backend &backend) {
    model::Artifact file{io::Reader{io::File{dir / "trained.onnx"}}};
    model::Graph graph(file);
    model::Session session(backend, graph, file, {{"out", "classes"}});
    predict::Local runner(session, {predict::Task::classes,
                                    graph.digest(),
                                    {{"in", "source", "NHWC"}, {batch, 8, 8, 3}},
                                    {{"out", "classes", "NC"}, {batch, classes}}});
    auto p = profile(session.identity());
    app::Local local(p, runner);
    std::ifstream x(dir / "val.rgb", std::ios::binary),
        expected(dir / "val.scores", std::ios::binary);
    Samples buf;
    Scores logits;
    const std::array channels{img::Channel{0, 1.f / 256}, img::Channel{1, 1.f / 256},
                              img::Channel{2, 1.f / 256}};
    double worst = 0;
    Clock::duration elapsed{};
    std::vector<img::View> images;
    std::vector<app::Ticket> jobs;
    images.reserve(batch);
    jobs.reserve(batch);
    for (size_t i = 0; i < batch; ++i) {
        images.emplace_back(tensor::View(std::as_bytes(std::span(buf).subspan(i * pixels, pixels)),
                                         tensor::DType::u8, tensor::Layout({8, 8, 3})),
                            img::Format::rgb);
    }
    // Time only the app dispatch, including the first cold call. Check every score outside it.
    app::Live live = [&](uint64_t id) { return jobs.at(id).pin; };
    for (size_t first = 0; first < total; first += batch) {
        read(x, buf);
        read(expected, logits);
        jobs.clear();
        for (size_t i = 0; i < batch; ++i) {
            const auto id = first + i + 1;
            app::Source src{{1, 5}, {{{1, id}, 1}}, {id, 1}, 4, 0};
            jobs.push_back({i, 1, {src, {id, id, 5, 1, 6, 7, 8, 9}, 1}, p});
        }
        auto start = Clock::now();
        auto output = local.run(
            jobs, app::Classification{{images, img::Format::rgb, channels}, {}, classes}, live);
        elapsed += Clock::now() - start;
        worst = std::max(worst, check(logits, std::get<Labels>(output)));
    }
    auto calls = session.history().inferences;
    std::cout << session.identity().device << " held_out=" << total << " scores=" << total * classes
              << " worst=" << worst << " calls=" << calls
              << " dispatch_ms=" << std::chrono::duration<double, std::milli>(elapsed).count()
              << '\n';
    return worst > 1e-5 || calls != total / batch;
}
} // namespace

int main(int argc, char **argv) {
    if (argc != 3 || (std::string_view(argv[2]) != "cpu" && std::string_view(argv[2]) != "cuda")) {
        std::cerr << "Usage: bench.autolabel.volume DIRECTORY cpu|cuda\n";
        return 2;
    }
    try {
        auto backend = std::string_view(argv[2]) == "cuda" ? didpix::model::onnx_cuda()
                                                           : didpix::model::onnx_cpu();
        if (!backend) {
            throw std::runtime_error("Requested provider unavailable");
        }
        return evaluate(argv[1], *backend);
    } catch (const std::exception &error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

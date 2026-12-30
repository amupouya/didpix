#include <didpix/media/image.hpp>
#include <didpix/apps/inference/run.hpp>
#include <didpix/model/run.hpp>
#include <iostream>
#include <fstream>
#include <bit>
#include <cmath>

using namespace didpix;
namespace app = apps::inference;

int main(int argc, char **argv) {
    if (argc != 4) {
        return 2;
    }
    try {
        size_t workspace = std::stoull(argv[2]);

        // One session serves the whole stream. Only the current batch owns pixels.
        model::Artifact file{io::Reader{io::File{"mean.onnx"}}};
        model::Graph graph(file);
        model::Session session(model::onnx_cpu().value(), graph, file, {{"rows", "boxes"}});
        ann::Schema schema{1, {{7, "region"}}};
        predict::Recipe recipe{graph.digest(),
                               {"image", "pixels", "NCHW"},
                               {"rows", "boxes", "BNF"},
                               img::Format::rgb,
                               {512, 320},
                               {img::Axes::chw, {{2, 1, -128}, {1, 1, -128}, {0, 1, -128}}},
                               {"rows", "boxes", {predict::Format::xyxy, true}},
                               {{7}},
                               predict::Activation::probability};
        recipe.encode = pipe::Quantization{{1, 1, 1}, {}, 1, false};
        predict::Worker worker(session, recipe, schema);
        const size_t count = std::stoull(argv[3]);
        if (!count || count % 8) {
            throw std::invalid_argument("Expected complete batches of eight");
        }
        std::ifstream filein("images.pack", std::ios::binary);
        filein.exceptions(std::ios::badbit | std::ios::failbit);
        std::ofstream scores(std::string(argv[1]) + ".scores", std::ios::binary);
        scores.exceptions(std::ios::badbit | std::ios::failbit);
        using Clock = std::chrono::steady_clock;
        size_t frames = 0;
        std::vector<std::byte> bytes;
        std::vector<media::Image> images;
        std::vector<app::Job> jobs;
        images.reserve(8);
        jobs.reserve(8);
        auto start = Clock::now();
        auto elapsed = [&] {
            return std::chrono::duration_cast<std::chrono::microseconds>(Clock::now() - start)
                .count();
        };
        for (size_t n = 0; n < count; n += 8) {
            jobs.clear();
            images.clear();
            auto t = elapsed();
            for (size_t i = 0; i < 8; i++) {
                uint32_t length = 0;
                filein.read(reinterpret_cast<char *>(&length), 4);
                if constexpr (std::endian::native == std::endian::big) {
                    length = (length >> 24) | ((length >> 8) & 0xff00) |
                             ((length << 8) & 0xff0000) | (length << 24);
                }
                if (!length || length > (1u << 22)) {
                    throw std::runtime_error("Bad JPEG length");
                }
                bytes.resize(length);
                filein.read(reinterpret_cast<char *>(bytes.data()), length);
                images.push_back(media::decode_image(io::Reader(bytes)));
                jobs.push_back({{n + i + 1, 1, n + i}, images.back().view()});
            }
            auto decoded = elapsed();
            std::optional<app::Batch> batch;
            auto delivered =
                app::run(worker, jobs, [&](app::Batch &&item) { batch.emplace(std::move(item)); },
                         {.items = 8, .workspace = workspace, .capture = false});
            auto done = elapsed();
            if (delivered != 8 || !batch || batch->predictions.size() != 8 ||
                batch->stages.cold != (n == 0)) {
                throw std::runtime_error("Incorrect dispatch or cold state");
            }
            for (size_t i = 0; i < 8; i++) {
                const auto &r = batch->predictions[i].regions.at(0);
                if (r.score.label != 7 || !std::isfinite(r.score.value) || r.score.value < 0 ||
                    r.score.value > 1 || std::abs(r.bounds.x2 - jobs[i].pixels.cols()) > 1e-6 ||
                    std::abs(r.bounds.y2 - jobs[i].pixels.rows()) > 1e-6 || r.bounds.x1 != 0 ||
                    r.bounds.y1 != 0 || batch->keys[i].ordinal != n + i) {
                    throw std::runtime_error("Wrong frame");
                }
                scores.write(reinterpret_cast<const char *>(&r.score.value), sizeof(r.score.value));
            }
            frames += delivered;
            std::cout << frames << ' ' << decoded - t << ' ' << done - decoded << ' ' << elapsed()
                      << '\n';
            if (frames % 512 == 0) {
                std::cout.flush();
            }
        }
        scores.close();
        if (frames != count || session.history().inferences != count / 8) {
            throw std::runtime_error("Lost frame");
        }
    } catch (const std::exception &e) {
        std::cerr << e.what() << "\n";
        return 1;
    }
}

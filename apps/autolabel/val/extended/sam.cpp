/// @file Live click protocol. The driver receives RGB8 images and clicks, never reference masks.
#include <didpix/apps/autolabel/local.hpp>
#include "../../tests/fixture.hpp"
#include <algorithm>
#include <array>
#include <filesystem>
#include <iostream>
#ifdef _WIN32
#include <fcntl.h>
#include <io.h>
#endif

namespace {
using namespace didpix;
namespace app = apps::autolabel;

model::Session load(const model::Backend &backend, const char *name, model::Properties roles) {
    model::Artifact file{io::Reader{io::File{std::filesystem::path(name)}}};
    model::Graph graph(file);
    return {backend, graph, file, std::move(roles)};
}

template <class T>
void read(T &values) {
    auto bytes = std::as_writable_bytes(std::span(values));
    if (!std::cin.read(reinterpret_cast<char *>(bytes.data()), bytes.size())) {
        throw std::runtime_error("Truncated SAM record");
    }
}

void run(bool gpu) {
    auto backend =
        gpu ? model::onnx_cuda({.arena_bytes = 2560u << 20, .allow_cpu = true}) : model::onnx_cpu();
    if (!backend) {
        throw std::runtime_error("Requested runtime unavailable");
    }
    auto encoder =
        load(*backend, "vision_encoder.onnx",
             {{"image_embeddings", "feature"}, {"image_positional_embeddings", "position"}});
    auto decoder = load(*backend, "prompt_encoder_mask_decoder.onnx",
                        {{"iou_scores", "quality"}, {"pred_masks", "masks"}});
    predict::Sam model(encoder, decoder);
    auto s = app::test::spec(app::Task::refine, app::Route::local);
    s.digest = model.digest();
    s.runtime = model.device();
    s.axes = "NCHW";
    s.preprocessing = "slimsam-rgb-v1";
    s.prompts.clicks = true;
    auto t = app::test::ticket();
    t.profile = std::make_shared<const app::Profile>(s, *app::test::schema());
    app::Features features(predict::Sam::cache_bytes);
    size_t images = 0, reads = 0, clicks = 0;
    while (std::cin.peek() != EOF) {
        std::array<uint32_t, 2> size;
        read(size);
        auto [w, h] = size;
        if (!w || !h || uint64_t(w) * h > 16000000) {
            throw std::invalid_argument("Invalid SAM frame size");
        }
        std::vector<uint8_t> rgb(size_t(w) * h * 3), mask(size_t(w) * h);
        read(rgb);
        ++images;
        t.pin.context.resource = t.pin.source.asset.id = images;
        app::Prompts history(t.pin.source, t.profile, {w, h});
        app::SamRefine input{model, features, history, [&]() {
                                 ++reads;
                                 return img::View{{std::as_bytes(std::span(rgb)), tensor::DType::u8,
                                                   tensor::Layout({h, w, 3})},
                                                  img::Format::rgb};
                             }};
        while (true) {
            std::array<uint32_t, 3> point;
            read(point);
            if (point[2] == 2) {
                break;
            }
            if (point[2] > 1) {
                throw std::invalid_argument("Unknown polarity");
            }
            history.add(predict::Click{{double(point[0]), double(point[1])}, bool(point[2])});
            t.pin.context.generation = history.generation();
            const auto result = app::Local::refine(t, input, app::test::live(t));
            ++clicks;
            std::ranges::fill(mask, 0);
            for (auto span : result.spans()) {
                auto row = mask.begin() + size_t(span.y) * w;
                std::fill(row + span.x0, row + span.x1, 1);
            }
            std::cout.write(reinterpret_cast<char *>(mask.data()), mask.size()).flush();
            if (!std::cout) {
                throw std::runtime_error("SAM output failed");
            }
        }
        if (reads != images || encoder.history().inferences != images ||
            decoder.history().inferences != clicks) {
            throw std::runtime_error("Unexpected SAM read or call count");
        }
    }
    std::cerr << images << " reads and encodes, " << clicks << " decodes on " << model.device()
              << "\n";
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
        const std::string provider = argc == 2 ? argv[1] : "";
        if (provider != "cpu" && provider != "hybrid") {
            throw std::invalid_argument("Expected cpu or hybrid");
        }
        run(provider == "hybrid");
    } catch (const std::exception &error) {
        std::cerr << error.what() << "\n";
        return 1;
    }
}

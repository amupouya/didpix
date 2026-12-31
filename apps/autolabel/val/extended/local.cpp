/// @file Replay learned heads with prepared sessions. No ground truth enters the driver.
#include <didpix/apps/autolabel.hpp>
#include <didpix/model/run.hpp>
#include "../../tests/fixture.hpp"

#include <array>
#include <filesystem>
#include <fstream>
#include <iostream>

void prompts();
void tracks(const char *file);
void link_frames();

namespace {
using namespace didpix;
namespace app = apps::autolabel;
using Labels = std::vector<predict::Label>;

tensor::View floats(std::span<const float> data, tensor::Shape shape) {
    return {std::as_bytes(data), tensor::DType::f32, tensor::Layout(shape)};
}

template <class T>
void read(std::istream &in, T &values) {
    auto bytes = std::as_writable_bytes(std::span(values));
    if (!in.read(reinterpret_cast<char *>(bytes.data()), bytes.size())) {
        throw std::runtime_error("Incomplete feature record");
    }
}

app::Ticket ticket(const predict::Local &net, const model::Session &session, bool clip) {
    auto s = app::test::spec(clip ? app::Task::classify : app::Task::elements, app::Route::local);
    s.digest = net.spec().digest;
    s.runtime = session.identity().device;
    s.axes = net.spec().input.meaning.axes;
    s.activation = clip ? predict::Activation::softmax : predict::Activation::probability;
    s.channels.clear();
    std::vector<ann::Class> classes;
    for (unsigned i = 1; i <= (clip ? 10u : 50u); ++i) {
        classes.push_back({i, std::to_string(i)});
        s.channels.push_back({i});
    }
    if (clip) {
        s.prompts.text = true;
        std::ifstream terms("terms.txt");
        for (std::string line; std::getline(terms, line);) {
            s.vocabulary.push_back(line);
        }
        if (s.vocabulary.size() != 10) {
            throw std::runtime_error("Expected ten prompts");
        }
    }
    auto t = app::test::ticket();
    t.profile = std::make_shared<const app::Profile>(s, ann::Schema(1, classes));
    return t;
}

void replay(bool clip) {
    model::Artifact file{
        io::Reader{io::File{std::filesystem::path(clip ? "clip.onnx" : "parts.onnx")}}};
    model::Graph graph(file);
    auto backend = model::onnx_cpu();
    model::Session session(backend.value(), graph, file, {{"out", "labels"}});
    predict::LocalSpec spec = {predict::Task::elements,
                               graph.digest(),
                               {{"in", "source", "PF"}, {2048, 1}},
                               {{"out", "labels", "PC"}, {2048, 50}}};
    if (clip) {
        spec = {predict::Task::vocabulary,
                graph.digest(),
                {{"in", "source", "NHWC"}, {1, 1, 512, 1}},
                {{"out", "labels", "NC"}, {1, 10}},
                predict::PortSpec{{"terms", "vocabulary", "CF"}, {10, 512}}};
    }
    predict::Local net(session, spec);
    auto t = ticket(net, session, clip);
    auto live = app::test::live(t);
    app::Local runner(t.profile, net);
    std::ifstream in(clip ? "photos.bin" : "points.bin", std::ios::binary);
    std::ofstream out(clip ? "zero.ids" : "parts.ids", std::ios::binary);
    out.exceptions(std::ios::badbit | std::ios::failbit);
    std::array<float, 5120> terms{};
    if (clip) {
        std::ifstream src("terms.bin", std::ios::binary);
        read(src, terms);
    }
    std::array<img::Channel, 1> order{img::Channel{0}};
    std::array<uint64_t, 2048> ids;
    for (size_t i = 0; i < ids.size(); ++i) {
        ids[i] = 9001 - 3 * i;
    }
    std::vector<float> values(clip ? 512 : 2048);
    size_t records = 0;
    while (in.peek() != EOF) {
        read(in, values);
        Labels labels;
        if (clip) {
            // The input is a single row of CLIP features. Do not normalize a second time.
            img::View image{floats(values, {1, 512}), img::Format::gray};
            app::Classification input{
                {{&image, 1}, img::Format::gray, order},
                predict::Vocabulary{t.profile->spec().vocabulary, floats(terms, {10, 512})}};
            labels = std::get<Labels>(runner.run({&t, 1}, input, live));
        } else {
            labels = std::get<Labels>(
                runner.run({&t, 1}, app::Elements{floats(values, {2048, 1}), ids}, live));
        }
        if (labels.size() != (clip ? 1 : 2048)) {
            throw std::runtime_error("Missing native labels");
        }
        for (size_t i = 0; i < labels.size(); ++i) {
            if (labels[i].id != (clip ? t.slot : ids[i])) {
                throw std::runtime_error("Source ID mismatch");
            }
            out.put(static_cast<char>(labels[i].score.label - 1));
        }
        ++records;
    }
    out.close();
    if (!records || session.history().inferences != records) {
        throw std::runtime_error("Invalid inference count");
    }
    std::cout << records << " records, one session\n";
}
} // namespace

int main(int argc, char **argv) {
    try {
        std::string mode = argc == 2 ? argv[1] : "";
        if (mode == "zero" || mode == "parts") {
            replay(mode == "zero");
        } else if (mode == "clicks") {
            prompts();
        } else if (mode == "tracks") {
            tracks("tracks.txt");
        } else if (mode == "link") {
            link_frames();
        } else if (mode == "linked") {
            tracks("linked.txt");
        } else {
            throw std::invalid_argument("Expected zero, parts, clicks, tracks, link or linked");
        }
    } catch (const std::exception &error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

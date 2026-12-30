#pragma once

#include <didpix/apps/inference.hpp>
#include <didpix/model/run.hpp>
#include <filesystem>

namespace didpix::test {
namespace app = apps::inference;

/// The fixture convolves all four red samples with weights 1/4 and reshapes
/// the six channels into one [0, 0, 2, 2, mean_red, 0] detection per image.
struct Detector {
    model::Artifact file{
        io::Reader{io::File{std::filesystem::path(__FILE__).parent_path() / "mean_red.onnx"}}};
    model::Graph graph{file};
    ann::Schema schema{1, {{7, "patch"}}};
    predict::Recipe recipe{graph.digest(),
                           {"image", "pixels", "NCHW"},
                           {"rows", "boxes", "BNF"},
                           img::Format::rgb,
                           {2, 2},
                           {img::Axes::chw, {{0, 1.f / 256}, {1, 1.f / 256}, {2, 1.f / 256}}},
                           {"rows", "boxes", {predict::Format::xyxy, true}},
                           {{7}},
                           predict::Activation::probability};

    model::Session session;
    predict::Worker worker;

    explicit Detector(const model::Backend &backend)
        : session(backend, graph, file, {{"rows", "boxes"}}), worker(session, recipe, schema) {}
};
} // namespace didpix::test

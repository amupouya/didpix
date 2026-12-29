#include <didpix/predict/batch.hpp>
#include <gtest/gtest.h>

#include <array>
#include <algorithm>

namespace didpix::predict {
TEST(Batch, TwoImagesKeepIdentitiesIncludingEmptyResults) {
    std::array f{1.f, 2.f, 4.f, 5.f, .75f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f};
    // Even an unaligned borrowed result needs no conversion workspace.
    std::array<std::byte, sizeof(f) + 1> bytes;
    auto raw = std::span(bytes).subspan(1);
    std::ranges::copy(std::as_bytes(std::span(f)), raw.begin());
    tensor::View v(raw, tensor::DType::f32, tensor::Layout({2, 1, 6}));
    model::Result r{{{"output", "boxes", v}}, 0, 48, 0, model::Phase::inference, false};
    Classes c(ann::Schema(1, {{2, "car"}}), {{2, .5}}, Activation::probability);
    Detector d{"output", "boxes", {Format::xyxy, true}, false, 1, 0};
    std::array<uint64_t, 2> ids{99, 12};
    auto images = decode(r, ids, d, c);
    ASSERT_EQ(images.size(), 2u);
    EXPECT_EQ(images[0].detections.at(0).score.value, .75);
    EXPECT_EQ(images[1].id, 12u);
    EXPECT_TRUE(images[1].detections.empty());
    d.role = "pose";
    EXPECT_THROW((void)decode(r, ids, d, c), std::invalid_argument);
}

TEST(Batch, QuantizedHeadHonorsScratchAndBatchLimit) {
    std::array<uint8_t, 6> f{2, 4, 8, 10, 1, 0};
    tensor::View v(std::as_bytes(std::span(f)), tensor::DType::u8, tensor::Layout({1, 1, 6}));
    model::Result r{{{"y", "boxes", v}}, 0, 6, 0, model::Phase::inference, false};
    Classes c(ann::Schema(1, {{2, "car"}}), {{2, .5}}, Activation::probability);
    Detector d{"y", "boxes", {Format::xyxy, true}, false, 1, 23};
    std::array<uint64_t, 1> ids{7};
    std::array scales{.5};
    tensor::Quant q{scales};
    EXPECT_THROW((void)decode(r, ids, d, c, q), std::length_error);
    d.max_scratch_bytes = 24;
    auto images = decode(r, ids, d, c, q);
    EXPECT_EQ(std::get<geo::XYXY>(images.at(0).detections.at(0).box), (geo::XYXY{1, 2, 4, 5}));
    d.max_detections = 0;
    EXPECT_THROW((void)decode(r, ids, d, c, q), std::length_error);
}

TEST(Batch, OnnxHeadFeedsNamedDecoderWithDynamicBatch) {
    auto backend = model::onnx_cpu();
    if (!backend) {
        GTEST_SKIP();
    }
    auto path = std::filesystem::path(__FILE__).parent_path() / "models/boxes.onnx";
    model::Artifact file{io::Reader{io::File{path}}};
    model::Graph graph(file);
    auto contract =
        describe(graph.info().signature, std::array{Meaning{"input", "features", "BNF"}},
                 std::array{Meaning{"output", "boxes", "BNF"}});
    model::Session session(*backend, graph, file, contract.outputs);
    // The fixture adds [1,2,1,2,.25,0] to each decoded row.
    std::array f{0.f, 0.f, 4.f, 5.f, .5f, 0.f, 2.f, 3.f, 4.f, 5.f, 0.f, 0.f};
    std::array in{model::Input{
        "input", {std::as_bytes(std::span(f)), tensor::DType::f32, tensor::Layout({2, 1, 6})}}};
    auto result = model::run(session, in);
    Classes c(ann::Schema(1, {{2, "car"}}), {{2, .5}}, Activation::probability);
    auto images =
        decode(result, std::array<uint64_t, 2>{3, 9}, {"output", "boxes", {Format::xyxy, true}}, c);
    ASSERT_EQ(images.size(), 2u);
    auto &d = images.front().detections.at(0);
    EXPECT_EQ(std::get<geo::XYXY>(d.box), (geo::XYXY{1, 2, 5, 7}));
    EXPECT_EQ(d.score.value, .75);
    EXPECT_TRUE(images.back().detections.empty());
}
} // namespace didpix::predict

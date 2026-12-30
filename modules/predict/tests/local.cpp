#include <didpix/predict/local.hpp>
#include <gtest/gtest.h>
#include <array>
#include <cstdlib>

namespace didpix::predict {
namespace {
struct LocalTest : testing::Test {
    std::optional<model::Backend> backend;
    std::vector<std::unique_ptr<model::Session>> sessions;

    void SetUp() override {
        backend = std::getenv("DIDPIX_TEST_LOCAL_CUDA") ? model::onnx_cuda() : model::onnx_cpu();
        if (!backend) {
            GTEST_SKIP();
        }
    }

    Local prepare(std::string name, Task task, std::string input, tensor::Shape x,
                  std::string output, tensor::Shape y, std::optional<PortSpec> auxiliary = {},
                  std::optional<FeatureSource> source = {}) {
        auto path = std::filesystem::path(__FILE__).parent_path() / "models" / (name + ".onnx");
        model::Artifact file{io::Reader{io::File{path}}};
        model::Graph graph(file);
        auto &session = sessions.emplace_back(std::make_unique<model::Session>(
            *backend, graph, file, model::Properties{{"out", name}}));
        return Local(*session, {task,
                                graph.digest(),
                                {{"in", "source", input}, x},
                                {{"out", name, output}, y},
                                auxiliary,
                                {},
                                source});
    }

    const std::array<uint8_t, 2> gray{1, 3};
    const img::View image{
        {std::as_bytes(std::span(gray)), tensor::DType::u8, tensor::Layout({1, 2})},
        img::Format::gray};
    const std::array<img::Channel, 1> order{img::Channel{0, .25f}};
    const Pixels pixels{{&image, 1}, img::Format::gray, order};
    const Classes classes{
        ann::Schema(1, {{7, "cat"}, {9, "dog"}}), {{7}, {9}}, Activation::probability};
    const std::array<uint64_t, 1> ids{99};
    const Cut cut{Activation::probability, .5};
};

tensor::View floats(std::span<const float> data, tensor::Shape shape) {
    return {std::as_bytes(data), tensor::DType::f32, tensor::Layout(shape)};
}

TEST_F(LocalTest, PackedClassificationAndExplicitTextVectors) {
    auto task = prepare("classes", Task::classes, "NHWC", {1, 1, 2, 1}, "NC", {1, 2});
    const auto result = task.classify(pixels, ids, classes, 2);
    ASSERT_EQ(result.size(), 2u);
    EXPECT_EQ(result[0].id, 99u);
    EXPECT_EQ(result[0].score.label, 9u);
    EXPECT_DOUBLE_EQ(result[0].score.value, .75);
    EXPECT_EQ(result[1].score.label, 7u);
    auto text = prepare("vocab", Task::vocabulary, "NHWC", {1, 1, 2, 1}, "NC", {1, 2},
                        PortSpec{{"terms", "vocabulary", "CF"}, {2, 2}});
    const std::array terms{std::string("cat"), std::string("dog")};
    const std::array vectors{0.f, 1.f, 1.f, 0.f};
    Vocabulary v{terms, floats(vectors, {2, 2})};
    auto labels = text.classify(pixels, ids, classes, 1, v);
    ASSERT_EQ(labels.size(), 1u);
    EXPECT_EQ(labels[0].score.label, 7u);
    EXPECT_DOUBLE_EQ(labels[0].score.value, .75);
    EXPECT_THROW((void)text.classify(pixels, ids, classes), std::invalid_argument);
    EXPECT_EQ(sessions.back()->history().inferences, 1u);
}

TEST_F(LocalTest, ProfilesAndBudgetsFailBeforeReadingPixels) {
    auto task = prepare("classes", Task::classes, "NHWC", {1, 1, 2, 1}, "NC", {1, 2});
    auto bad = task.spec();
    bad.input.meaning.axes = "NCHW";
    EXPECT_THROW((void)Local(*sessions.back(), bad), std::invalid_argument);
    bad = task.spec();
    bad.digest = "different";
    EXPECT_THROW((void)Local(*sessions.back(), bad), std::invalid_argument);
    EXPECT_THROW((void)task.planes({}, cut), std::invalid_argument);
    EXPECT_THROW((void)task.classify({}, ids, classes, 1, {}, {{7, 8}}), std::length_error);
    std::stop_source stop;
    stop.request_stop();
    EXPECT_ANY_THROW((void)task.classify({}, ids, classes, 1, {}, {{8, 8, stop.get_token()}}));
    EXPECT_EQ(sessions.back()->history().inferences, 0u);
}

TEST_F(LocalTest, SparseImageAndVolumeMasksKeepDifferentAxes) {
    auto plane = prepare("planes", Task::planes, "NHWC", {1, 1, 2, 1}, "KHW", {1, 1, 2});
    auto masks = plane.planes(pixels, cut);
    ASSERT_EQ(masks.size(), 1u);
    EXPECT_EQ(masks[0], mask::Runs({2, 1}, {{0, 0, 1, 2}}));
    auto volume = prepare("volume", Task::voxels, "ZYX", {2, 1, 2}, "ZYX", {2, 1, 2});
    const std::array scores{1.f, 0.f, 0.f, .5f};
    EXPECT_EQ(volume.voxels(floats(scores, {2, 1, 2}), cut),
              mask::Runs({2, 1, 2}, {{0, 0, 0, 1}, {1, 0, 1, 2}}));
    EXPECT_THROW((void)volume.voxels(floats(scores, {2, 1, 2}), cut, {{}, 1}), std::length_error);
}

TEST_F(LocalTest, SourceElementIdsJointsAndMetricCuboids) {
    auto elements = prepare("points", Task::elements, "PF", {2, 2}, "PC", {2, 2});
    const std::array scores{.25f, .75f, .5f, .125f};
    const std::array<uint64_t, 2> source{800, 17};
    auto labels = elements.elements(floats(scores, {2, 2}), source, classes);
    ASSERT_EQ(labels.size(), 2u);
    EXPECT_EQ(labels[0].id, 800u);
    EXPECT_EQ(labels[0].score.label, 9u);
    EXPECT_EQ(labels[1].id, 17u);
    EXPECT_EQ(labels[1].score.label, 7u);
    const geo::Pose pose({1, .01}, {2}, {}, {3, 0, 0});
    const ann::Skeleton skeleton({{91, "tip"}});
    auto three = prepare("pose3", Task::pose3, "PF", {1, 4}, "JF", {1, 4});
    const std::array xyz{100.f, 200.f, 300.f, 1.f};
    auto p = three.pose3(floats(xyz, {1, 4}), skeleton, pose, .5);
    EXPECT_EQ(p.at(0).point, (geo::Point3{4, 2, 3}));
    auto two = prepare("pose2", Task::pose2, "NHWC", {1, 1, 1, 3}, "JF", {1, 3});
    const std::array<uint8_t, 3> rgb{1, 2, 4};
    const img::View pixel{
        {std::as_bytes(std::span(rgb)), tensor::DType::u8, tensor::Layout({1, 1, 3})},
        img::Format::rgb};
    const std::array channels{img::Channel{0, .25f}, img::Channel{1, .25f}, img::Channel{2, .25f}};
    auto q =
        two.pose2({{&pixel, 1}, img::Format::rgb, channels}, skeleton, {{1, 2}, {1, 1}, {}}, .5);
    EXPECT_EQ(q.at(0).point, (geo::Point2{.25, .5}));
    auto boxes = prepare("cuboid", Task::cuboids, "PF", {1, 9}, "BF", {1, 9});
    const std::array fields{100.f, 0.f, 0.f, 100.f, 200.f, 400.f, 0.f, .75f, 1.f};
    auto result = boxes.cuboids(floats(fields, {1, 9}), classes, pose, Anchor::lower_z);
    EXPECT_EQ(result.at(0).box.center, (geo::Point3{4, 0, 2}));
    EXPECT_EQ(result.at(0).score.label, 9u);
}

TEST_F(LocalTest, HundredRefinementsShareOneRealEncoding) {
    auto encoder = prepare("encoder", Task::encoder, "NHWC", {1, 1, 2, 1}, "NHWF", {1, 1, 2, 1});
    auto decoder = prepare("decoder", Task::decoder, "NHWF", {1, 1, 2, 1}, "KHW", {1, 1, 2},
                           PortSpec{{"prompt", "guidance", "NHWC"}, {1, 1, 2, 4}},
                           FeatureSource{encoder.spec().digest, "gray/4"});
    const Key key{{1, 2}, encoder.spec().digest, "gray/4"};
    Embedding cache(8);
    auto features = encoder.encode(pixels, cache, key);
    for (size_t i = 0; i < 100; ++i) {
        ASSERT_EQ(encoder.encode({}, cache, key), features);
        Prompt prompt{{{{.5, .5}, true}, {{1.5, .5}, false}}};
        auto out = decoder.refine(cache, key, prompt, {Activation::sigmoid, .6});
        EXPECT_EQ(out.at(0), mask::Runs({2, 1}, {{0, 0, 0, 1}}));
    }
    EXPECT_EQ(sessions[0]->history().inferences, 1u);
    EXPECT_EQ(sessions[1]->history().inferences, 100u);
    Prompt prior{{},
                 geo::XYXY{0, 0, 1, 1},
                 "",
                 std::make_shared<const mask::Runs>(mask::Shape{2, 1},
                                                    std::vector<mask::Run>{{0, 0, 0, 1}})};
    EXPECT_EQ(decoder.refine(cache, key, prior, cut).at(0), mask::Runs({2, 1}, {{0, 0, 0, 2}}));
    prior.text = "cat";
    EXPECT_THROW((void)decoder.refine(cache, key, prior, cut), std::invalid_argument);
    auto stale = key;
    stale.profile = "other normalization";
    EXPECT_THROW((void)decoder.refine(cache, stale, prior, cut), std::invalid_argument);
    stale = key;
    ++stale.image.revision;
    EXPECT_THROW((void)decoder.refine(cache, stale, prior, cut), std::invalid_argument);
    EXPECT_EQ(sessions[1]->history().inferences, 101u);
}
} // namespace
} // namespace didpix::predict

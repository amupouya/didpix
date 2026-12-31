#include <didpix/apps/autolabel.hpp>
#include <didpix/model/run.hpp>
#include "../../apps/autolabel/tests/fixture.hpp"
#include <gtest/gtest.h>
#include <filesystem>
#include <cstdlib>
#include <fstream>

namespace didpix::apps::autolabel {
namespace {
namespace fs = std::filesystem;
using Kind = predict::Task;
using Masks = std::vector<mask::Runs>;
using Labels = std::vector<predict::Label>;
const fs::path root = fs::path(__FILE__).parent_path().parent_path().parent_path();

struct Workflow : testing::Test {
    std::optional<model::Backend> backend;
    std::vector<std::unique_ptr<model::Session>> sessions;

    void SetUp() override {
        backend = std::getenv("DIDPIX_TEST_LOCAL_CUDA") ? model::onnx_cuda() : model::onnx_cpu();
        ASSERT_TRUE(backend);
    }

    predict::Local prepare(std::string name, Kind kind, std::string axes, tensor::Shape input,
                           std::string out_axes, tensor::Shape output,
                           std::optional<predict::PortSpec> aux = {},
                           std::optional<predict::FeatureSource> source = {}, fs::path path = {}) {
        if (path.empty()) {
            path = root / "modules/predict/tests/models" / (name + ".onnx");
        }
        model::Artifact file{io::Reader{io::File{path}}};
        model::Graph graph(file);
        auto &session = sessions.emplace_back(std::make_unique<model::Session>(
            *backend, graph, file, model::Properties{{"out", name}}));
        return predict::Local(*session, {kind,
                                         graph.digest(),
                                         {{"in", "source", axes}, input},
                                         {{"out", name, out_axes}, output},
                                         aux,
                                         {},
                                         source});
    }

    Ticket bind(const predict::Local &runner, Task task) {
        auto t = test::ticket();
        auto s = test::spec(task, Route::local);
        s.digest = runner.spec().digest;
        s.runtime = sessions.back()->identity().device;
        s.axes = runner.spec().input.meaning.axes;
        s.channels = {{7}, {9}};
        if (task == Task::refine) {
            s.preprocessing = "gray/4";
            s.prompts = {true, true, false, true};
        }
        if (runner.spec().task == Kind::vocabulary) {
            s.prompts.text = true;
            s.vocabulary = {"cat", "dog"};
        }
        t.profile = std::make_shared<const Profile>(s, *test::schema());
        return t;
    }

    Output infer(const predict::Local &runner, Task task, const Input &input) {
        auto t = bind(runner, task);
        return Local(t.profile, runner).run({&t, 1}, input, test::live(t));
    }

    const std::array<uint8_t, 2> gray{1, 3};
    const img::View image{
        {std::as_bytes(std::span(gray)), tensor::DType::u8, tensor::Layout({1, 2})},
        img::Format::gray};
    const std::array<img::Channel, 1> order{img::Channel{0, .25f}};
    const predict::Pixels pixels{{&image, 1}, img::Format::gray, order};
    const predict::Cut cut{predict::Activation::probability, .5};
};

tensor::View floats(std::span<const float> values, tensor::Shape shape) {
    return {std::as_bytes(values), tensor::DType::f32, tensor::Layout(shape)};
}

TEST_F(Workflow, OneEncodeAndOneReadForOneHundredPromptRevisions) {
    auto enc = prepare("encoder", Kind::encoder, "NHWC", {1, 1, 2, 1}, "NHWF", {1, 1, 2, 1});
    auto dec = prepare("decoder", Kind::decoder, "NHWF", {1, 1, 2, 1}, "KHW", {1, 1, 2},
                       predict::PortSpec{{"prompt", "guidance", "NHWC"}, {1, 1, 2, 4}},
                       predict::FeatureSource{enc.spec().digest, "gray/4"});
    auto t = bind(dec, Task::refine);
    Features features(8);
    Prompts p(t.pin.source, t.profile, {2, 1});
    Local local(t.profile, dec);
    int reads = 0;
    Refine input{enc,
                 features,
                 p,
                 "full",
                 [&] {
                     ++reads;
                     return pixels;
                 },
                 {predict::Activation::sigmoid, .6}};
    p.add(predict::Click{{.5, .5}, true});
    for (int i = 0; i < 100; ++i) {
        p.add(predict::Click{{1.5, .5}, false});
        t.pin.context.generation = p.generation();
        auto result = local.run({&t, 1}, input, test::live(t));
        ASSERT_EQ(std::get<Masks>(result).at(0), mask::Runs({2, 1}, {{0, 0, 0, 1}}));
    }
    EXPECT_TRUE(p.undo());
    EXPECT_THROW((void)local.run({&t, 1}, input, test::live(t)), std::invalid_argument);
    EXPECT_EQ(reads, 1);
    EXPECT_EQ(sessions[0]->history().inferences, 1u);
    EXPECT_EQ(sessions[1]->history().inferences, 100u);
}

TEST_F(Workflow, ClassificationVocabularyAndSegmentation) {
    auto cls = prepare("classes", Kind::classes, "NHWC", {1, 1, 2, 1}, "NC", {1, 2});
    auto result = infer(cls, Task::classify, Classification{pixels});
    auto best = std::get<Labels>(result).at(0);
    EXPECT_EQ(best.score.label, 9u);
    EXPECT_DOUBLE_EQ(best.score.value, .75);
    auto vocab = prepare("vocab", Kind::vocabulary, "NHWC", {1, 1, 2, 1}, "NC", {1, 2},
                         predict::PortSpec{{"terms", "vocabulary", "CF"}, {2, 2}});
    std::array terms{std::string("cat"), std::string("dog")};
    const std::array vectors{0.f, 1.f, 1.f, 0.f};
    Classification input{pixels, predict::Vocabulary{terms, floats(vectors, {2, 2})}};
    auto text = infer(vocab, Task::classify, input);
    EXPECT_EQ(std::get<Labels>(text).at(0).score.label, 7u);
    std::swap(terms[0], terms[1]);
    EXPECT_THROW((void)infer(vocab, Task::classify, input), std::invalid_argument);
    EXPECT_EQ(sessions.back()->history().inferences, 1u);
    auto plane = prepare("planes", Kind::planes, "NHWC", {1, 1, 2, 1}, "KHW", {1, 1, 2});
    auto masks = infer(plane, Task::masks, Planes{pixels, cut});
    EXPECT_EQ(std::get<Masks>(masks).at(0), mask::Runs({2, 1}, {{0, 0, 1, 2}}));
}

TEST_F(Workflow, MetricInputOriginalIdsPoseAndVoxelAxes) {
    auto elements = prepare("points", Kind::elements, "PF", {2, 2}, "PC", {2, 2});
    const std::array values{.25f, .75f, .5f, .125f};
    const std::array<uint64_t, 2> ids{800, 17};
    auto labels = infer(elements, Task::elements, Elements{floats(values, {2, 2}), ids});
    EXPECT_EQ(std::get<Labels>(labels).at(0).id, 800u);
    EXPECT_EQ(std::get<Labels>(labels).at(1).score.label, 7u);
    auto vox = prepare("volume", Kind::voxels, "ZYX", {2, 1, 2}, "ZYX", {2, 1, 2});
    auto cells = infer(vox, Task::voxels, Voxels{floats(values, {2, 1, 2}), cut});
    EXPECT_EQ(std::get<mask::Runs>(cells), mask::Runs({2, 1, 2}, {{0, 0, 1, 2}, {1, 0, 0, 1}}));
    const geo::Pose pose({1, .01}, {2}, {}, {3, 0, 0});
    const ann::Skeleton skeleton({{91, "tip"}});
    auto three = prepare("pose3", Kind::pose3, "PF", {1, 4}, "JF", {1, 4});
    const std::array xyz{100.f, 200.f, 300.f, 1.f};
    auto joints = infer(three, Task::pose3, Pose3{floats(xyz, {1, 4}), skeleton, pose, .5});
    using Joints = std::vector<predict::Landmark<geo::Point3>>;
    EXPECT_EQ(std::get<Joints>(joints).at(0).point, (geo::Point3{4, 2, 3}));
    auto two = prepare("pose2", Kind::pose2, "NHWC", {1, 1, 1, 3}, "JF", {1, 3});
    const std::array<uint8_t, 3> rgb{1, 2, 4};
    const img::View pixel{
        {std::as_bytes(std::span(rgb)), tensor::DType::u8, tensor::Layout({1, 1, 3})},
        img::Format::rgb};
    const std::array channels{img::Channel{0, .25f}, img::Channel{1, .25f}, img::Channel{2, .25f}};
    pipe::Path path({3, 2}, {1, 1}, {});
    auto xy = infer(two, Task::pose2,
                    Pose2{{{&pixel, 1}, img::Format::rgb, channels}, skeleton, path, .5});
    using Points = std::vector<predict::Landmark<geo::Point2>>;
    EXPECT_EQ(std::get<Points>(xy).at(0).point, (geo::Point2{.25, .5}));
    auto boxes = prepare("cuboid", Kind::cuboids, "PF", {1, 9}, "BF", {1, 9});
    const std::array fields{100.f, 0.f, 0.f, 100.f, 200.f, 400.f, 0.f, .75f, 1.f};
    auto detected = infer(boxes, Task::cuboids,
                          Cuboids{floats(fields, {1, 9}), pose, predict::Anchor::lower_z});
    EXPECT_EQ(std::get<std::vector<predict::Volume>>(detected).at(0).box.center,
              (geo::Point3{4, 0, 2}));
}

TEST_F(Workflow, DynamicDetectorTailTilesAndReversibleReview) {
    model::Artifact file{io::Reader{io::File{root / "tests/inference/mean_red.onnx"}}};
    model::Graph graph(file);
    model::Session session(*backend, graph, file, {{"rows", "boxes"}});
    predict::Recipe recipe{graph.digest(),
                           {"image", "pixels", "NCHW"},
                           {"rows", "boxes", "BNF"},
                           img::Format::rgb,
                           {2, 2},
                           {img::Axes::chw, {{0, 1.f / 256}, {1, 1.f / 256}, {2, 1.f / 256}}},
                           {"rows", "boxes", {predict::Format::xyxy, true}},
                           {{7}},
                           predict::Activation::probability};
    auto schema = test::schema();
    predict::Worker worker(session, recipe, *schema);
    auto s = test::spec(Task::detect, Route::local);
    s.digest = graph.digest();
    s.runtime = session.identity().device;
    s.channels = {{7}};
    s.retention = Retention::rows;
    auto t = test::ticket();
    t.profile = std::make_shared<const Profile>(s, *schema);
    Detector adapter(t.profile, worker);
    const std::array<uint8_t, 12> pixels{0, 1, 3, 64, 2, 4, 128, 5, 7, 192, 6, 8};
    img::View img{{std::as_bytes(std::span(pixels)), img::DType::u8, tensor::Layout({2, 2, 3})},
                  img::Format::rgb};
    size_t seen = 0;
    auto dispatch = [&](std::span<const Ticket> tickets, std::stop_token stop) {
        std::vector<predict::Request> images;
        for (auto &job : tickets) {
            images.push_back({job.slot, {3, 2}, img});
        }
        auto result = adapter.run(tickets, images, test::live(t), stop);
        std::vector<Delivery> deliveries;
        for (auto &sample : result.images) {
            auto &job = tickets[deliveries.size()];
            EXPECT_EQ(sample.id, job.slot);
            EXPECT_DOUBLE_EQ(sample.regions.at(0).score.value, .375);
            auto chosen = select(*t.profile, sample.regions, 1, {{.confidence = .5}});
            EXPECT_TRUE(chosen.rows.selection.kept.empty());
            deliveries.push_back({job, {}});
        }
        return deliveries;
    };
    Work w{{1, 1},
           10241,
           [&](size_t i) {
               auto job = t;
               job.slot = i + 1;
               return Job{job, 1, 12};
           },
           test::live(t),
           dispatch,
           [&](auto rows) {
               for (auto &r : rows) {
                   EXPECT_EQ(r.index, seen++);
                   EXPECT_EQ(r.status, Status::empty);
               }
               return Ack::committed;
           }};
    const auto progress = generate(w, {w.plan, w.count});
    ASSERT_EQ(progress.state, Pause::done);
    EXPECT_EQ(seen, 10241u);
    EXPECT_EQ(session.history().inferences, 1281u);
    auto mosaic = tiled(adapter, t, img, {2, 2}, test::live(t));
    auto &ctx = t.pin.context;
    predict::RegionId id{0, 11, 101};
    auto selected =
        predict::suggest_regions(ctx, ctx, t.profile->classes(), {3, 2, 0}, mosaic.rows,
                                 mosaic.selected.selection.kept, {&id, 1}, ann::Rejections({}));
    Destination dest{101, {10, 0}, 21};
    auto delivery = restore(t, selected.items, {&dest, 1}, {{3}});
    Inbox inbox;
    inbox.open(t);
    ASSERT_EQ(
        inbox.receive(std::move(delivery), test::live(t), ann::Rejections({})).admitted.size(), 1u);
    ann::Document records(schema, 1, {{1, 16, 16, 128, 8}, 100, 100, 1 << 20});
    Document doc{1, 4, records};
    auto plan =
        preview(inbox, doc, 1, {{{1, 4, 11}, {ann::Disposition::accepted, 2, 7, "reviewed"}}},
                test::live(t));
    ASSERT_TRUE(plan.edit());
    plan.apply(doc, test::live(t));
    ASSERT_TRUE(records.find(10));
    records.publish(*plan.edit(), 2, ann::Direction::undo);
    EXPECT_FALSE(records.find(10));
    EXPECT_EQ(session.history().inferences, 1282u);
}
} // namespace
} // namespace didpix::apps::autolabel

/// @file Exercise the real sparse decoder contract without shipping any model weights.
#include <didpix/apps/autolabel/local.hpp>
#include "../../apps/autolabel/tests/fixture.hpp"
#include <gtest/gtest.h>
#include <cstdlib>
#include <filesystem>

namespace didpix::apps::autolabel {
TEST(SamWorkflow, StaleAndForeignRequestsNeverReadPixels) {
    auto root = std::getenv("DIDPIX_TEST_SAM");
    if (!root) {
        GTEST_SKIP() << "Set DIDPIX_TEST_SAM to the pinned SlimSAM input directory";
    }
    const auto backend = model::onnx_cpu();
    ASSERT_TRUE(backend);
    auto load = [&](const char *name, model::Properties roles) {
        model::Artifact file{io::Reader{io::File{std::filesystem::path(root) / name}}};
        model::Graph graph(file);
        return model::Session(*backend, graph, file, std::move(roles));
    };
    auto encoder = load("vision_encoder.onnx", {{"image_embeddings", "feature"},
                                                {"image_positional_embeddings", "position"}});
    auto decoder = load("prompt_encoder_mask_decoder.onnx",
                        {{"iou_scores", "quality"}, {"pred_masks", "masks"}});
    predict::Sam model(encoder, decoder);
    auto t = test::ticket();
    auto spec = test::spec(Task::refine, Route::local);
    spec.axes = "NCHW";
    spec.preprocessing = "slimsam-rgb-v1";
    spec.digest = model.digest();
    spec.prompts.clicks = true;
    t.profile = std::make_shared<const Profile>(spec, *test::schema());
    Features features(predict::Sam::cache_bytes);
    Prompts history(t.pin.source, t.profile, {32, 32});
    int reads = 0;
    SamRefine request{model, features, history, [&]() -> img::View {
                          ++reads;
                          throw std::logic_error("Unexpected reader call");
                      }};
    history.add(predict::Click{{10, 10}, true});
    t.pin.context.generation = history.generation();
    auto stale = test::live(t);
    history.add(predict::Click{{11, 10}, false});
    EXPECT_THROW((void)Local::refine(t, request, stale), std::invalid_argument);
    t.pin.context.generation = history.generation();
    EXPECT_THROW((void)Local::refine(t, request, stale), std::runtime_error);
    std::stop_source stop;
    stop.request_stop();
    EXPECT_THROW((void)Local::refine(t, request, test::live(t), stop.get_token()),
                 std::runtime_error);
    ++t.pin.source.asset.revision;
    EXPECT_THROW((void)Local::refine(t, request, test::live(t)), std::invalid_argument);
    EXPECT_EQ(reads, 0);
    EXPECT_EQ(encoder.history().inferences, 0u);
    EXPECT_EQ(decoder.history().inferences, 0u);
}
} // namespace didpix::apps::autolabel

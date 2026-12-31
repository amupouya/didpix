#include <didpix/apps/autolabel/local.hpp>
#include <algorithm>
#include <stdexcept>

namespace didpix::apps::autolabel {
using namespace detail;

namespace {
const Spec &local_spec(const ProfileRef &profile) {
    if (!profile || profile->spec().route != Route::local) {
        throw std::invalid_argument("Local profile required");
    }
    return profile->spec();
}

void charge(std::span<const img::View> images, size_t limit) {
    for (auto &image : images) {
        if (image.bytes().size() > limit) {
            throw std::length_error("Image input budget");
        }
        limit -= image.bytes().size();
    }
}
} // namespace

Detector::Detector(ProfileRef profile, const predict::Worker &worker)
    : profile_(std::move(profile)), worker_(worker) {
    const auto &s = local_spec(profile_);
    const auto &r = worker.recipe();
    if (s.runtime != worker.session().identity().device || s.task != Task::detect ||
        r.input.axes != s.axes || s.weights != r.files ||
        profile_->classes().version() != worker.classes().version()) {
        throw std::invalid_argument("Incompatible detector");
    }
    profile_->check(r.digest, r.channels, r.activation);
}

predict::Budget Detector::budget() const {
    const auto &s = profile_->spec();
    return {s.limits.items, s.limits.workspace, s.limits.output, s.retention == Retention::raw};
}

predict::Execution Detector::run(Requests requests, std::span<const predict::Request> images,
                                 const Live &live, std::stop_token stop) const {
    check(requests, profile_, Route::local);
    if (images.size() != requests.size()) {
        throw std::invalid_argument("Missing image");
    }
    auto left = profile_->spec().limits.input;
    for (size_t i = 0; i < images.size(); ++i) {
        auto asset = requests[i].pin.source.asset;
        auto &r = images[i];
        if (r.id != requests[i].slot || r.origin != pipe::Origin{asset.id, asset.revision}) {
            throw std::invalid_argument("Mismatched image");
        }
        charge({&r.image, 1}, left);
        left -= r.image.bytes().size();
    }
    current(requests, live, stop);
    auto output = predict::run(worker_, images, budget(), stop);
    current(requests, live, stop);
    for (auto &image : output.images) {
        if (image.regions.size() > profile_->spec().limits.candidates) {
            throw std::length_error("Detector candidate budget");
        }
    }
    return output;
}

namespace {
Task task_of(predict::Task t) {
    using T = predict::Task;
    switch (t) {
    case T::classes:
    case T::vocabulary:
        return Task::classify;
    case T::elements:
        return Task::elements;
    case T::planes:
        return Task::masks;
    case T::voxels:
        return Task::voxels;
    case T::pose2:
        return Task::pose2;
    case T::pose3:
        return Task::pose3;
    case T::cuboids:
        return Task::cuboids;
    case T::decoder:
        return Task::refine;
    default:
        throw std::invalid_argument("Encoder requires a decoder");
    }
}
} // namespace

Local::Local(ProfileRef profile, const predict::Local &runner)
    : profile_(std::move(profile)), runner_(runner) {
    const auto &s = local_spec(profile_);
    const auto &r = runner.spec();
    if (s.digest != r.digest || s.weights != r.files || s.axes != r.input.meaning.axes ||
        task_of(r.task) != s.task ||
        (r.task == predict::Task::vocabulary) != !s.vocabulary.empty()) {
        throw std::invalid_argument("Incompatible local task");
    }
}

namespace {
struct Invoke {
    const predict::Local &runner;
    Requests tickets;
    const Profile &profile;
    const Spec &spec;
    predict::LocalLimits limits;

    Output operator()(const Classification &a) const {
        if (a.pixels.images.size() != tickets.size() || bool(a.terms) != !spec.vocabulary.empty() ||
            (a.terms && !std::ranges::equal(a.terms->terms, spec.vocabulary))) {
            throw std::invalid_argument("Classification batch or vocabulary mismatch");
        }
        charge(a.pixels.images, spec.limits.input);
        std::vector<uint64_t> ids;
        ids.reserve(tickets.size());
        for (auto &t : tickets) {
            ids.push_back(t.slot);
        }
        return runner.classify(a.pixels, ids, profile.classes(), a.top, a.terms, limits);
    }

    Output operator()(const Elements &a) const {
        return runner.elements(a.rows, a.ids, profile.classes(), a.top, limits);
    }

    Output operator()(const Planes &a) const {
        charge(a.pixels.images, spec.limits.input);
        return runner.planes(a.pixels, a.cut, limits);
    }

    Output operator()(const Voxels &a) const { return runner.voxels(a.grid, a.cut, limits); }

    Output operator()(const Pose2 &a) const {
        auto asset = tickets.front().pin.source.asset;
        if (a.path.origin() != pipe::Origin{asset.id, asset.revision}) {
            throw std::invalid_argument("Foreign pose origin");
        }
        charge(a.pixels.images, spec.limits.input);
        return runner.pose2(a.pixels, a.skeleton, a.path, a.threshold, limits);
    }

    Output operator()(const Pose3 &a) const {
        return runner.pose3(a.rows, a.skeleton, a.pose, a.threshold, limits);
    }

    Output operator()(const Cuboids &a) const {
        return runner.cuboids(a.rows, profile.classes(), a.pose, a.anchor, limits);
    }

    Output operator()(const Refine &a) const {
        const auto &t = tickets.front();
        const auto &source = t.pin.source;
        const auto &enc = a.encoder.spec();
        auto &feature = runner.spec().features;
        if (!a.read || a.prompts.target() != source || a.prompts.profile() != t.profile ||
            a.prompts.generation() != t.pin.context.generation || !feature ||
            enc.task != predict::Task::encoder || enc.digest != feature->encoder ||
            feature->profile != spec.preprocessing) {
            throw std::invalid_argument("Incompatible prompt or feature source");
        }
        auto prompt = a.prompts.current();
        if (prompt.clicks.empty() && !prompt.box && !prompt.mask) {
            throw std::invalid_argument("Empty refinement");
        }
        FeatureKey k{source,
                     {{source.asset.id, source.asset.revision}, enc.digest, spec.preprocessing},
                     a.support};
        auto lease = a.features.acquire(
            k,
            [&](auto &e) {
                auto pixels = a.read();
                charge(pixels.images, spec.limits.input);
                (void)a.encoder.encode(pixels, e, k.encoder, limits);
            },
            limits.io.stop);
        return runner.refine(*lease, k.encoder, prompt, a.cut, limits);
    }
};
} // namespace

mask::Runs Local::refine(const Ticket &t, const SamRefine &a, const Live &live,
                         std::stop_token stop) {
    const Requests request{&t, 1};
    const auto &s = local_spec(t.profile);
    check(request, t.profile, Route::local);
    current(request, live, stop);
    const auto &source = t.pin.source;
    const auto size = a.prompts.size();
    if (s.task != Task::refine || s.digest != a.model.digest() || s.runtime != a.model.device() ||
        !s.weights.empty() || s.preprocessing != "slimsam-rgb-v1" || s.axes != "NCHW" ||
        !s.prompts.clicks || s.prompts.box || s.prompts.mask || s.prompts.text || !a.read ||
        a.prompts.target() != source || a.prompts.profile() != t.profile ||
        a.prompts.generation() != t.pin.context.generation) {
        throw std::invalid_argument("Incompatible SAM refinement");
    }
    const auto prompt = a.prompts.current();
    if (prompt.clicks.empty() || prompt.clicks.size() > 256) {
        throw std::invalid_argument("Invalid SAM prompt count");
    }
    const auto &b = s.limits;
    FeatureKey key{source, a.model.key({source.asset.id, source.asset.revision}, size), "full"};
    const model::Limits limits{b.workspace, b.workspace, stop};
    auto lease = a.features.acquire(
        key,
        [&](predict::Embedding &slot) {
            auto image = a.read();
            if (size.width != uint32_t(image.cols()) || size.height != uint32_t(image.rows())) {
                throw std::invalid_argument("SAM image dimensions changed");
            }
            charge({&image, 1}, b.input);
            a.model.encode(image, slot, key.encoder, limits);
        },
        stop);
    current(request, live, stop);
    auto cut = a.cut;
    cut.max_runs = std::min(cut.max_runs, b.output / sizeof(mask::Run));
    auto result = a.model.refine(*lease, key.encoder, size, prompt.clicks, cut, limits);
    current(request, live, stop);
    return result;
}

Output Local::run(Requests requests, const Input &input, const Live &live,
                  std::stop_token stop) const {
    check(requests, profile_, Route::local);
    const auto &s = profile_->spec();
    const auto &b = s.limits;
    if (requests.size() != 1 && s.task != Task::classify) {
        throw std::invalid_argument("Expected one spatial source");
    }
    current(requests, live, stop);
    auto result =
        std::visit(Invoke{runner_,
                          requests,
                          *profile_,
                          s,
                          {{std::min(b.input, b.workspace), b.output, stop}, b.candidates}},
                   input);
    current(requests, live, stop);
    return result;
}

} // namespace didpix::apps::autolabel

/// @file Check host-supplied clicks and temporal associations against native state.
#include <didpix/apps/autolabel/prompt.hpp>
#include <didpix/apps/autolabel/track.hpp>
#include <didpix/predict/track.hpp>
#include "../../tests/fixture.hpp"

#include <fstream>
#include <iostream>

namespace {
using namespace didpix;
namespace app = apps::autolabel;

void require(bool valid) {
    if (!valid) {
        throw std::runtime_error("Invalid interaction or diverging native result");
    }
}

// The host supplies SlimSAM's NCHW features. The cache keeps the opaque bytes unchanged.
void verify_cache(const app::Source &source) {
    constexpr size_t bytes = 256 * 64 * 64 * sizeof(float);
    app::Features features(bytes);
    app::FeatureKey key{
        source, {{source.asset.id, source.asset.revision}, "slimsam", "longest-1024"}, "full"};
    int loads = 0;
    auto encode = [&](predict::Embedding &slot) {
        ++loads;
        auto data = std::make_shared<tensor::Tensor>(tensor::DType::f32,
                                                     tensor::Shape{1, 256, 64, 64}, bytes);
        std::ifstream input("embedding.bin", std::ios::binary);
        require(bool(input.read(reinterpret_cast<char *>(data->write().flat().data()), bytes)));
        slot.replace(key.encoder, std::move(data));
    };
    auto first = features.acquire(key, encode);
    require(first->lookup(key.encoder) != nullptr);
    for (int i = 1; i < 3; ++i) {
        require(features.acquire(key, encode) == first);
    }
    require(loads == 1);
}

app::Association observation(std::istream &in, uint64_t track, bool generated) {
    uint64_t frame;
    scene::Time time;
    geo::XYXY box;
    require(bool(in >> frame >> time >> box.x1 >> box.y1 >> box.x2 >> box.y2));
    auto shape =
        std::make_shared<const ann::Attachment>(ann::Attachment{frame + 1, {5, 1}, 2, {3}, box});
    return {frame,
            track,
            {{0, time},
             static_cast<int64_t>(frame),
             shape,
             ann::Visibility::visible,
             false,
             generated}};
}
} // namespace

void prompts() {
    auto t = app::test::ticket();
    auto s = app::test::spec(app::Task::refine);
    s.prompts = {true, true};
    t.profile = std::make_shared<const app::Profile>(s, *app::test::schema());
    verify_cache(t.pin.source);
    std::ifstream in("clicks.txt");
    std::optional<app::Prompts> history;
    unsigned index, w, h, step;
    double x, y, iou;
    bool positive;
    size_t images = 0, clicks = 0;
    while (in >> std::ws && in.peek() != EOF) {
        require(bool(in >> index >> w >> h >> step >> x >> y >> positive >> iou));
        if (!step) {
            require(index == images++);
            history.emplace(t.pin.source, t.profile, geo::Extent2{w, h});
        }
        require(history && index + 1 == images && history->current().clicks.size() == step);
        history->add(predict::Click{{x, y}, positive});
        require(history->undo() && history->current().clicks.size() == step && history->redo());
        const auto result = history->current();
        const auto &last = result.clicks.at(step);
        require(last.point == geo::Point2{x, y} && last.positive == positive);
        ++clicks;
    }
    require(images > 0 && in.eof());
    std::cout << images << " images, " << clicks << " clicks\n";
}

/// Link boxes in frame order without access to the ground truth or archived identities.
void link_frames() {
    predict::Tracker tracker;
    size_t count;
    uint64_t frame;
    while (std::cin >> std::ws && std::cin.peek() != EOF) {
        require(bool(std::cin >> frame >> count) && count <= 4096);
        std::vector<geo::XYXY> boxes(count);
        for (auto &b : boxes) {
            require(bool(std::cin >> b.x1 >> b.y1 >> b.x2 >> b.y2));
        }
        for (auto id : tracker.update(frame, boxes)) {
            std::cout << id << '\n';
        }
    }
    require(std::cin.eof() && bool(std::cout));
}

void tracks(const char *file) {
    auto t = app::test::ticket();
    t.profile = std::make_shared<const app::Profile>(app::test::spec(app::Task::track),
                                                     *app::test::schema());
    t.pin.context.target = ann::ObjectKey{5, 1};
    t.pin.source.subject.object = data::Focus{4, {5, 1}};
    std::ifstream in(file);
    size_t anchors = 0, accepted = 0, gaps = 0;
    uint64_t id;
    size_t count;
    while (in >> std::ws && in.peek() != EOF) {
        require(bool(in >> id >> count) && count > 0 && count <= 600);
        std::vector<app::Association> rows;
        for (size_t i = 0; i < count; ++i) {
            auto a = observation(in, id, i != 0);
            if (i && a.frame != rows.back().frame + 1) {
                require(a.frame > rows.back().frame);
                a.gap = true;
                a.key.generated = false;
            }
            rows.push_back(a);
        }
        // Each discontinuity is first tested as a barrier, then becomes a fresh anchor.
        for (size_t start = 0; start < count;) {
            auto &anchor = rows[start];
            size_t end = start + 1;
            while (end < count && !rows[end].gap) {
                ++end;
            }
            ann::Track original(id, 5, {anchor.key});
            auto input = std::span(rows).subspan(start + 1, end - start - 1 + (end < count));
            auto r = app::extend(t, original,
                                 {anchor.key.at, anchor.frame, 34000000, 21000000000ULL}, input);
            require(original.keys().size() == 1 && r.accepted == end - start - 1);
            require(r.barrier == (end < count ? app::Barrier::gap : app::Barrier::none));
            require(bool(r.proposal) == (r.accepted > 0));
            for (size_t i = 1; i <= r.accepted; ++i) {
                const auto &got = r.proposal->keys()[i];
                const auto &expected = rows[start + i].key;
                require(got.at == expected.at && got.tick == expected.tick && got.generated &&
                        std::get<geo::XYXY>(got.shape->geometry) ==
                            std::get<geo::XYXY>(expected.shape->geometry));
            }
            ++anchors;
            accepted += r.accepted;
            gaps += end < count;
            start = end;
        }
    }
    require(anchors > 0 && in.eof());
    std::cout << anchors << " anchors, " << accepted << " propagated, " << gaps << " gaps\n";
}

#pragma once
#include <didpix/apps/autolabel/evidence.hpp>

namespace didpix::apps::autolabel::test {
inline auto schema() {
    return std::make_shared<const ann::Schema>(1, std::vector<ann::Class>{{7, "cat"}, {9, "dog"}});
}

inline Spec spec(Task task = Task::detect, Route route = Route::saved) {
    return {route, task, 6, 7, 8, "model", "cpu", "RGB", "NCHW", {{7, .25}, {9}}};
}

inline Ticket ticket(uint64_t slot = 1) {
    static auto profile = std::make_shared<const Profile>(spec(), *schema());
    Source s{{1, 5}, {{{1, 42}, 1}}, {3, 2}, 4, 0};
    return {slot, 1, {s, {42, 3, 5, 1, 6, 7, 8, 9}, 1}, profile};
}

inline Evidence item(const Ticket &t, uint64_t id, double x = 0) {
    const auto &ctx = t.pin.context;
    ann::Space space{ctx.resource};
    predict::Observation o{id,
                           id + 100,
                           {id, 0},
                           ann::Subject::instance,
                           {{7, .75, 0}},
                           {space},
                           {{id, {id, 0}, 0, space, geo::XYXY{x, 0, x + 1, 1}}}};
    return Evidence(
        t, std::make_shared<const predict::Payload>(ctx, ctx, t.profile->classes(), std::move(o)));
}

inline Live live(Ticket t) {
    return [t](uint64_t) { return t.pin; };
}
} // namespace didpix::apps::autolabel::test
